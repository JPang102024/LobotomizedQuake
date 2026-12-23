typedef struct { int y; short flags; char *s; } line_t;     /* 12 bytes */
extern int D_06074bd8, D_06065888, D_06065970, D_0605bc30, D_06074b58, D_06074b54, D_06074b50, D_0605bc34, D_06074b68, D_0605bf34, D_0605bc28, D_06074c64, D_06074ca4;
extern int D_0605bf3c[], D_0605bc70[][17], D_060748b0[][17], D_0605bc5c[];
extern char D_06074b80[], D_060657a8[], D_0600cd34[];
extern line_t D_0605b3b8[];
extern int D_06074a04, D_06074bcc, D_06074a34, D_06074b30, D_06074b5c, D_06074b38;
extern struct { int flags, f4; short s8, s10, s12, s14; int hp; char pad[90]; char level; } D_06074a40;
extern void func_06009d00(), func_0603d618(), func_060121a4(), func_060090c8();
extern void func_06012434(int, int, int, unsigned short, unsigned short, char *);
#define MIN(a, b) ((a) > (b) ? (b) : (a))

/* The screen between levels: a story text, the rolling credits, or the level's totals. */
void func_0600e4b4(void)
{
    char s[8];
    int i, j, y, k, n, x, first, w;
    char *p;

    /* every few seconds: "press A to continue", and that the game can be saved */
    if (!D_06074bd8 && !D_06065888) {
        func_06009d00(D_0605bf3c[D_06065970]);
        if (func_06031aa0())
            D_06065970 = !D_06065970;
        if (D_0605bc30)
            D_06065970 = 0;
        D_06074bd8 = 120;
    }
    /* the story: whole lines first, then the line that is being typed */
    if (D_06074b58) {
        j = 0;
        y = -64;
        s[1] = 0;
        s[0] = -93;
        func_0603d618(-144, -96, s, 0, 64);
        for (; j < D_06074b54; j++) {
            func_060121a4(D_060748b0[D_06074b50][j], y, 1, D_0605bc70[D_06074b50][j]);
            y += 8;
        }
        if (D_06074b54 < D_0605bc5c[D_06074b50])
            func_060121a4(D_060748b0[D_06074b50][j], y, 1, D_06074b80);
    /* the credits: D_06074b68 is how far they have rolled */
    } else if (D_0605bc34) {
        first = 1;
        D_06074b68++;
        if (!D_0605bf34)
            D_06065888 = 150;
        else
            D_06065888 = 0;
        /* level 33 shows them for ever, the others go back to the title screen at the end */
        if (D_0605bc28 == 33 && D_06074b68 > 2430)
            D_0605bf34 = 1;
        if (D_0605bc28 == 33 && D_06074b68 > 3500) {
            D_06074b68 = 0;
            D_06074c64 = 0;
        } else if (D_0605bc28 != 33 && D_06074b68 == 2430) {
            D_06074ca4 = 1;
            func_060090c8(4, 1);
        }
        /* only the lines that are on the screen; n is how far down a line is */
        for (i = D_06074c64; i < MIN(D_06074c64 + 26, 180); i++) {
            n = D_0605b3b8[i].y - D_06074b68;
            if (n > 10)
                break;
            if (n > -240) {
                if (first) {
                    first = 0;
                    D_06074c64 = i;
                }
                k = 0;
                /* a text may have several lines; each is centred */
                p = D_0605b3b8[i].s;
                do {
                    D_060657a8[k++] = *p;
                    if (*p == 10 || !*p) {
                        D_060657a8[k - 1] = 0;
                        x = -func_0601259c(1, D_060657a8) / 2;
                        if (x) {
                            /* lines for only one of the two endings; else the colour of the line */
                            if ((D_0605bc28 == 33 && (D_0605b3b8[i].flags & 8)) || (D_0605bc28 != 33 && (D_0605b3b8[i].flags & 16)))
                                ;
                            else if (D_0605b3b8[i].flags & 1)
                                func_06012434(x, D_0605b3b8[i].y - D_06074b68 + 120, 1, 0xa95f, 0xa959, D_060657a8);
                            else if (D_0605b3b8[i].flags & 2)
                                func_06012434(x, D_0605b3b8[i].y - D_06074b68 + 120, 1, 0xfd4a, 0xe54a, D_060657a8);
                            else if (D_0605b3b8[i].flags & 4)
                                func_06012434(x, D_0605b3b8[i].y - D_06074b68 + 120, 1, 0xabea, 0xab2a, D_060657a8);
                            else
                                func_060121a4(x, D_0605b3b8[i].y - D_06074b68 + 120, 1, D_060657a8);
                        }
                        k = 0;
                    }
                    if (!*p)
                        break;
                    p++;
                } while (1);
            }
        }
    } else {
        /* the totals: pictures with the words, then time, secrets and kills */
        s[1] = 0;
        s[0] = -99;
        func_0603d618(-96, -96, s, 0, 64);
        s[0] = -98;
        func_0603d618(-148, -52, s, 0, 0);
        s[0] = -97;
        func_0603d618(-148, -12, s, 0, 0);
        s[0] = -96;
        func_0603d618(-148, 28, s, 0, 0);
        s[0] = -95;
        func_0603d618(67, -52, s, 0, 0);
        s[0] = -94;
        func_0603d618(67, -12, s, 0, 0);
        s[0] = -94;
        func_0603d618(67, 28, s, 0, 0);
        w = func_06012160(s, D_06074a04, 23);
            func_0603d618(w - 5, -52, s, 23, 0);
        func_06043fd4(s, D_0600cd34, D_06074bcc);
        func_0603d618(80, -52, s, 23, 0);
        /* the last level shows the totals of the whole game */
        if (D_06074a40.level == 32) {
            w = func_06012160(s, D_06074a40.s14, 23);
            func_0603d618(w - 5, -12, s, 23, 0);
            w = func_06012160(s, D_06074a40.s12, 23);
            func_0603d618(w + 80, -12, s, 23, 0);
            w = func_06012160(s, D_06074a40.s10, 23);
            func_0603d618(w - 5, 28, s, 23, 0);
            w = func_06012160(s, D_06074a40.s8, 23);
            func_0603d618(w + 80, 28, s, 23, 0);
        } else {
            w = func_06012160(s, D_06074a34, 23);
            func_0603d618(w - 5, -12, s, 23, 0);
            w = func_06012160(s, D_06074b30, 23);
            func_0603d618(w + 80, -12, s, 23, 0);
            w = func_06012160(s, D_06074b5c, 23);
            func_0603d618(w - 5, 28, s, 23, 0);
            w = func_06012160(s, D_06074b38, 23);
            func_0603d618(w + 80, 28, s, 23, 0);
        }
    }
}
