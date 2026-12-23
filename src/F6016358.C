typedef struct { int c[64]; } code_t;
extern int D_06068154, D_06068158;
#define SELF ((int *)0x6068154)
extern code_t D_0603ffe8;
extern void (*D_06000340)();
extern void func_06012e4c(), func_0604ccc4(int, int *, int *, int *), func_0601601c(), func_0604cad8();

static __inline__ void setup(int *size, int *count, int *last)
{
    func_0604d50c(D_06068158, 10);
    func_0604d43c(D_06068158, 3);
    func_0604d0cc(D_06068158, 0xfa000);
    func_0604ccc4(D_06068158, size, count, last);
}

/* load a program file over this one and jump to it */
void func_06016358(char *name)
{
    int fid, f, size, count, last, n;
    char *p, *s;
    code_t *code;

    func_06012e4c();
    s = name;
    if (*s == '+')
        s++;
    fid = func_0604c860(s);
    D_06068154 = (int)SELF;
    D_06068158 = func_0604ca24(fid);
    setup(&size, &count, &last);
    f = 8000;
    n = (size * (count - 1) + last + 3) & ~3;
    p = (char *)func_06012f6c(0, n);
    func_0601601c(f, p, n);
    func_0604d17c(D_06068158);
    func_0604cad8(D_06068158);
    D_06068158 = 0;
    code = (code_t *)func_06012f6c(0, 256);
    *code = D_0603ffe8;
    D_06000340(0xbfff);
    func_0604b6d0(66, 0);
    func_0604b6d0(64, 0);
    func_0604b6d0(65, 0);
    ((void (*)())code)(p, n >>= 2);
}
