#include "PART.H"
extern int D_0606b4b8, D_0606b6fc, D_0606b700, D_0606b704, D_0606b708, D_0606b70c, D_0606b710, D_0606b714;
extern int D_0606b4bc[], D_0606b57c[], D_06064870[];
extern int func_060125e0(), func_0602f364(), func_060125cc();
extern int func_06030c4c();

static __inline__ void text(int x, int y, int w, int str)
{
    D_060c3270[D_0606b4b4].x = x << 16;
    D_060c3270[D_0606b4b4].y = (y) << 16;
    D_060c3270[D_0606b4b4].f24 = w;
    D_060c3270[D_0606b4b4].type = 1;
    D_060c3270[D_0606b4b4].f40 = str;
    D_0606b4b4++;
}

static __inline__ void button(int x, int y, int w, int h, int str, int id)
{
    D_060c3270[D_0606b4b4].x = x << 16;
    D_060c3270[D_0606b4b4].y = y << 16;
    D_060c3270[D_0606b4b4].f24 = w;
    D_060c3270[D_0606b4b4].f28 = h;
    D_060c3270[D_0606b4b4].f36 = id;
    D_060c3270[D_0606b4b4].type = 2;
    D_060c3270[D_0606b4b4].f40 = str;
    if (D_0606b4b8 == -1)
        D_0606b4b8 = D_0606b4b4;
    D_0606b4b4++;
}

static __inline__ void open(int w, int h, int *r, int n)
{
    int x, y;

    x = -w / 2;
    y = -h / 2;
    D_0606b70c = x;
    D_0606b710 = y;
    D_0606b704 = w;
    D_0606b700 = h;
    D_0606b708 = func_0602f364(D_0606b57c[0], D_0606b4bc[0], w, h, r, n);
}

/* height of the text when it is broken into lines w wide */
static __inline__ int wrap(int w, int font, unsigned char *str)
{
    int wd, cx, h;
    unsigned char *p, *s, *start, *last;

    start = str;
    last = str - 1;
    wd = 0;
    h = 0;
    for (p = str;; p++) {
        if (*(char *)p == ' ' || *(char *)p == 0 || *(char *)p == '\n') {
            cx = wd;
            for (s = last + 1; s < p; s++)
                cx += func_060125cc(font, *s) + 1;
            if (cx < w) {
                last = p - 1;
                wd = cx;
                if (*(char *)p == ' ')
                    continue;
            }
            for (s = start; s <= last; s++)
                func_060125cc(font, *s);
            h += D_0606b714;
            start = last + 1;
            wd = 0;
            if (*(char *)p == 0) {
                p--;
                if (last >= p)
                    {
                    wd = h + 20;
                    goto done;
                }
            }
            p = last + 1;
        }
    }
done:
    return wd;
}

static __inline__ int row(int h, int bh)
{
    int y = h / 2 - 13;

    return y - bh;
}

/* open a window w wide with a wrapped text and its buttons */
int func_06031244(unsigned char *str, int w)
{
    int bw = 80, bh = 20, gap = 20;
    int tall, top;

    D_0606b4b4 = 0;
    D_0606b4b8 = -1;
    D_0606b708 = -1;
    top = 0;
    D_0606b714 = func_060125e0(1);
    w = (w + 7) & -8;
    top = wrap(w - 30, 1, str);
    tall = top + 40;
    D_06064870[2] = w;
    D_06064870[3] = tall;
    D_06064870[8] = w - 9;
    D_06064870[9] = top;
    D_0606b6fc = 0x40000;
    open(w, tall, D_06064870, 2);
    text(-w / 2 + 15, -tall / 2 + 12, w - 30, (int)str);
    button(-(bw * 2 + gap) / 2, row(tall, bh), bw, bh, func_0603488c(0, 3), 1);
    button(gap / 2, row(tall, bh), bw, bh, func_0603488c(0, 4), 0);
    return func_06030c4c(-1, -1, 0);
}
