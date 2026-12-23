#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "FIXED.H"
typedef struct { char pad[16]; info_t *info; int f20; short state; } deb_t;
extern deb_t *D_06069f98[50];

/* rotate all free debris about (cx, cz) */
void func_06021340(int ang, int cx, int cz)
{
    int i, c, s, x, z;

    for (i = 0; i < 50; i++) {
        if (D_06069f98[i] && D_06069f98[i]->state <= 1) {
            c = func_0604b75c(ang);
            s = func_0604b710(ang);
            x = D_06069f98[i]->info->pos.x - cx;
            z = D_06069f98[i]->info->pos.z - cz;
            D_06069f98[i]->info->pos.x = FIXED_MUL(c, x) - FIXED_MUL(s, z) + cx;
            D_06069f98[i]->info->pos.z = FIXED_MUL(c, z) + FIXED_MUL(s, x) + cz;
            x = D_06069f98[i]->info->vel.x;
z = D_06069f98[i]->info->vel.z;
D_06069f98[i]->info->vel.x = FIXED_MUL(c, x) - FIXED_MUL(s, z);
D_06069f98[i]->info->vel.z = FIXED_MUL(c, z) + FIXED_MUL(s, x);
        }
    }
}
