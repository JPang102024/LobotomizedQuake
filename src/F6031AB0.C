typedef struct { int w[28]; } save_t;
typedef struct { save_t s; int tail; } slot_t;
extern save_t D_06074a40;
extern slot_t D_060c35f0[];
extern int D_060648a8;

/* make saved game n the current one */
int func_06031ab0(int n)
{
    D_06074a40 = D_060c35f0[n].s;
    D_060648a8 = n;
    return 0;
}
