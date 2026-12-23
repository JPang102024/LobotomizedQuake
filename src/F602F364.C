typedef struct { int x0, y0, x1, y1, border, style; } box_t;    /* 24 bytes */
extern int D_0606b6fc;
extern int *D_0606b57c[];
extern short *D_0606b4bc[];
extern short D_06085780[];

/* unpack a zero-run/RLE sprite */
static __inline__ void unpack(int idx, short *dst)
{
    unsigned char *src;
    int *hdr;
    short *pal;
    int n, i, run;

    hdr = D_0606b57c[idx];
    pal = D_0606b4bc[idx];
    n = hdr[0] * hdr[1];
    src = (unsigned char *)(hdr + 2);
    i = 0;
    while (i < n) {
        for (run = *src++; run; run--) {
            *dst++ = 0;
            i++;
        }
        for (run = *src++; run; run--) {
            i++;
            *dst++ = pal[*src++];
        }
    }
}

static __inline__ int PACK(int b, int g, int r)
{
    g = (g << 5) | 0x8000;
    b = (b << 10) | g;
    return b | r;
}

static __inline__ unsigned short PACK2(int r, int g, int b)
{
    return (b << 10) | (g << 5) | 0x8000 | r;
}

/* draw a w by h window into VDP1 RAM: tiled background with n raised or sunken boxes */
int func_0602f364(int *tile, int arg, int w, int h, box_t *box, int n)
{
    int side[4];
    short *tex = D_06085780;
    int x, y, tx, ty, tw, th, i, k, r, g, b, d, start;
    unsigned short c;

    start = D_0606b6fc;
    tw = tile[0];
    th = tile[1];
    unpack(0, tex);
    func_0604c584();
    func_0604c584();
    ty = 0;
    for (y = 0; y < h; y++) {
        tx = 0;
        for (x = 0; x < w; x++) {
            k = 0;
            for (i = 0; i < n; i++) {
                if (x >= box[i].x0 && x < box[i].x1 && y >= box[i].y0 && y < box[i].y1
                    && (box[i].style || x <= box[i].x0 + box[i].border || y <= box[i].y0 + box[i].border
                        || x >= box[i].x1 - box[i].border || y >= box[i].y1 - box[i].border)) {
                    side[0] = x - box[i].x0 > y - box[i].y0;
                    side[1] = box[i].y0 - y > x - box[i].x1;
                    side[2] = x - box[i].x1 > y - box[i].y1;
                    side[3] = box[i].y1 - y > x - box[i].x0;
                    if (y < box[i].y0 + box[i].border && side[0] && side[1])
                        k = 1;
                    if (x >= box[i].x1 - box[i].border && !side[1] && side[2])
                        k = 2;
                    if (y >= box[i].y1 - box[i].border && !side[2] && !side[3])
                        k = 3;
                    if (x < box[i].x0 + box[i].border && side[3] && !side[0])
                        k = 4;
                    if (box[i].style == 1) {
                        if (k)
                            k = ((k + 1) & 3) + 1;
                        else
                            k = 5;
                    }
                    if (k)
                        break;
                }
            }
            c = tex[ty * tw + tx];
            if (k) {
                r = c & 31;
                g = (c >> 5) & 31;
                b = (c >> 10) & 31;
                d = 0;
                if (k == 2)
                    d = -5;
                if (k == 3)
                    d = -6;
                if (k == 1)
                    d = 6;
                if (k == 4)
                    d = 5;
                if (k == 5)
                    d = -3;
                r += d;
                g += d;
                b += d;
                if (b < 0)
                    b = 0;
                if (g < 0)
                    g = 0;
                if (r < 0)
                    r = 0;
                if (b > 31)
                    b = 31;
                if (g > 31)
                    g = 31;
                if (r > 31)
                    r = 31;
                c = (b << 10) | (short)((g << 5) | 0x8000) | r;
            }
            *(unsigned short *)(0x25c00000 + D_0606b6fc) = c;
            D_0606b6fc += 2;
            if (++tx >= tw)
                tx = 0;
        }
        if (++ty >= th)
            ty = 0;
    }
    return start;
}
