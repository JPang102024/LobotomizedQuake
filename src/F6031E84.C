typedef struct { int c[28]; } state_t;
typedef struct { state_t s; short used, sum; } save_t;
typedef struct { int pad[2]; int (*format)(), (*stat)(); int pad2; int (*read)(); } bup_t;
extern save_t D_060c35f0[12];
extern bup_t *D_06000354;
extern char D_06031800[], D_06074cb0;
extern int D_0606b724, D_060648a0, D_060648a4, D_0606b718[];
extern void (*D_06000358)(), (*D_0600026c)();
extern void func_06012fb8(), func_06012fe8(), func_06031cdc(), func_06012f80(), func_06031038();

static __inline__ void begin(void)
{
    D_060648a0 = func_06012f6c(0, 0x4000);
    D_060648a4 = func_06012f6c(0, 0x2000);
    func_06012fb8();
    D_06000358(D_060648a0, D_060648a4, D_0606b718);
    func_06012fe8();
}

/* start-up: find the save games, or offer to make room for them */
void func_06031ec4(void)
{
    int st[6];
    char buf[512];
    int i, j;

    begin();
    if (D_06000354->stat(0, 1408, st) == 2) {
        i = func_06031244(func_0603488c(1, 5), 240);
        if (!i) {
            func_06031038(func_0603488c(1, 6), 270);
            D_0600026c();
        }
        func_06012fb8();
        if (D_06000354->format(0)) {
            func_06031038(func_0603488c(1, 7), 200);
            D_0600026c();
        }
        func_06012fe8();
    }
    if (D_06000354->stat(1, 1408, st) == 2) {
        i = func_06031244(func_0603488c(1, 8), 240);
        if (!i) {
            func_06031038(func_0603488c(1, 9), 270);
            D_0600026c();
        }
        func_06012fb8();
        if (D_06000354->format(1)) {
            func_06031038(func_0603488c(1, 10), 240);
            D_0600026c();
        }
        func_06012fe8();
    }
    if (D_06000354->read(0, D_06031800, D_060c35f0) == 0)
        D_06074cb0 = 1;
    else
        D_06074cb0 = 0;
    j = func_06031874();
    D_0606b724 = j;
    if (j == -1) {
        for (i = 0; i < 12; i++) {
            func_06031cdc(&D_060c35f0[i]);
            D_060c35f0[i].used = 0;
        }
        if (func_06031244("There is no Quake save-game file. Would you like to create one?", 240)) {
            for (j = 0; j < 2; j++)
                if (D_06000354->stat(j, 1472, st) == 0 && (unsigned)st[4] > 22)
                    break;
            if (j == 2) {
                func_06043fd4(buf, func_0603488c(1, 11), 23);
                func_06031038(buf, 240);
            } else {
                func_0603194c(j, 0);
                D_0606b724 = j;
            }
        }
    }
    func_06012f80(D_060648a4);
    func_06012f80(D_060648a0);
    D_060648a4 = 0;
    D_060648a0 = 0;
}
