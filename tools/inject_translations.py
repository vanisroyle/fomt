#!/usr/bin/env python3
"""Inject Vietnamese translations from the user's spreadsheet into assets/text/*.txt.

Spreadsheet format (col A id, col D vietnamese):
  id = <script>_<middle>_<entry>
  tags: {\\r} -> {W}, {\\n} -> {CLEAR}, {N} -> {FF<0x20+N>}
  trailing _x0000_ is a null-terminator artifact and is stripped.
"""
import openpyxl
import re
import sys
import unicodedata
from pathlib import Path

SHEET = sys.argv[1] if len(sys.argv) > 1 else '/tmp/trans_sheet.xlsx'
TEXT_DIR = Path('assets/text')

CHAR_SUBST = {
    '—': '-', '–': '-',
    '‘': "'", '’': "'", '“': '"', '”': '"',
}

def convert(text):
    text = unicodedata.normalize('NFC', str(text))
    text = text.replace('\r\n', '\n').replace('\r', '\n')
    text = text.replace('_x0000_', '')
    for sch, dst in CHAR_SUBST.items():
        text = text.replace(sch, dst)
    def repl(m):
        inner = m.group(1)
        if inner == 'r':
            return '{W}'
        if inner == 'n':
            return '{CLEAR}'
        if inner and inner[0] in 'rn' and len(inner) > 1 and ord(inner[1]) > 127:
            return ('{W}' if inner[0] == 'r' else '{CLEAR}') + inner[1:]
        if inner.isdigit() and 1 <= int(inner) <= 13:
            return '{FF%02X}' % (0x20 + int(inner))
        return m.group(0)
    text = re.sub(r'[{\[]\\?([^{}\]\\]+)[}\]]', repl, text)
    text = re.sub(r'\{\\?([rn])(?=[^\x00-\x7f])', lambda m: '{CLEAR}' if m.group(1) == 'n' else '{W}', text)
    text = text.replace('\\n}', '{CLEAR}').replace('\\r}', '{W}')
    return text

def main():
    if SHEET.endswith('.csv'):
        import csv
        rows = [(r[0], None, None, r[1]) for r in csv.reader(open(SHEET, encoding='utf-8')) if r and r[0] != 'id']
    else:
        wb = openpyxl.load_workbook(SHEET)
        rows = wb['Script'].iter_rows(min_row=2, values_only=True)
    scripts = {}  # script -> {entry: text}
    skipped_empty = []
    for row in rows:
        if not row[0]:
            continue
        parts = str(row[0]).strip().split('_')
        if len(parts) != 3:
            print(f'warn: bad id {row[0]!r}')
            continue
        script, entry = int(parts[0]), int(parts[2])
        vie = row[3]
        if vie is None or not str(vie).strip():
            skipped_empty.append(str(row[0]))
            continue
        scripts.setdefault(script, {})[entry] = convert(str(vie))

    leftover_tags = {}
    written = unchanged = 0
    for path in sorted(TEXT_DIR.glob('*.txt')):
        script = int(path.stem)
        if script not in scripts:
            continue
        lines = path.read_text(encoding='utf-8').splitlines()
        # parse existing entries: === N followed by | lines
        entries = {}
        order = []
        cur = None
        header = []
        for line in lines:
            if line.startswith('#'):
                header.append(line)
                continue
            m = re.match(r'=== (\d+)', line)
            if m:
                cur = int(m.group(1))
                entries[cur] = []
                order.append(cur)
            elif line.startswith('|') and cur is not None:
                entries[cur].append(line[1:])
        trans = scripts[script]
        out = list(header)
        any_change = False
        for entry in order:
            out.append(f'=== {entry}')
            if entry in trans:
                text = trans[entry]
                # leftover unknown tags?
                for tag in re.findall(r'\{[^}]+\}', text):
                    if not re.fullmatch(r'\{(W|CLEAR|FF[0-9A-F]{2})\}', tag):
                        leftover_tags.setdefault(tag, []).append(f'{script}_{entry}')
                body = text.split('\n')
                for ln in body:
                    out.append('|' + ln)
                new_text = '\n'.join(entries[entry])
                if new_text != text:
                    any_change = True
            else:
                for ln in entries[entry]:
                    out.append('|' + ln)
        # entries in sheet but missing in file?
        missing = set(trans) - set(order)
        if missing:
            print(f'warn: script {script}: sheet entries missing in file: {sorted(missing)[:5]}')
        if any_change:
            path.write_text('\n'.join(out) + '\n', encoding='utf-8')
            written += 1
        else:
            unchanged += 1
    print(f'written {written} scripts, unchanged {unchanged}, empty skipped {len(skipped_empty)}')
    if leftover_tags:
        print('LEFTOVER UNKNOWN TAGS:')
        for tag, where in sorted(leftover_tags.items()):
            print(f'  {tag!r} in {len(where)} places, e.g. {where[:3]}')
    # encodability precheck
    import subprocess
    sys.path.insert(0, 'tools/assets')
    import fomt_assets as fa
    mapping = fa.charmap(Path('assets/charmap.txt'))
    bad = {}
    for script, entries in scripts.items():
        for entry, text in entries.items():
            for ch in text:
                if ch in '{}\n|':
                    continue
                if ch in mapping:
                    continue
                try:
                    ch.encode('cp932')
                except UnicodeEncodeError:
                    bad.setdefault(ch, []).append(f'{script}_{entry}')
    if bad:
        print('UNENCODABLE CHARS (need charmap or font addition):')
        for ch, where in sorted(bad.items()):
            print(f'  {ch!r} U+{ord(ch):04X} in {len(where)} places, e.g. {where[:3]}')
    else:
        print('all characters encodable')

main()
