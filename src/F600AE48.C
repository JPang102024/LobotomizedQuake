#include "ENT.H"
#include "FIXED.H"
typedef struct { int a, b; } item_t;
typedef struct { short a[9], nx, ny, nz, pad[2]; } sect_t;     /* 28 bytes */
extern item_t *D_060647a8[];
extern sect_t *D_060745b8;
extern int D_06074c80[], D_0605bc44, D_0605bc48, D_0605bebc, D_0605becc, D_0605bedc, D_06074b4c, D_0605bc3c, D_0605bed8, D_0605bed4, D_0605bed0, D_06074a30;
extern int D_06074a40[];
extern info_t *D_06074b74;
extern volatile char D_0607489a, D_0607488c;
extern volatile short D_06074884, D_06074892, D_06074858, D_06074898;
extern char D_06061bf0[], D_06061bf1, D_06061bf3, D_06061bf6, D_06061bf7, D_0605bec0, D_0605bec8, D_0605bee0;
extern unsigned short D_06061be0[];
extern short D_060b0a40[];
extern int func_0604b75c(), func_0604b710(), func_0604b950(), func_06013018();
extern void func_0601df28(), func_0603250c();

/* Go straight ahead with strength s. When swimming, also up or down: where the player looks. */
static __inline__ void walk(vec_t *acc, int ang, int s, int swim)
{
    acc->x += func_0604b710(ang) * -s >> 2;
    acc->z += func_0604b75c(ang) * s >> 2;
    if (swim)
        acc->y += func_0604b710(D_06074c80[1]) * s >> 2;
}

/* the same, backwards */
static __inline__ void back(vec_t *acc, int ang, int s, int swim)
{
    acc->x += func_0604b710(ang) * s >> 2;
    acc->z += func_0604b75c(ang) * -s >> 2;
    if (swim)
        acc->y += func_0604b710(D_06074c80[1]) * -s >> 2;
}

/* Walking and swimming: turn, look, step and jump, for one screen refresh.
   pad holds the buttons (0 while down), changed the ones that differ from the last time.
   D_06074c80[0] is the direction and [1] how far up the player looks; D_0605bc48 and D_0605bc44
   are the speeds at which they turn. D_0607489a = analog pad, D_0607488c = analog triggers.
   D_0605bedc is about the look button: 0 = up, 1 = down, 2 = down and used to look,
   3 = just let go, so the view may go back to level. */
void func_0600ae48(unsigned short pad, unsigned short changed)
{
    vec_t acc, n;
    int down = 0, up = 0, left = 0, right = 0, swim = 0, ang, moving, w, v, max, turn;

    /* the Jevons-Control cheat has its own fixed buttons */
    if (D_0605becc) {
        D_06061bf0[0] = 6;
        D_06061bf0[1] = 7;
        D_06061bf0[2] = 0;
        D_06061bf0[3] = 0;
        D_06061bf0[4] = 0;
        D_06061bf0[5] = 3;
        D_06061bf0[6] = 4;
        D_06061bf0[7] = 2;
    }
    /* swim when under water, or anywhere with the Zero-G cheat */
    if (((D_06074b74->flags & 16) && D_06074b4c > 2) || (D_06074a40[7] & 16))
        swim = 1;
    acc.x = 0;
    acc.y = 0;
    acc.z = 0;
    ang = D_06074c80[0];
    moving = 0;
    /* walking strength, fastest turn, and how quickly turning speeds up */
    w = 52;
    max = 200000;
    turn = 12000;
    if (D_0605bedc == 3) {
        D_0605bedc = 0;
        D_0605bec0 = 1;
    }
    if (D_0605bedc)
        D_0605bec0 = 0;
    /* bring the view back to level; on a slope, level follows the ground */
    else if (D_0605bec0) {
        int a, d, t;

        /* how steep is the ground in the direction the player faces? */
        if (D_06074b74->s72 != -1) {
            t = func_06013018(D_06074c80[0] + 0x5a0000);
            n.x = D_060745b8[D_06074b74->s72].nx << 2;
            n.y = D_060745b8[D_06074b74->s72].ny << 2;
            n.z = D_060745b8[D_06074b74->s72].nz << 2;
            d = FIXED_MUL(n.x, func_0604b75c(t)) + FIXED_MUL(n.z, func_0604b710(t));
            a = func_0604b950(FIXED_MUL(d, n.y), 0x10000);
        } else
            a = 0;
        /* do nothing on slopes over 20 degrees; go one eighth of the way each time */
        if (abs(a) <= 0x13ffff) {
            if (abs(a) <= 0xffff)
                a = 0;
            d = a - D_06074c80[1];
            if (abs(d) <= 0xffff)
                D_06074c80[1] = a;
            else
                D_06074c80[1] += d >> 3;
        }
    }
    /* Jevons-Control: the stick looks, two buttons walk */
    if (D_0605becc) {
        D_0605bc44 = 0;
        D_06074c80[1] = (D_06074c80[1] * 15 + (D_06074884 << 16)) >> 4;
        if (!(pad & 16)) {
            walk(&acc, ang, w, swim);
            moving = 1;
        }
        if (!((pad >> 8) & 1)) {
            back(&acc, ang, w, swim);
            moving = 1;
        }
    /* look button down: up and down look instead of walking. flip is the "Invert look" option */
    } else if (!(D_06061be0[D_06061bf3] & pad)) {
        char flip = D_060647a8[3][11].a;
        int a, b;
        short k;

        k = flip ? -D_06074884 : D_06074884;
        v = k;
        b = flip ? 0x2000 : 0x1000;
        a = flip ? 0x1000 : 0x2000;
        if (D_0605bedc == 0 || D_0605bedc == 3)
            D_0605bedc = 1;
        /* with the analog stick; tiny movements do not count */
        if (D_0607489a) {
            if (v < -3) {
                D_0605bc44 += v << 6;
                if (D_0605bc44 < -max)
                    D_0605bc44 = -max;
                D_0605bedc = 2;
                right = 1;
            }
            if (v > 3) {
                D_0605bc44 += v << 6;
                if (D_0605bc44 > max)
                    D_0605bc44 = max;
                D_0605bedc = 2;
                left = 1;
            }
        /* with the direction buttons */
        } else {
            if (!(pad & a)) {
                D_0605bc44 += 10000;
                if (D_0605bc44 > max)
                    D_0605bc44 = max;
                D_0605bedc = 2;
                left = 1;
            }
            if (!(pad & b)) {
                D_0605bc44 -= 10000;
                if (D_0605bc44 < -max)
                    D_0605bc44 = -max;
                D_0605bedc = 2;
                right = 1;
            }
        }
    /* look button up: walk */
    } else {
        if (D_0607489a) {
            acc.x += func_0604b710(ang) * D_06074884 * 2 >> 4;
            acc.z -= func_0604b75c(ang) * D_06074884 * 2 >> 4;
            if (swim)
                acc.y -= func_0604b710(D_06074c80[1]) * D_06074884 * 3 >> 4;
            if (abs(D_06074884) > 64)
                moving = 1;
        } else {
            if (!((pad >> 12) & 1)) {
                walk(&acc, ang, w, swim);
                moving = 1;
            }
            if (!((pad >> 13) & 1)) {
                back(&acc, ang, w, swim);
                moving = 1;
            }
        }
        if (D_0605bedc && D_0605bedc != 3) {
            if (D_0605bedc == 1)
                D_0605bedc = 3;
            /* the "Lookspring" option: level the view again as soon as the player walks */
            else if (D_0605bedc == 2 && D_060647a8[3][9].b) {
                if (moving)
                    D_0605bedc = 3;
            } else
                D_0605bedc = 0;
        }
    }
    /* stop looking up when nothing asks for it */
    if (!left && D_0605bc44 > 0) {
        if (D_0605bc44 >= 65000)
            D_0605bc44 -= 65000;
        else
            D_0605bc44 = 0;
    }
    /* the same for down. The original forgot a minus sign in the test (65000 for -65000), so
       this goes a little past zero at the end */
    if (!right && D_0605bc44 < 0) {
        if (D_0605bc44 <= 65000)
            D_0605bc44 += 65000;
        else
            D_0605bc44 = 0;
    }
    /* step left: analog trigger, or the button */
    if (D_0607488c && D_06061be0[D_06061bf6] == 8) {
        acc.x -= func_0604b75c(ang) * D_06074892 >> 4;
        acc.z -= func_0604b710(ang) * D_06074892 >> 4;
        if (abs(D_06074892) > 64)
            moving = 1;
    } else if (!(D_06061be0[D_06061bf6] & pad)) {
        acc.x -= func_0604b75c(ang) * 60 >> 2;
        acc.z -= func_0604b710(ang) * 60 >> 2;
        moving = 1;
    }
    /* step right */
    if (D_0607488c && D_06061be0[D_06061bf7] == 128) {
        acc.x += func_0604b75c(ang) * D_06074858 >> 4;
        acc.z += func_0604b710(ang) * D_06074858 >> 4;
        if (abs(D_06074858) > 64)
            moving = 1;
    } else if (!(D_06061be0[D_06061bf7] & pad)) {
        acc.x += func_0604b75c(ang) * 60 >> 2;
        acc.z += func_0604b710(ang) * 60 >> 2;
        moving = 1;
    }
    /* turn: the stick, with some smoothing, or left and right */
    if (D_0607489a) {
        v = D_0605bc48 * 15 + -D_06074898 * 1700;
        v >>= 4;
        D_0605bc48 = v;
        if (D_06074898 > -3 && v > 0) {
            D_0605bc48 = v - 35000;
            if (D_0605bc48 < 0)
                D_0605bc48 = 0;
        }
        if (D_06074898 <= 2 && D_0605bc48 < 0) {
            D_0605bc48 += 35000;
            if (D_0605bc48 > 0)
                D_0605bc48 = 0;
        }
        if (D_0605bc48 < -max)
            D_0605bc48 = -max;
        if (D_0605bc48 > max)
            D_0605bc48 = max;
    } else {
        if (!((pad >> 15) & 1)) {
            D_0605bc48 -= turn;
            if (D_0605bc48 < -max)
                D_0605bc48 = -max;
            up = 1;
        }
        if (!up && D_0605bc48 < 0) {
            if (D_0605bc48 <= -35000)
                D_0605bc48 += 35000;
            else
                D_0605bc48 = 0;
        }
        if (!((pad >> 14) & 1)) {
            D_0605bc48 += turn;
            if (D_0605bc48 > max)
                D_0605bc48 = max;
            down = 1;
        }
        if (!down && D_0605bc48 > 0) {
            if (D_0605bc48 >= 35000)
                D_0605bc48 -= 35000;
            else
                D_0605bc48 = 0;
        }
    }
    /* jumping still works for 10 refreshes after leaving the ground */
    if (D_06074b74->s72 != -1)
        D_0605bc3c = 10;
    else if (D_0605bc3c)
        D_0605bc3c--;
    /* jump, or swim up */
    if (!(D_06061be0[D_06061bf1] & pad)) {
        if (swim)
            D_06074b74->vel.y = 0x23000;
        else if (changed & D_06061be0[D_06061bf1]) {
            D_0605bec8 = 0;
            if (D_0605bc3c) {
                D_0605bc3c = 0;
                D_06074b74->vel.y = 0x46000;
                func_0601df28(0, D_060b0a40[0] + 15);
            }
        }
    } else
        D_0605bed8 = 0;
    if (!D_06074b4c)
        D_0605bec8 = 0;
    /* just come up out of the water: keep hopping */
    if (D_0605bec8) {
        if (D_0605bee0)
            D_0605bee0--;
        else {
            D_0605bee0 = 24;
            D_06074b74->vel.y = 0x18f5c;
        }
    }
    /* speed changes by one sixteenth each time, so starting and stopping is smooth */
    if (!(D_06074b74->flags & 0x2000) && (acc.x || acc.y || acc.z)) {
        D_06074b74->vel.x = (D_06074b74->vel.x * 15 + acc.x) >> 4;
        D_06074b74->vel.z = (D_06074b74->vel.z * 15 + acc.z) >> 4;
        if (swim)
            D_06074b74->vel.y = (D_06074b74->vel.y * 15 + acc.y) >> 4;
    }
    /* a slow fall. No C code ever switches it on, so it looks unused */
    if (D_0605bed8) {
        if (D_06074a40[0] & 32) {
            if (D_06074b74->vel.y < D_06074b74->f52) {
                D_0605bebc += D_06074b74->f52 - D_06074b74->vel.y;
                D_06074b74->vel.y = D_06074b74->f52;
                D_0605bed4 += 3;
                if (D_0605bed4 > 360)
                    D_0605bed4 = 0;
                D_0605bebc += func_0604b710((D_0605bed4 - 180) << 16) >> 2;
            }
        } else if (D_06074b74->vel.y < (-2 << 16))
            D_06074b74->vel.y = -2 << 16;
    /* fastest fall */
    } else if (D_06074b74->vel.y < (-80 << 16))
        D_06074b74->vel.y = -80 << 16;
    /* walking makes the weapon swing and the view bob */
    if (moving) {
        D_0605bed0++;
        if (D_0605bed0 > 20) {
            func_0603250c(1);
            D_0605bebc -= 0x2000;
        }
        if (D_0605bed0 > 40)
            D_0605bed0 = 0;
    } else {
        func_0603250c(0);
        D_0605bed0 = 0;
    }
    /* gravity: half in water and none while swimming under it, none with Zero-G */
    if (D_06074a30) {
        D_06074b74->f52 = moving && D_06074b4c == 3 ? 0 : 0x2800;
    } else if (D_06074a40[7] & 16)
        D_06074b74->f52 = 0;
    else
        D_06074b74->f52 = 0x5000;
}
