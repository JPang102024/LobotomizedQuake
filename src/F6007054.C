typedef struct { char v[4], pic; } quad_t;
extern int D_06074578, D_060745bc, D_060745a4, D_06074598, D_060745b0, D_0607457c;
extern char *D_060745b8, *D_0607459c, *D_0607458c, *D_060745a0, *D_06074574, *D_060745b4, *D_060745ac, *D_06074588, *D_06074594;
extern char *D_06074590, *D_060745a8, *D_06074584;
extern quad_t *D_06074580;
extern volatile int D_060573a0, D_0605738c;
extern int D_0605739c, D_06057398;
extern void func_0601601c();

/* load the tables of a level; its picture numbers start at 'pics' */
int func_06007054(int f, int pics)
{
    int n, i;
    int *h;

    func_0601601c(f, &n, 4);
    h = (int *)func_06012f6c(1, 52);
    func_0601601c(f, h, 52);
    D_06074578 = h[0];
    D_060745bc = h[1];
    D_060745a4 = h[7];
    D_06074598 = h[9];
    D_060745b0 = h[2];
    D_0607457c = h[6];
    n = h[0] * 28;
    D_060745b8 = (char *)func_06012f6c(1, n);
    func_0601601c(f, D_060745b8, n);
    n = h[1] * 40;
    D_0607459c = (char *)func_06012f6c(1, n);
    func_0601601c(f, D_0607459c, n);
    n = h[5] * 44;
    D_0607458c = (char *)func_06012f6c(1, n);
    func_0601601c(f, D_0607458c, n);
    n = h[2] * 8;
    D_060745a0 = (char *)func_06012f6c(1, n);
    func_0601601c(f, D_060745a0, n);
    n = h[3] * 5;
    D_06074580 = (quad_t *)func_06012f6c(1, n);
    func_0601601c(f, D_06074580, n);
    n = h[7] * 4;
    D_06074574 = (char *)func_06012f6c(1, n);
    func_0601601c(f, D_06074574, n);
    n = h[9] * 18;
    D_060745b4 = (char *)func_06012f6c(1, n);
    func_0601601c(f, D_060745b4, n);
    n = h[11] * 4;
    D_060745ac = (char *)func_06012f6c(1, n);
    func_0601601c(f, D_060745ac, n);
    n = h[10] * 2;
    D_06074588 = (char *)func_06012f6c(1, n);
    func_0601601c(f, D_06074588, n);
    n = h[8];
    D_06074594 = (char *)func_06012f6c(1, n);
    func_0601601c(f, D_06074594, n);
    n = h[4];
    D_06074590 = (char *)func_06012f6c(1, n);
    func_0601601c(f, D_06074590, n);
    n = h[6];
    D_060745a8 = (char *)func_06012f6c(1, n);
    func_0601601c(f, D_060745a8, n);
    n = h[12] * 128;
    D_06074584 = (char *)func_06012f6c(1, n);
    func_0601601c(f, D_06074584, n);
    for (i = 1; i < h[4]; i += 2)
        D_06074590[i] += pics;
    for (i = 0; i < h[3]; i++)
        D_06074580[i].pic += pics;
    return 1;
}

/* every frame: show the next number of a display register, then count */
void func_06007290(void)
{
    if (D_0605739c) {
        D_060573a0 = D_06057398;
        D_0605739c = 0;
    }
    if (D_060573a0 >= 0 && D_060573a0 <= 31)
        *(volatile short *)0x25f8010c = D_060573a0;
    D_060573a0++;
    D_0605738c++;
}
