typedef struct { int w, h; unsigned char data[1]; } rle_t;
extern rle_t *D_0606b57c[];
extern short *D_0606b4bc[];

/* decode run-length image idx into dst (16-bit pixels via palette); returns bytes written */
int func_0602f260(int idx, short *dst)
{
    rle_t *img = D_0606b57c[idx];
    int w = img->w, h = img->h;
    short *pal = D_0606b4bc[idx];
    int n = w * h, i = 0, run;
    unsigned char *src = img->data;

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
    return w * h * 2;
}
