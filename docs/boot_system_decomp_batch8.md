# Boot/system batch 8: blocked matches

Base: `930729d`. Nonzero candidates remain in assembly.

## 08010024 — item collection clear — score 25

Blocked after approximately 25 minutes: improved 40 → 30 → 25, then a
follow-up search and context matrix made no further improvement.
There are no stack, branch, instruction-count or literal differences.
The target copies `r0 → r2` before `r5 → r1`; the candidate reverses
those copies. Its initial comparison uses `r0` instead of `r2`.
The loop-back comparison and final subtraction/store already match.
These account for five register-operand differences.

Tried parameter/reference and return-type matrices, pointer/word and iterator
representations, nested clear/erase helpers, copying/destruction algorithms,
and six-worker random searches of both caller and erase body.
The validated candidate and exact diagnostic are preserved at
`/home/ubuntu/boot-system3/08010024/seed25-batch8/`
(`base.c`, `debug25.log`, `seed25.log`).

## AgbMain — 0x0800018C — score 107

Blocked after approximately 20 minutes of resumed work: 461 → 201 → 107.
The initialization, frame size, instruction count, calls and cleanup match.
The best candidate clears the moved-from scene owner before storing the
two-word transfer descriptor; the target stores the descriptor first.
Consequently the descriptor address uses r2 rather than r1. The diagnostic
reports stack-operand differences 32, register differences 3 and one
reordering, with no insertions, deletions or branch differences.

This candidate detaches ownership when creating the immediate-use transfer
proxy, then consumes its captured pointer. The conservative existing
SmartPtr transfer protocol remains at 201: one extra scene-pointer store
to [sp, #8], plus the resulting branch displacement/alignment difference.
Tried owner/proxy shapes, constructor/factory and actual new expressions,
const/reference matrices, transfer-method mutations and bounded searches.
Neither variant is integrated. Fixtures and exact diagnostics are at
`/home/ubuntu/boot-system3/0800018C/eager-release-resume/`
(`base.c`, `release.log`, `search.log`) and `search201-resume/`.

## SramProxy_Write — 0x080006A4 — score 331

Blocked after approximately 18 minutes of resumed work. The validated seed
remains at 331. The nonempty write/error path matches, but the zero-length
branch goes to a separate `movs r0, #0` instead of directly to the epilogue,
even though the error-flags clear already left zero in r0. This also adds a
tail branch and moves the error-flags literal pool before the zero return.
The exact diagnostic is in
`/home/ubuntu/boot-system3/080006A4/resume-batch8/baseline.log`.

Tried return/result type and zero-result expression matrices, shared-result
and switch/loop/goto forms, inline write/reset helpers, logical expressions,
and a bounded six-worker search. Raw improvements 247, 236 and 211 were
rejected: they return false on success or call the write primitive for zero
length. No nonzero candidate was integrated. Search artifacts are in
`/home/ubuntu/boot-system3/080006A4/random-resume/`.

## Resumed match: OamBuffer_CommitByPriority — 0x080097A4 — score 0

Matched by using scalar volatile halfword stores for attribute 2 and affine
coefficients. Volatile aggregate-member assignments made agbcp emit unwanted
read-modify-write loads and changed register pressure/constant hoisting.
The private OAM layout now exposes both the packed attribute word and its
components. No shared header or foreign section names were changed.
The exact seed/diagnostic is in
`/home/ubuntu/boot-system3/080097A4/scalar-stores-resume/`.
Host checks in `080097A4/check_priority.cc` cover empty, singleton, mixed
stable priorities, 127/128 sprites, sequential affine coefficients, hidden
tail entries, unchanged source and output bounds.

## DisplayFade_Update — 0x080093AC — score 40

Blocked after approximately 20 minutes: 1581 → 812 → 613 → 40.
All stack, branch, instruction-count, literal-pool and ordering differences
are eliminated. Eight register operands remain: brightness addressing uses
r2 rather than r1 in its two address calculations, literal load and final
store; the mosaic packing OR and following shift exchange r0/r1.

Explicit buffered/hardware writes restored the control and mosaic branch
shapes. A private one-pointer brightness-register proxy restored the
brightness branch and literal-pool placement. Tried pointer/reference and
inline/member/quantizer accessors, type matrices, equivalent mosaic packing
expressions, endpoint control-flow forms and bounded six-worker searches.
The validated score-40 source and exact diagnostic are preserved at
`/home/ubuntu/boot-system3/080093AC/proxy-resume/`
(`base.c`, `proxy.log`); additional matrices are in `types40-resume/`.
The routine remains in assembly.

## 08007A28 — partial retry — score 1497

Retried for approximately eight minutes before the overall resumed budget
expired: 2283 → 1778 → 1742 → 1497. This was not a full new 20-minute plateau.
Caching the initial allocation count, separating the two free-list cursor
uses, restoring the direct bounded loop and ordering pointer declarations
eliminated all stack differences. The remaining diagnostic is: branch
differences 7, register operands 38, reorderings 5, insertions 6, deletions 4.
In particular, the tile index uses r1 rather than r3, the order remains in
r4 rather than being re-extracted from r2, the initial count pointer/load
exchange r0/r1, and the literal pool moves inside the function.

The reviewed score-1497 source and exact diagnostic are at
`/home/ubuntu/boot-system3/08007A28/valid1497-resume/`
(`base.c`, `diagnostic.log`). Two bounded six-worker searches are preserved
in `resume-batch8/` and `random1742-resume/`. Raw scores 1400, 1256 and 1237
were rejected because their loop bounds wrap or become constant, allowing
the entry scan to run beyond 256 slots. No nonzero candidate was integrated.
