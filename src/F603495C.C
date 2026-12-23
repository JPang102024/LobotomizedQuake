extern int D_0606b7c0[2], D_0606b7d0, D_0606b7c8[2], D_060c3df0, D_0606e9e0, D_0606b7b8;
extern int D_0606e9ec, D_0606e9f4, D_0606e9e4, D_0606e9e8;
extern struct { short a, b; } D_0606b7e0[0xc80];
extern void func_0604bd10(), func_0604bfdc(), func_060348a8();

/* lay out VDP1 video RAM: two command lists, two gouraud tables, then textures */
void func_0603495c(int ncmd, int ncmd2, int ngour, int y, unsigned short col)
{
    int x, i, a, n;

    func_0604bd10(&x);
    func_0604bfdc(0);
    D_0606b7c0[0] = 64;
    D_0606b7c0[1] = D_0606b7c0[0] + (ncmd << 5);
    D_0606b7d0 = D_0606b7c0[1] + (ncmd << 5);
    D_0606b7c8[0] = D_0606b7d0 + (ncmd2 << 5);
    D_0606b7c8[1] = D_0606b7c8[0] + (ngour << 3);
    D_060c3df0 = D_0606b7c8[1] + (ngour << 3);
    D_0606e9e0 = 0;
    for (i = 0; i < 0xc80; i++)
        D_0606b7e0[i].a = 0;
    D_0606b7b8 = 0;
    func_060348a8(y, col);
    D_0606e9ec = 0;
    D_0606e9f4 = 0;
    D_0606e9e4 = ncmd;
    D_0606e9e8 = ngour;
    func_060441e0(0x25c00020, 0, 32);
    *(short *)0x25c00020 = 0x8000;
}
