#include "PART.H"
typedef struct { short r[16]; } cmd_t;
extern int D_0606b4b8, D_0606b700, D_0606b704, D_0606b708, D_0606b70c, D_0606b710, D_0606b714;
extern volatile unsigned short D_06074856;
extern short D_060c3148;
extern void func_0603ddc8(), func_06034b44(), func_06035680(), func_06035514(), func_06035260(), func_0602fc0c();
extern void func_0604bfc4(), func_06035cb8(), func_0601d96c(), func_0603de80(), func_0601df28();

static __inline__ void sprite(int x, int y, int w, int h, int addr, int mode)
{
    cmd_t c;

    c.r[0] = 0;
    c.r[1] = 0;
    c.r[2] = mode;
    c.r[3] = 0;
    c.r[4] = addr >> 3;
    c.r[5] = (w * 32) | h;
    c.r[6] = x;
    c.r[7] = y;
    c.r[8] = 0;
    c.r[9] = 0;
    c.r[10] = 0;
    c.r[11] = 0;
    c.r[12] = 0;
    c.r[13] = 0;
    c.r[14] = 0;
    c.r[15] = 0;
    func_06035260(&c);
}

/* let the player choose an item; returns its number. The sounds are for moving and choosing */
int func_06030c4c(int move, int choose, unsigned int mode)
{
    int pressed, done, cur, chg, t;
    int pad, old;

    pressed = 0;
    done = 0;
    D_0606b714 = func_060125e0(1);
    pad = D_06074856;
    func_0603ddc8(0xfffe);
    while (1) {
        func_06034b44();
        func_06035680();
        func_06035514(160, 120);
        if (D_0606b708 >= 0)
            sprite(D_0606b70c, D_0606b710, D_0606b704, D_0606b700, D_0606b708, 168);
        func_0602fc0c(D_0606b4b8, pressed);
        func_0604bfc4();
        func_06035cb8();
        func_0601d96c();
        func_0603de80();
        if (done) {
            if (done == 1)
                return D_060c3270[D_0606b4b8].f36;
            done--;
            continue;
        }
        if (D_0606b4b8 == -1) {
            done = 2;
            continue;
        }
        old = pad;
        pad = D_06074856;
        chg = old ^ pad;
        cur = D_0606b4b8;
        if (mode == 2 || mode == 0) {
            if ((chg & 0x2000) && !(pad & 0x2000))
                D_0606b4b8 = func_06030af8(cur, 0, 1, mode);
            if ((chg & 0x1000) && !(pad & 0x1000))
                D_0606b4b8 = func_06030af8(D_0606b4b8, 0, -1, mode);
        }
        if (mode == 1 || mode == 0) {
            if ((chg & 0x4000) && !(pad & 0x4000))
                D_0606b4b8 = func_06030af8(D_0606b4b8, -1, 0, mode);
            if ((chg & 0x8000) && !(pad & 0x8000))
                D_0606b4b8 = func_06030af8(D_0606b4b8, 1, 0, mode);
        }
        if (cur != D_0606b4b8 && move >= 0)
            func_0601df28(0, move);
        t = ~pad & chg & 0xff8;
        if (t) {
            D_060c3148 = t;
            if (choose >= 0)
                func_0601df28(0, choose);
            pressed = 1;
        }
        if ((pad & 0xff8) == 0xff8 && pressed) {
            done = 5;
            pressed = 0;
        }
    }
}
