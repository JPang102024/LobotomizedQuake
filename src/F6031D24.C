typedef struct { int c[28]; } state_t;
typedef struct { state_t s; short used, sum; } save_t;
extern save_t D_060c35f0[12];
extern struct { int f0, f4; short s[4]; int pad[3], items; char pad2[43]; char found[37]; } D_06074a40;
extern int D_0606b724, D_060648a0, D_060648a4, D_060648a8, D_0606b718[];
extern void (*D_06000358)();
extern void func_06012fb8(), func_06012fe8(), func_06031c38(), func_06012f80();

/* start a new game in slot n; 1 = the player kept the old one */
int func_06031d24(int n)
{
    int i;
    char *g;

    func_06031c38(&D_06074a40);
    D_06074a40.items = 0;
    D_06074a40.s[0] = 0;
    D_06074a40.s[1] = 0;
    D_06074a40.s[2] = 0;
    D_06074a40.s[3] = 0;
    g = (char *)&D_06074a40;
    for (i = 0; i < 35; i++)
        (g + i)[75] = 16;
    if (D_060c35f0[n].used) {
        if (func_06031244(func_0603488c(1, 3), 220) == 0)
            return 1;
        if (D_060c35f0[n].s.c[1] == 0x7fffff && (D_060c35f0[n].s.c[0] & 0x1ff0000) == 0x1ff0000)
            D_06074a40.items |= 64;
    }
    D_060c35f0[n].s = *(state_t *)&D_06074a40;
    D_060c35f0[n].used = 1;
    D_060648a8 = n;
    D_060648a0 = func_06012f6c(0, 0x4000);
    D_060648a4 = func_06012f6c(0, 0x2000);
    func_06012fb8();
    D_06000358(D_060648a0, D_060648a4, D_0606b718);
    func_06012fe8();
    func_0603194c(D_0606b724, 0);
    func_06012f80(D_060648a4);
    func_06012f80(D_060648a0);
    D_060648a4 = 0;
    D_060648a0 = 0;
    return 0;
}
