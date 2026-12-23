typedef struct {
    short f0, f2;
    int loop;
    short pitch, len;
    unsigned char c12, bits, pad[2];
} snd_t;
extern snd_t D_060b0a50[];
extern int D_06069ea0[32], D_06069f94;
extern short D_06069f20[32], D_06063da2;
extern unsigned char D_06063d98;
extern char D_06069f88[8], D_06069f60[32];
extern int func_0602d700();
extern void func_0601d5b8(), func_0601d7a8();

static __inline__ unsigned short bits(short b)
{
    int r = 0x1800;

    r |= b;
    return r;
}

/* start sound n for a thing, unless it is already playing */
void func_0601dd70(int src, int n, int vol, int pan)
{
    int i, ch;
    short *r;
    unsigned short v;

    if (vol > 255)
        return;
    if (D_060b0a50[n].loop != -1) {
        for (i = 0; i < 32; i++)
            if (D_06069ea0[i] == src && D_06069f20[i] == n)
                return;
    } else {
        if (D_060b0a50[n].c12 == D_06063d98)
            return;
        D_060b0a50[n].c12 = D_06063d98;
    }
    if (!func_0602d700())
        pan = 0;
    ch = D_06069f88[D_06069f94];
    D_06069f94 = (D_06069f94 + 1) & 7;
    func_0601d5b8();
    if (D_06069f60[ch]) {
        func_0601d7a8(ch);
        D_06069f60[ch] = 0;
    }
    D_06069ea0[ch] = src;
    D_06069f20[ch] = n;
    r = (short *)(0x5b00000 + ch * 32);
    r[1] = D_060b0a50[n].f2;
    if (D_060b0a50[n].bits == 8)
        r[3] = D_060b0a50[n].len;
    else
        r[3] = (unsigned short)D_060b0a50[n].len >> 1;
    r[8] = D_060b0a50[n].pitch;
    r[11] = (D_06063da2 << 13) | (pan << 8);
    r[6] = vol;
    v = bits(D_060b0a50[n].f0);
    if (D_060b0a50[n].loop != -1) {
        r[2] = D_060b0a50[n].loop;
        v |= 32;
    } else
        r[2] = 0;
    if (D_060b0a50[n].bits == 8)
        v |= 16;
    r[0] = v;
}
