typedef struct { int c[28]; } state_t;
typedef struct { state_t s; short used, sum; } save_t;
extern save_t D_060c35f0[12];
extern struct { char pad[64]; short v[5]; char pad2[38]; } D_06074a40;
extern int D_0606b724, D_060648a0, D_060648a4, D_0606b718[];
extern void (*D_06000358)();
extern void func_06012fb8(), func_06012fe8(), func_06013158(), func_06031cdc(), func_06012f80();

/* write the current game to save slot n */
void func_06031b08(int n)
{
    int v0, v1, v2, v3, v4, size;
    save_t *s;

    { }
    size = 0x4000;
    if (D_0606b724 >= 0) {
        size = 0x4000;
        D_060648a0 = func_06012f6c(0, size);
        D_060648a4 = func_06012f6c(0, 0x2000);
        if (1) {
        func_06012fb8();
        D_06000358(D_060648a0, D_060648a4, D_0606b718);
        func_06012fe8();
        func_06013158(&v0, &v1, &v2, &v3, &v4);
        D_06074a40.v[0] = v0;
        D_06074a40.v[1] = v1;
        D_06074a40.v[2] = v2;
        D_06074a40.v[3] = (short)v3;
        D_06074a40.v[4] = v4;
        s = &D_060c35f0[n];
        }
        func_06031cdc(s);
        s->used = 0;
        s->s = *(state_t *)&D_06074a40;
        s->used = 1;
        func_0603194c(D_0606b724, 1);
        func_06012f80(D_060648a4);
        func_06012f80(D_060648a0);
        D_060648a0 = D_060648a4 = 0;
    }
}
