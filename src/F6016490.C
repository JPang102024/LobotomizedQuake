extern char D_06067954[2048], *D_06068154;
typedef struct { int w[64]; } block_t;
extern block_t D_06040018;
extern int D_06068158;
extern void (*D_06000340)();
extern int func_0604c860(), func_0604ca24(), func_06012f6c();
extern void func_06012e4c(), func_0604d50c(), func_0604d43c(), func_0604d0cc(), func_0604ccc4(), func_0601601c(), func_0604d17c(), func_0604cad8(), func_0604b6d0();

static __inline__ int opened(int h)
{
    D_06068154 = D_06067954 + 2048;
    return func_0604ca24(h);
}

static __inline__ void open(char *s)
{
    if (*s == '+')
        s++;
    D_06068158 = opened(func_0604c860(s));
}

static __inline__ int length(void)
{
    int secsize, secs, last;

    func_0604ccc4(D_06068158, &secsize, &secs, &last);
    return secsize * (secs - 1) + last;
}

static __inline__ void close(void)
{
    func_0604d17c(D_06068158);
    func_0604cad8(D_06068158);
    D_06068158 = 0;
}

/* load two program files and hand over to the small loader that starts them */
void func_06016490(char *a, char *b)
{
    int size, size2, buf, buf2;
    void (*run)();

    func_06012e4c();
    open(a);
    func_0604d50c(D_06068158, 10);
    func_0604d43c(D_06068158, 3);
    func_0604d0cc(D_06068158, 0xfa000);
    size = length();
    size = (size + 3) & -4;
    buf = func_06012f6c(0, size);
    func_0601601c(8000, buf, size);
    close();
    open(b);
    func_0604d50c(D_06068158, 10);
    func_0604d43c(D_06068158, 3);
    func_0604d0cc(D_06068158, 0xfa000);
    size2 = length();
    size2 = (size2 + 3) & -4;
    buf2 = func_06012f6c(1, size2);
    func_0601601c(8000, buf2, size2);
    close();
    run = (void (*)())func_06012f6c(1, 256);
    *(block_t *)run = D_06040018;
    (*D_06000340)(0xbfff);
    func_0604b6d0(66, 0);
    func_0604b6d0(64, 0);
    func_0604b6d0(65, 0);
    (*run)(buf, size >> 2, buf2, size2 >> 2);
}
