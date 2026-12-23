/* Put MORE_FOLLOWS at the end of a C file whose region ends in a 0x0009 pad: in the original
   source file another function came next, so the assembler aligned with a nop. */
#define MORE_FOLLOWS __asm__("\t.align 2");
