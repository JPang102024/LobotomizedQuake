typedef struct { char pad[12]; short first, last; char pad2[12]; } obj_t;     /* 28 bytes */
typedef struct { char pad[8]; short sect, flags; char pad2[28]; } edge_t;     /* 40 bytes */
typedef struct { char pad[12]; char count, refs; short flags; short pad2; short list[20]; char pad3[2]; } sect_t;   /* 60 bytes */
typedef struct { short h; short pad[5]; } hgt_t;                               /* 12 bytes */
extern int D_060a1788;
extern sect_t *D_060a0190[];
extern sect_t D_060a1f90[];
extern obj_t *D_060745b8;
extern edge_t *D_0607459c;
extern hgt_t D_06085780[];

/* link each visible sector to the sectors its object's edges touch */
void func_0601aa28(void)
{
    int i, j, n, k;

    for (i = 0; i < D_060a1788; i++) {
        n = D_060a0190[i] - D_060a1f90;
        for (j = D_060745b8[n].first; j <= D_060745b8[n].last; j++) {
            k = D_0607459c[j].sect;
            if (k == -1)
                break;
            if (D_0607459c[j].flags & 8)
                continue;
            if (!(D_060a1f90[k].flags & 2))
                continue;
            if (D_06085780[j].h == (short)0x8300)
                continue;
            D_060a1f90[k].list[D_060a1f90[k].count++] = n;
            D_060a1f90[n].refs++;
        }
    }
}
