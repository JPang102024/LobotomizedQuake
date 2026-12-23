typedef struct { unsigned char pri : 1, ratio : 1, off : 1, cyc : 1, line : 1, back : 1, rest : 2; } dirty_t;
extern dirty_t D_060ce5e0;
extern unsigned short *D_06064e84, *D_06064e88, *D_06064e8c, *D_06064e90, *D_06064e94, *D_06064e98;
extern unsigned short D_060ce660[8], D_060cec78[4], D_060ce630[3], D_060ce618[4], D_060ce640[4], D_060ce5d0[8];
extern void func_0604197c();

static __inline__ int isset(int b)
{
    return b;
}

#define COPY(dst, src, n) { \
        unsigned short *d = dst, *s = src; \
        unsigned i; \
        if (d && s) { \
            unsigned c = n; \
            for (i = 0; i < c; i++) \
                *d++ = *s++; \
        } \
    }

/* write the VDP2 register groups that changed */
void func_0603fcbc(void)
{
    func_0604197c();
    if (isset(D_060ce5e0.pri)) {
        COPY(D_06064e84, D_060ce660, 8)
        D_060ce5e0.pri = 0;
    }
    if (isset(D_060ce5e0.ratio)) {
        COPY(D_06064e88, D_060cec78, 4)
        D_060ce5e0.ratio = 0;
    }
    if (isset(D_060ce5e0.off)) {
        COPY(D_06064e8c, D_060ce630, 3)
        D_060ce5e0.off = 0;
    }
    if (isset(D_060ce5e0.cyc)) {
        COPY(D_06064e90, D_060ce618, 4)
        D_060ce5e0.cyc = 0;
    }
    if (isset(D_060ce5e0.line)) {
        COPY(D_06064e94, D_060ce640, 4)
        D_060ce5e0.line = 0;
    }
    if (isset(D_060ce5e0.back)) {
        COPY(D_06064e98, D_060ce5d0, 8)
        D_060ce5e0.back = 0;
    }
}
