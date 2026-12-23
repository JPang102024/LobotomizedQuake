typedef struct { unsigned short r[8]; unsigned short pri[8]; unsigned short e[4]; } vdp_a_t;
typedef struct { unsigned short r[12]; unsigned short b[8]; unsigned short c[16]; } vdp_b_t;
typedef struct { int a0, a1, s0, s1, a2, a3, s2, s3; unsigned short h[6]; int z[5]; } vdp_c_t;
typedef struct { unsigned short r[6]; int z; } vdp_d_t;
typedef struct { unsigned short r[12]; int z0, z1; } vdp_e_t;
extern int D_06074424;
extern vdp_a_t D_060ce3b0;
extern vdp_b_t D_060ce3e0;
extern vdp_c_t D_060ce580;
extern vdp_d_t D_060ce440;
extern vdp_e_t D_060ce560;
extern unsigned short D_06064e54;

/* initialise the VDP2 register shadows */
void func_0603f4c0(void)
{
    unsigned short i;

    D_06074424 = 0x25f80000;
    D_060ce3b0.r[0] = 0x8000;
    D_060ce3b0.r[1] = 0;
    D_060ce3b0.r[3] = 0;
    D_060ce3b0.r[6] = 0;
    D_060ce3b0.r[7] = 0x2000;
    for (i = 0; i < 8; i++)
        D_060ce3b0.pri[i] = 0xffff;
    D_060ce3b0.e[0] = 0;
    D_060ce3b0.e[1] = 0;
    D_060ce3b0.e[2] = 0;
    D_060ce3b0.e[3] = 0;
    D_060ce3e0.r[0] = 0;
    D_060ce3e0.r[1] = 0;
    D_060ce3e0.r[2] = 0;
    D_060ce3e0.r[3] = 0;
    D_060ce3e0.r[4] = 0;
    D_060ce3e0.r[5] = 0;
    D_060ce3e0.r[6] = 0;
    D_060ce3e0.r[7] = 0;
    D_060ce3e0.r[8] = 0;
    D_060ce3e0.r[9] = 0;
    D_060ce3e0.r[10] = 0;
    D_060ce3e0.r[11] = 0;
    for (i = 0; i < 8; i++)
        D_060ce3e0.b[i] = 0;
    for (i = 0; i < 16; i++)
        D_060ce3e0.c[i] = 0;
    D_060ce580.a0 = 0;
    D_060ce580.a1 = 0;
    D_060ce580.s0 = 0x10000;
    D_060ce580.s1 = 0x10000;
    D_060ce580.a2 = 0;
    D_060ce580.a3 = 0;
    D_060ce580.s2 = 0x10000;
    D_060ce580.s3 = 0x10000;
    D_060ce580.h[0] = 0;
    D_060ce580.h[1] = 0;
    D_060ce580.h[2] = 0;
    D_060ce580.h[3] = 0;
    D_060ce580.h[4] = 0;
    D_060ce580.h[5] = 0;
    D_060ce580.z[0] = 0;
    D_060ce580.z[1] = 0;
    D_060ce580.z[2] = 0;
    D_060ce580.z[3] = 0;
    D_060ce580.z[4] = 0;
    D_060ce440.r[0] = 0;
    D_060ce440.r[1] = 0;
    D_060ce440.r[2] = 0;
    D_060ce440.r[3] = 0;
    D_060ce440.r[4] = 0;
    D_060ce440.r[5] = 0;
    D_060ce440.z = 0;
    D_060ce560.r[0] = 0;
    D_060ce560.r[1] = 0;
    D_060ce560.r[2] = 0;
    D_060ce560.r[3] = 0;
    D_060ce560.r[4] = 0;
    D_060ce560.r[5] = 0;
    D_060ce560.r[6] = 0;
    D_060ce560.r[7] = 0;
    D_060ce560.r[8] = 0;
    D_060ce560.r[9] = 0;
    D_060ce560.r[10] = 0;
    D_060ce560.r[11] = 0;
    D_060ce560.z0 = 0;
    D_060ce560.z1 = 0;
    if (D_06064e54 == 0)
        D_06064e54 = 1;
}
