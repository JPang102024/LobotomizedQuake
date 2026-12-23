#include "PAD.H"
typedef struct {
    short f0, f2;
    int loop;
    short pitch, len;
    char c12, bits, pad[2];
} snd_t;
extern union {
    int addr;
    snd_t s;
} D_060b0a50[];
extern int D_06069f80, D_06063d94;
extern void func_0601601c(), func_06012f80();

/* load a sound into sound RAM */
void func_0601d9ac(int f)
{
    int n, pitch, bits, loop, i, j;
    short *p;

    func_0601601c(f, &n, 4);
    func_0601601c(f, &pitch, 4);
    func_0601601c(f, &bits, 4);
    func_0601601c(f, &loop, 4);
    p = (short *)func_06012f6c(0, n);
    func_0601601c(f, p, n);
    D_060b0a50[D_06069f80].addr = D_06063d94;
    D_060b0a50[D_06069f80].s.pitch = pitch;
    D_060b0a50[D_06069f80].s.len = n;
    D_060b0a50[D_06069f80].s.bits = bits;
    D_060b0a50[D_06069f80].s.loop = loop;
    D_060b0a50[D_06069f80].s.c12 = 0;
    D_06069f80++;
    for (i = 0; i < n / 2; i++) {
        *(volatile short *)(0x5a00000 + D_06063d94) = p[i];
        D_06063d94 += 2;
    }
    func_06012f80(p);
}
