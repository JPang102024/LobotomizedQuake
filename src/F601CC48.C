extern int D_06069b64[15], D_06069ba0, D_06069ba4;
extern char D_06069dd4[15], D_06063d68, D_06063d69;
extern short D_0609fd60[6][33];
typedef struct { char pad[14]; short s14; char pad2[44]; } sect_t;     /* 60 bytes */
extern sect_t D_060a1f90[1000];

/* 32-step fade with each channel delayed by dr/dg/db steps; entry 32 repeats the last */
#define MAKE_RAMP(row, dr, dg, db) {                                \
    int i, r, g, b;                                                 \
    short *q;                                                       \
    for (i = 0; i < 32; i++) {                                      \
        r = i - (dr);                                               \
        if (r < 0)                                                  \
            r = 0;                                                  \
        if (r > 31)                                                 \
            r = 31;                                                 \
        g = i - (dg);                                               \
        if (g < 0)                                                  \
            g = 0;                                                  \
        if (g > 31)                                                 \
            g = 31;                                                 \
        b = i - (db);                                               \
        if (b < 0)                                                  \
            b = 0;                                                  \
        if (b > 31)                                                 \
            b = 31;                                                 \
        *(D_0609fd60[row] + i) = 0x8000 | (b << 10) | (g << 5) | r; \
    }                                                               \
    q = &D_0609fd60[row][32];                                       \
    *q = q[-1];                                                     \
}

/* reset level state and build the fade ramps (rows 0 and 2-5) */
void func_0601cc48(void)
{
    int i;

    for (i = 0; i < 15; i++) {
        D_06069b64[i] = 0;
        D_06069dd4[i] = 0;
    }
    D_06069ba0 = 0;
    D_06069ba4 = 0;
    D_06063d68 = 0;
    D_06063d69 = 0;
    MAKE_RAMP(0, 0, 0, 0)
    MAKE_RAMP(2, 2, 0, 5)
    MAKE_RAMP(3, 0, 5, 5)
    MAKE_RAMP(4, 5, 0, 2)
    MAKE_RAMP(5, 2, 2, 2)
    {
        int j;

        for (j = 0; j < 1000; j++)
            D_060a1f90[j].s14 = 0;
    }
}
