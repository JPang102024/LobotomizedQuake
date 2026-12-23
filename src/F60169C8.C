typedef struct { char *data; int age; short slot; char grp, flags, pal, table; short pad; } rec_t;   /* 16 bytes */
typedef struct { int f0, f4, f8, f12, n, size; rec_t **list; int first, f32; } grp_t;   /* 36 bytes */
extern grp_t D_06063c08[6];
extern int D_06068160, D_06081410[];
extern char D_06068234[];
extern short *D_0606816c;
extern void func_0603d8ac(), func_06034a88(), func_06034704();

/* put a picture in video memory, in the place of the one unused for longest */
void func_060169c8(rec_t *r)
{
    short buf[4096];
    rec_t **p, **list;
    int oldest, best, slot, i, n, max, c, dst;
    char *data, *src;
    short *pal;

    oldest = D_06068160 + 1;
    best = -1;
    list = D_06063c08[r->grp].list;
    for (p = list; *p; p++) {
        if (!((*p)->flags & 1) && (*p)->age < oldest) {
            oldest = (*p)->age;
            best = p - list;
        }
    }
    if (p - list < D_06063c08[r->grp].n)
        slot = p - list;
    else {
        slot = best;
        D_06063c08[r->grp].list[best]->slot = -1;
    }
    D_06063c08[r->grp].list[slot] = r;
    r->slot = D_06063c08[r->grp].first + slot;
    data = r->data;
    if (r->flags & 2) {
        n = 0;
        src = data;
        max = 4096;
        if (r->grp == 4)
            max = 1024;
        while (n < max) {
            c = *(unsigned char *)src++;
            while (c) {
                D_06068234[n++] = 0;
                c--;
            }
            c = *(unsigned char *)src++;
            while (c) {
                D_06068234[n++] = *src++;
                c--;
            }
        }
        data = D_06068234;
    }
    if (r->flags & 4) {
        func_0603d8ac(D_06081410[r->table], r->data, D_06068234);
        data = D_06068234;
    }
    if (r->pal) {
        pal = D_0606816c + r->pal * 256;
        for (i = 0; i < D_06063c08[r->grp].size >> 1; i++)
            buf[i] = pal[(unsigned char)data[i]];
        data = (char *)buf;
    }
    if (r->grp == 5)
        func_06034a88(r->slot, *(short *)data);
    dst = 0x25c00000 + func_06035ca8(r->slot) * 8;
    func_06034704(data, dst, D_06063c08[r->grp].size);
}
