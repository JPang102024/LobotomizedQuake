typedef struct { char pad[14]; short tex0, tex1; char pad2[4]; unsigned short v0; char pad3[16]; } edge_t;   /* 40 bytes */
typedef struct { char pad[4]; unsigned short start; char pad2[38]; } tex_t;                            /* 44 bytes */
typedef struct { char pad[6]; signed char light; char pad2; } vert_t;                                   /* 8 bytes */
typedef struct { char pad[44]; unsigned char *data; int level; } anim_t;
extern edge_t *D_0607459c;
extern signed char *D_060745a8;
extern vert_t *D_060745a0;
extern tex_t *D_0607458c;

/* step a light animation from its current level to 'level', patching texels and vertices */
void func_0603cf40(anim_t *a, int level)
{
    unsigned char *p = a->data;
    int cur = a->level;
    int idx, k, lo, hi;
    short v, n;

    if (p == 0)
        return;
    if (level == cur)
        return;
    while (1) {
        v = (short)((p[0] << 8) | p[1]);
        p += 2;
        k = v;
        if (v == -1)
            break;
        n = (p[0] << 8) | p[1];
        p += 2;
        if (v & 0x8000) {
            if (((unsigned short)v >> 14) & 1)
                idx = D_0607458c[D_0607459c[v & 0x3fff].tex1].start;
            else
                idx = D_0607458c[D_0607459c[v & 0x3fff].tex0].start;
            while (n--) {
                do { idx += *p++; } while (0);
                hi = level;
                if (level > *p)
                    hi = *p;
                lo = cur;
                if (lo > *p)
                    lo = *p;
                hi -= lo;
                D_060745a8[idx] -= hi;
                p++;
            }
        } else {
            idx = D_0607459c[k].v0;
            while (n--) {
                do { idx += *p++; } while (0);
                hi = level;
                if (level > *p)
                    hi = *p;
                lo = cur;
                if (lo > *p)
                    lo = *p;
                hi -= lo;
                D_060745a0[idx].light -= hi;
                p++;
            }
        }
    }
    a->level = level;
}
