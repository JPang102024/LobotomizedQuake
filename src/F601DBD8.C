typedef struct { short addr, f2; int loop; short pitch, len; char c12, bits, pad[2]; } snd_t;
extern union { snd_t s; struct { int pad; short x, lo; } t; } D_060b0a50[];
extern short D_06063da2;

/* fill in the SCSP slot registers to play sound n */
void func_0601dbd8(int n, int vol, int pan, short *r)
{
    short fl;

    if (func_0602d700() == 0)
        pan = 0;
    fl = D_060b0a50[n].s.addr;
    fl |= 0x1800;
    r[0] = fl;
    if ((unsigned char)D_060b0a50[n].s.bits == 8)
        r[0] |= 16;
    r[1] = D_060b0a50[n].s.f2;
    if (D_060b0a50[n].s.loop != -1) {
        r[2] = D_060b0a50[n].t.lo;
        r[0] |= 32;
    } else
        r[2] = 0;
    if ((unsigned char)D_060b0a50[n].s.bits == 8)
        r[3] = D_060b0a50[n].s.len;
    else
        r[3] = (unsigned short)D_060b0a50[n].s.len >> 1;
    r[4] = 31;
    r[5] = 15;
    r[6] = vol;
    r[7] = 0;
    r[8] = D_060b0a50[n].s.pitch;
    r[9] = 0x8000;
    r[10] = 0;
    r[11] = (D_06063da2 << 13) | (pan << 8);
    *(int *)&r[12] = n;
}
