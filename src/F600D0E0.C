#include "PAD.H"
extern struct { int flags, f4; short s8, s10, s12, s14; int hp; char pad[54]; unsigned char leave; char pad2[35]; char level; } D_06074a40;
extern char D_06074aae;
extern int D_06065830, D_0605bc34, D_06065888, D_06074b3c, D_06063d64;
extern short D_06074b3a, D_06074b5e, D_06074b32, D_06074a36;
extern void func_0601df3c(), func_0600abc8(), func_0600cfd0(), func_060090c8();

/* leave the level by exit n */
void func_0600d0e0(int n)
{
    if (D_06074a40.leave)
        return;
    if (D_06074a40.hp <= 0)
        return;
    if (D_06065830)
        return;
    if (D_06074a40.level != 1 && !D_0605bc34)
        func_0601df3c(34);
    D_06065888 = 60;
    D_06074b3c = 0;
    switch (D_06074aae) {
    case 8:
        if (D_06074a40.flags & 0x10000)
            D_06074b3c = 1;
        break;
    case 14:
        if (D_06074a40.flags & 0x20000)
            D_06074b3c = 2;
        break;
    case 20:
        if (D_06074a40.flags & 0x40000)
            D_06074b3c = 3;
        break;
    case 27:
        if (D_06074a40.flags & 0x80000)
            D_06074b3c = 4;
        break;
    case 32:
        D_06074b3c = 5;
        break;
    }
    D_06074a40.leave = n + 100;
    D_06063d64 = 110;
    func_0600abc8();
    func_0600cfd0();
    D_06074a40.s8 += D_06074b3a;
    D_06074a40.s10 += D_06074b5e;
    D_06074a40.s12 += D_06074b32;
    D_06074a40.s14 += D_06074a36;
    func_060090c8(6, 1);
}
MORE_FOLLOWS
