#include "PART.H"
#include "PAD.H"
typedef struct { short x, y; } pos_t;
typedef struct { int flags; int pad[15]; short year, month, day, hour, min; } save_t;
extern int D_0606b714, D_06064828, D_0606482c;
extern unsigned short D_06061b90[];
extern char D_06064830[], D_06064838[];
extern void func_060357c8(short, short, pos_t *, int);
extern void func_06035960(short, short, pos_t *, int);
extern void func_06035af8(short, short, pos_t *, int);
extern void func_06034b9c();
extern void func_060121a4(int, int, int, unsigned char *);
extern void func_06012434(int, int, int, unsigned short, unsigned short, unsigned char *);
extern short func_06016c40();
extern save_t *func_060317d4();
extern int func_06043fd4();

/* one letter: shadow 0 = normal, 1 = dark and see-through */
static __inline__ void letter(int x, int y, int font, int c, int shadow)
{
    if (shadow == 0)
        func_060124e4(x, y, font, c);
    else if (shadow == 1)
        func_06012540(x, y, font, c);
}

/* Centred text, broken into lines w wide. Takes words one by one; when the next one does not fit,
   or at a line break, draws the line so far. */
static __inline__ void centred(int x, int y, int w, int font, unsigned char *str, int shadow)
{
    int wd, cx, yy;
    unsigned char *p, *s, *start, *last;

    start = str;
    last = str - 1;
    wd = 0;
    yy = y;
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
            cx = x + ((w - wd) >> 1);
            for (s = start; s <= last; s++) {
                letter(cx, yy, font, *s, shadow);
                cx += func_060125cc(font, *s) + 1;
            }
            yy += D_0606b714;
            start = last + 1;
            wd = 0;
            if (*(char *)p == 0) {
                p--;
                if (last >= p)
                    return;
            }
            p = last + 1;
        }
    }
}

/* Text from the left, broken into lines w wide. A word that does not fit goes to the next line. */
static __inline__ void left(int x, int y, int w, int font, unsigned char *str, int shadow)
{
    int right, cx, wd, yy;
    unsigned char *p, *s, *start;

    right = x + w;
    cx = x;
    yy = y;
    start = str;
    for (p = str;; p++) {
        if (*(char *)p == ' ' || *(char *)p == 0) {
            wd = cx - 1;
            for (s = start; s < p; s++)
                wd += func_060125cc(font, *s) + 1;
            if (wd > right) {
                cx = x;
                yy += D_0606b714 + 1;
            }
            for (; start < p; start++) {
                letter(cx, yy, font, *start, shadow);
                cx += func_060125cc(font, *start) + 1;
            }
            cx += func_060125cc(font, ' ') + 1;
            start++;
        }
        if (*(char *)p == 0)
            return;
    }
}

/* the four corners of a box */
static __inline__ void rect(pos_t *p, int x, int y, int w, int h)
{
    p[0].x = x;
    p[0].y = y;
    p[1].x = x + w;
    p[1].y = y;
    p[2].x = x + w;
    p[2].y = y + h;
    p[3].x = x;
    p[3].y = y + h;
}

/* make a box one dot smaller on every side */
static __inline__ void shrink(pos_t *p)
{
    p[0].x++;
    p[0].y++;
    p[1].x--;
    p[1].y++;
    p[2].x--;
    p[2].y--;
    p[3].x++;
    p[3].y--;
}

/* Draw the parts of a menu page, one after another. sel is the chosen part, down is not zero
   while its button is held.
   Kinds of part: 0 box, 1 centred text, 2 button, 4 text from the left, 5 line that can be
   chosen, 6 saved game, 7 plain text. */
void func_0602fc0c(int sel, int down)
{
    pos_t p[5];
    char date[80], time[80];
    pos_t pt;
    pos_t r[4];
    int i, j;

    for (i = 0; i < D_0606b4b4; i++) {
        switch (D_060c3270[i].type) {
        /* a plain box */
        case 0: {
            int x, y;

            x = D_060c3270[i].x >> 16;
            y = D_060c3270[i].y >> 16;
            p[0].x = x;
            p[0].y = y;
            p[1].x = x + D_060c3270[i].f24;
            p[1].y = y;
            p[2].x = x + D_060c3270[i].f24;
            p[2].y = y + D_060c3270[i].f28;
            p[3].x = x;
            p[3].y = y + D_060c3270[i].f28;
            func_060357c8(192, D_060c3270[i].f32, p, 0);
            break;
        }
        /* a button: box, black edge, then light and dark lines so that it looks raised */
        case 2: {
            int x, y;
            int mode;

            mode = 192;
            x = D_060c3270[i].x >> 16;
            y = D_060c3270[i].y >> 16;
            /* half see-through when it is not the chosen one */
            if (i != sel)
                mode |= 2;
            p[0].x = x;
            p[0].y = y;
            p[1].x = x + D_060c3270[i].f24;
            p[1].y = y;
            p[2].x = x + D_060c3270[i].f24;
            p[2].y = y + D_060c3270[i].f28;
            p[3].x = x;
            p[3].y = y + D_060c3270[i].f28;
            func_060357c8(mode, 0xfd8c, p, 0);
            func_06035960(mode, 0x8000, p, 0);
            shrink(p);
            p[4] = p[0];
            /* raised, or pushed in while the button is held */
            if (i != sel || !down) {
                func_06035af8(mode, 0xff39, &p[0], 0);
                func_06035af8(mode, 0xd4a5, &p[1], 0);
                func_06035af8(mode, 0xd4a5, &p[2], 0);
                func_06035af8(mode, 0xff39, &p[3], 0);
            } else {
                func_06035960(mode, 0x8000, p, 0);
                shrink(p);
                func_06035960(mode, 0xd4a5, p, 0);
            }
            /* its name, in the middle */
            x = D_060c3270[i].x >> 16;
            x += D_060c3270[i].f24 / 2;
            y = D_060c3270[i].y >> 16;
            y += D_060c3270[i].f28 / 2;
            y -= D_0606b714 / 2;
            x -= func_0601259c(1, D_060c3270[i].f40) / 2;
            left(x, y, D_060c3270[i].f24, 1, (unsigned char *)D_060c3270[i].f40, 0);
            break;
        }
        /* centred text; the shadow is drawn twice to make it darker */
        case 1: {
            int x, y;

            x = D_060c3270[i].x >> 16;
            y = D_060c3270[i].y >> 16;
            centred(x + 1, y + 1, D_060c3270[i].f24, 1, (unsigned char *)D_060c3270[i].f40, 1);
            centred(x + 1, y + 1, D_060c3270[i].f24, 1, (unsigned char *)D_060c3270[i].f40, 1);
            centred(x, y, D_060c3270[i].f24, 1, (unsigned char *)D_060c3270[i].f40, 0);
            break;
        }
        /* the same from the left */
        case 4: {
            int x, y;

            x = D_060c3270[i].x >> 16;
            y = D_060c3270[i].y >> 16;
            left(x + 1, y + 1, D_060c3270[i].f24, D_060c3270[i].f32, (unsigned char *)D_060c3270[i].f40, 1);
            left(x + 1, y + 1, D_060c3270[i].f24, D_060c3270[i].f32, (unsigned char *)D_060c3270[i].f40, 1);
            left(x, y, D_060c3270[i].f24, D_060c3270[i].f32, (unsigned char *)D_060c3270[i].f40, 0);
            break;
        }
        case 7: {
            int x, y;

            x = D_060c3270[i].x >> 16;
            y = D_060c3270[i].y >> 16;
            func_060121a4(x, y, D_060c3270[i].f32, D_060c3270[i].f40);
            break;
        }
        /* a line that can be chosen; the chosen one slowly changes colour, following a sine wave */
        case 5:
            if (i == sel) {
                int k;

                k = func_0604b710(D_06064828) >> 12;
                D_06064828 += 0x80000;
                if (D_06064828 > 0xb40000)
                    D_06064828 -= 0x1680000;
                func_06012434(D_060c3270[i].x >> 16, D_060c3270[i].y >> 16, 2, D_06061b90[k + 16], D_06061b90[16 - k], D_060c3270[i].f40);
            } else
                func_060121a4(D_060c3270[i].x >> 16, D_060c3270[i].y >> 16, 2, D_060c3270[i].f40);
            break;
        /* a saved game: date, time, and six small pictures of what the player had */
        case 6: {
            save_t *t;

            t = func_060317d4(D_060c3270[i].f32);
            func_06043fd4(date, "%d/%d/%02d", t->month, t->day, (t->year + 80) % 100);
            func_06043fd4(time, "%d:%02d", t->hour, t->min);
            if (i == sel) {
                int k;

                k = func_0604b710(D_0606482c) >> 12;
                r[0].x = (D_060c3270[i].x >> 16) - 4;
                r[0].y = (D_060c3270[i].y >> 16) - 1;
                r[1].x = r[0].x + 310;
                r[1].y = r[0].y;
                r[2].x = r[0].x + 310;
                r[2].y = r[0].y + 23;
                r[3].x = r[0].x;
                r[3].y = r[0].y + 23;
                func_060357c8(40, 0x8c42, r, 0);
                D_0606482c += 0x80000;
                if (D_0606482c > 0xb40000)
                    D_0606482c -= 0x1680000;
                func_06012434(D_060c3270[i].x >> 16, D_060c3270[i].y >> 16, 2, D_06061b90[k + 16], D_06061b90[16 - k], date);
                func_06012434((D_060c3270[i].x >> 16) + 93, D_060c3270[i].y >> 16, 2, D_06061b90[k + 16], D_06061b90[16 - k], time);
            } else {
                func_060121a4(D_060c3270[i].x >> 16, D_060c3270[i].y >> 16, 2, date);
                func_060121a4((D_060c3270[i].x >> 16) + 93, D_060c3270[i].y >> 16, 2, time);
            }
            pt.y = D_060c3270[i].y >> 16;
            pt.x = (D_060c3270[i].x >> 16) + 135;
            /* six pictures: the full one if the player had it, else the empty one */
            for (j = 0; j < 6; j++) {
                pt.y = (D_060c3270[i].y >> 16) + D_06064838[j];
                if ((t->flags >> j) & 1)
                    func_06034b9c(0, 40, 0, func_06016c40(j), &pt, 0);
                else
                    func_06034b9c(0, 42, 0, func_06016c40(j + 6), &pt, 0);
                pt.x += D_06064830[j];
            }
            break;
        }
        }
    }
}
