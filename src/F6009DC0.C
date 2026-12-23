extern int D_0605be0c, D_06065950[], D_06065960[], D_06074b44;
extern char D_06065890[];
extern short D_06063d66;
extern int func_06013018(), func_0604b710();
extern void func_06012434(int, int, int, unsigned short, unsigned short, char *);
extern void func_06043f2c(), func_060091ec(), func_06009b64();
#define RGB(r, g, b) ((short)0x8000 | ((b) << 10) | ((g) << 5) | (r))

static __inline__ void drop(void)
{
    func_06043f2c(D_06065890, D_06065890 + 64);
    func_06043f2c(D_06065890 + 64, D_06065890 + 128);
    D_06065890[128] = 0;
    D_06065950[0] = D_06065950[1];
    D_06065950[1] = D_06065950[2];
    D_06065960[0] = D_06065960[1];
    D_06065960[1] = D_06065960[2];
    D_0605be0c--;
}

/* draw the pulsing message lines and drop the oldest when its time is up */
void func_06009dc0(int dt)
{
    short p[2];
    int i, v, a, b;

    for (i = 0; i < D_0605be0c; i++) {
        if (D_06065890 + i * 64) {
            v = func_0604b710(func_06013018(D_06065950[i] << 20)) >> 13;
            a = v + 15;
            b = 15 - v;
            if (D_06074b44)
                p[1] = D_06063d66 - 20 + i * 8;
            else {
                p[1] = i * 8;
                p[1] -= 100;
            }
            func_06012434(D_06065960[i], p[1], 1, RGB(a, a, a), RGB(b, b, b), D_06065890 + i * 64);
            D_06065950[i] += dt;
            if (D_06065950[i] > 210)
                drop();
        }
    }
    func_060091ec(dt);
    func_06009b64(dt);
}
