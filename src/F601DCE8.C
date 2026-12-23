extern int D_06069f94, D_06069ea0[32];
extern char D_06069f88[8], D_06069f60[32];
extern short D_06069f20[32];
extern void func_0601d5b8();

/* key on the next free voice with register image 'regs'; returns its slot */
char *func_0601dce8(int key, char *regs)
{
    int r;
    char v;
    int ch, i;
    char *slot;

    v = D_06069f88[D_06069f94];
    D_06069f94 = (D_06069f94 + 1) & 7;
    func_0601d5b8();
    ch = v;
    D_06069ea0[ch] = key;
    D_06069f20[ch] = *(short *)(regs + 26);
    slot = (char *)(0x05b00000 + ch * 32);
    for (i = 2; i <= 22; i += 2)
    {
        r = i;
        do { } while (0);
        *(volatile short *)(slot + r) = *(short *)(r + regs);
    }
    *(volatile short *)slot = *(short *)regs;
    D_06069f60[ch] = 1;
    return slot;
}
