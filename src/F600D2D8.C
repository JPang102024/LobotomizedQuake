#include "ENT.H"
typedef struct { short a[6], first, last, flags, pad[5]; } sect_t;     /* 28 bytes */
typedef struct { unsigned short v[4]; short sect, flags, pad[7], nx, ny, nz; int d; int *obj; } wall_t;   /* 40 bytes */
typedef struct { short kind; char pad[142]; } fake_t;
extern int D_0605bdc8, D_06074c5c, D_06074bdc, D_06074a30, D_06074b4c, D_06074b34, D_06074b70, D_06074a40[];
extern info_t *D_06074b74;
extern ent_t *D_06074a2c;
extern sect_t *D_060745b8;
extern wall_t *D_0607459c;
extern short D_060b0a40[];
extern void func_0601df28(), func_0600a4b4();

/* What the player is wading in, how deep, and the harm it does.
   D_06074a30: 0 nothing, 1 water, 2 lava, 3 slime, 4 the sky under a hole in the floor.
   D_06074b4c: 0 dry, 1 feet, 2 waist, 3 all under. D_0605bdc8 is the air that is left. */
void func_0600d2d8(void)
{
    fake_t by;
    int i, h, d;

    if (D_0605bdc8)
        D_0605bdc8--;
    if (D_06074c5c)
        D_06074c5c--;
    if (D_06074bdc)
        D_06074bdc--;
    D_06074a30 = 0;
    if (D_06074b74->flags & 16) {
        D_06074a30 = 1;
        /* under water */
        if (D_060745b8[D_06074b74->sect].flags & 1) {
            if (D_06074b4c != 3)
                func_0601df28(0, D_060b0a40[0] + 4);
            D_06074b4c = 3;
            if (D_060745b8[D_06074b74->sect].flags & 64)
                D_06074a30 = 2;
            else if (D_060745b8[D_06074b74->sect].flags & 128)
                D_06074a30 = 3;
        } else {
            /* standing in it: the floor says what it is */
            for (i = D_060745b8[D_06074b74->sect].first; i <= D_060745b8[D_06074b74->sect].last; i++) {
                if (D_0607459c[i].ny > 0) {
                    if (D_0607459c[i].flags & 0x80) {
                        D_06074a30 = 2;
                        break;
                    }
                    if (D_0607459c[i].flags & 0x2000) {
                        D_06074a30 = 3;
                        break;
                    }
                    if (D_0607459c[i].flags & 64) {
                        D_06074a30 = 4;
                        break;
                    }
                }
            }
            /* how deep */
            h = (D_06074a2c->info->radius >> 16) + 8;
            d = h - (func_0601261c(D_06074a2c->info->sect, D_06074a2c->info) >> 16);
            D_06074b4c = d < h >> 1 ? 1 : 2;
        }
    } else
        D_06074b4c = 0;
    /* up again: gasp, louder after a long time, and 12 seconds of new air */
    if (D_06074b4c != 3) {
        if (D_0605bdc8 == 0)
            func_0601df28(0, D_060b0a40[0] + 6);
        else if (D_0605bdc8 <= 239)
            func_0601df28(0, D_060b0a40[0] + 5);
        D_0605bdc8 = 360;
        D_06074b34 = 2;
    /* no air left: 2 harm, then a little more every second */
    } else if (D_0605bdc8 == 0) {
        if (D_06074c5c == 0) {
            D_06074b34 += 2;
            if (D_06074b34 > 15)
                D_06074b34 = 10;
            by.kind = 102;
            func_0600a4b4(D_06074b34, &by);
            D_06074c5c = 30;
        }
    }
    /* lava: 10 to 30 harm five times a second, or once a second with the Biosuit */
    if (D_06074a30 == 2) {
        if (D_06074bdc == 0) {
            if (D_06074b70)
                D_06074bdc = 30;
            else
                D_06074bdc = 6;
            by.kind = 103;
            func_0600a4b4(D_06074b4c * 10, &by);
        }
    /* slime: 4 to 12 harm a second, and none with the Biosuit */
    } else if (D_06074a30 == 3) {
        if (D_06074bdc == 0 && D_06074b70 == 0) {
            by.kind = 104;
            func_0600a4b4(D_06074b4c * 4, &by);
            D_06074bdc = 30;
        }
    /* fell out of the level: dead at once */
    } else if (D_06074a30 == 4) {
        by.kind = 96;
        func_0600a4b4(D_06074a40[4] * 4, &by);
    }
}
