typedef struct { char pad[12]; short first, last; char pad2[12]; } obj_t;              /* 28 bytes */
typedef struct { char pad[14]; short tex0, tex1; char pad2[4]; unsigned short v0, v1; char pad3[14]; } edge_t;   /* 40 bytes */
typedef struct { char pad[2]; unsigned char w, h; unsigned short start; char pad2[38]; } tex_t;   /* 44 bytes */
typedef struct { char pad[6]; char mark; char pad2; } vert_t;                           /* 8 bytes */
extern obj_t *D_060745b8;
extern edge_t *D_0607459c;
extern tex_t *D_0607458c;
extern char *D_060745a8;
extern vert_t *D_060745a0;

/* stamp 'val' over every texel and vertex used by object n's edges */
void func_060364c0(int n, int val)
{
    int i;
    int j;
    tex_t *t1;
    int size;
    tex_t *t;
    int k;
    long t2;
    unsigned short t3;
    for (i = D_060745b8[n].first; i <= D_060745b8[n].last; i++) {
        k = D_0607459c[i].tex0;
        if (((short)k) != (-1)) {
            t = &D_0607458c[(short)k];
            size = (t->h + 1) * (t->w + 1);
            for (j = t->start; j < (t->start + size); j++) {
                D_060745a8[j] = val;
            }
        }
        k = D_0607459c[i].tex1;
        if (((short)k) != (-1)) {
            t = &D_0607458c[(short)k];
            t1 = t;
            t2 = t1->h;
            j = t1->w;
            t3 = j;
            size = (t2 + 1) * (t3 + 1);
            for (j = t1->start; j < (t1->start + size); j++) {
                D_060745a8[j] = val;
            }
        }
        for (j = D_0607459c[i].v0; j <= D_0607459c[i].v1; j++) {
            D_060745a0[j].mark = val;
        }
    }
}
