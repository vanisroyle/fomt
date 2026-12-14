    .syntax unified
    .include "build/assets/vietnamese-mode.inc"
    @ The gVietnameseGlyphLookup trampoline is superseded: Vietnamese-mode
    @ Font_DecodeGlyph is now C++ in src/g5_font.cc and handles tagged
    @ double-byte glyphs inline.
    @ In Vietnamese mode this section carries the 15-row halfwidth small font;
    @ the original 12-row font stays inline so the ROM body layout never moves.
    .if VIETNAMESE_FONT
    .section .vietnamese_font, "ax"
    .align 2
    .global gVnFontSmall
gVnFontSmall:
    .incbin "build/assets/font-vnsmall.bin"
    .endif
