typedef struct { unsigned char c0, count; } port_t;
extern port_t * volatile D_06074850;
extern unsigned char *D_06074880;
extern volatile char D_06074854, D_0607489a, D_0607488c, D_0607484c;
extern volatile short D_06074898, D_06074884, D_06074858, D_06074892, D_06074890, D_06074856, D_0607488e;
extern short D_06074860[16];
extern volatile int D_06057380, D_06057384;
extern void (*D_0600026c)();
extern int func_0604a6bc();

/* read the control pads; buttons are 0 while pressed */
void func_060072e8(void)
{
    unsigned char *p;
    int btn = 0xffff, i, j, id, size;
    short k;

    func_0604a6bc(&D_06074880, &D_06074850);
    p = D_06074880;
    if (p == 0)
        return;
    D_06074854 = 0;
    D_0607489a = 0;
    D_0607488c = 0;
    for (j = 0, i = 0; i < D_06074850->count; i++) {
        id = p[j++];
        size = p[j++];
        if (id == 0 || (id == 16 && size != 3)) {
            if (D_06074854) {
                D_06074890 = (p[j] << 8) | p[j + 1];
                break;
            }
            btn &= (p[j] << 8) | p[j + 1];
            D_06074854 = 1;
            if (id == 16) {
                D_0607489a = 1;
                D_06074898 = p[j + 2] - 128;
                D_06074884 = p[j + 3] - 128;
                if (size == 6) {
                    D_0607488c = 1;
                    k = p[j + 4];
                    D_06074858 = k;
                    k = p[j + 5];
                    D_06074892 = k;
                }
            }
        }
        j += 15;
    }
    if (!(btn & 0xf00)) {
        if (D_06057380 && !D_06057384)
            (*D_0600026c)();
        D_06057384 = 1;
    } else
        D_06057384 = 0;
    D_06074856 = btn;
    D_0607488e &= btn;
    D_06074860[D_0607484c] = btn;
    D_0607484c = (D_0607484c + 1) & 15;
}
