#include "ENT.H"
#include "FIXED.H"
extern int D_06074c80[], D_0605bc44, D_0605bc48, D_06065760, D_0605bebc;
extern info_t *D_06074b74;
extern volatile char D_0607489a, D_0607488c;
extern volatile short D_06074884, D_06074892, D_06074858, D_06074898;
extern char D_06061bf6, D_06061bf7, D_06061bf1;
extern unsigned short D_06061be0[];
extern int func_0604b75c(), func_0604b710();

/* The special way to play in which the player always swims (settings bit 64): turn and look, step
   sideways, and push forward in the direction of the view. See func_0600ae48 for the names. */
void func_0600b940(unsigned short pad)
{
    vec_t a, acc;
    int left, right, up, down, v, ang, max, w;

    down = 0;
    up = 0;
    acc.x = 0;
    acc.y = 0;
    acc.z = 0;
    ang = D_06074c80[0];
    left = 0;
    right = 0;
    D_06074b74->f52 = 0;
    max = 200000;
    w = 12000;
    /* look up and down: the stick, with some smoothing, or the direction buttons */
    if (D_0607489a) {
        v = D_0605bc44 * 15 + D_06074884 * 1700;
        v >>= 4;
        D_0605bc44 = v;
        if (D_06074884 <= 2 && v > 0) {
            D_0605bc44 = v - 35000;
            if (D_0605bc44 < 0)
                D_0605bc44 = 0;
        }
        if (D_06074884 > -3 && D_0605bc44 < 0) {
            D_0605bc44 += 35000;
            if (D_0605bc44 > 0)
                D_0605bc44 = 0;
        }
        if (D_0605bc44 < -max)
            D_0605bc44 = -max;
        if (D_0605bc44 > max)
            D_0605bc44 = max;
    } else {
        if (!((pad >> 13) & 1)) {
            D_0605bc44 += 10000;
            if (D_0605bc44 > max)
                D_0605bc44 = max;
            left = 1;
        }
        if (!((pad >> 12) & 1)) {
            D_0605bc44 -= 10000;
            if (D_0605bc44 < -max)
                D_0605bc44 = -max;
            right = 1;
        }
        if (!left && D_0605bc44 > 0) {
            if (D_0605bc44 >= 65000)
                D_0605bc44 -= 65000;
            else
                D_0605bc44 = 0;
        }
        if (!right && D_0605bc44 < 0) {
            if (D_0605bc44 <= 65000)
                D_0605bc44 += 65000;
            else
                D_0605bc44 = 0;
        }
    }
    /* step left, step right: analog triggers or buttons */
    if (D_0607488c && D_06061be0[D_06061bf6] == 8) {
        acc.x -= func_0604b75c(ang) * D_06074892 >> 4;
        acc.z -= func_0604b710(ang) * D_06074892 >> 4;
    } else if (!(D_06061be0[D_06061bf6] & pad)) {
        acc.x -= func_0604b75c(ang) * 60 >> 2;
        acc.z -= func_0604b710(ang) * 60 >> 2;
    }
    if (D_0607488c && D_06061be0[D_06061bf7] == 128) {
        acc.x += func_0604b75c(ang) * D_06074858 >> 4;
        acc.z += func_0604b710(ang) * D_06074858 >> 4;
    } else if (!(D_06061be0[D_06061bf7] & pad)) {
        acc.x += func_0604b75c(ang) * 60 >> 2;
        acc.z += func_0604b710(ang) * 60 >> 2;
    }
    /* turn: the stick, or the direction buttons */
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
            D_0605bc48 -= w;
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
            D_0605bc48 += w;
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
    /* the jump button swims forward, where the player looks */
    if (!(D_06061be0[D_06061bf1] & pad)) {
        a.x = -func_0604b710(D_06074c80[0]);
        a.y = 0;
        a.z = func_0604b75c(D_06074c80[0]);
        a.x = FIXED_MUL(a.x, func_0604b75c(D_06074c80[1]));
        a.z = FIXED_MUL(a.z, func_0604b75c(D_06074c80[1]));
        a.y = func_0604b710(D_06074c80[1]);
        acc.x = a.x << 4;
        acc.y = a.y << 4;
        acc.z = a.z << 4;
    }
    /* this nearly doubles the speed in every step (31 / 16). Walking has 15 / 16, so ">> 5" was
       probably meant */
    if (acc.x || acc.z || acc.y) {
        D_06074b74->vel.x = (D_06074b74->vel.x * 31 + acc.x) >> 4;
        D_06074b74->vel.y = (D_06074b74->vel.y * 31 + acc.y) >> 4;
        D_06074b74->vel.z = (D_06074b74->vel.z * 31 + acc.z) >> 4;
    }
    /* the view goes slowly up and down */
    D_06065760 += 3;
    if (D_06065760 > 360)
        D_06065760 = 0;
    D_0605bebc += func_0604b710((D_06065760 - 180) << 16) >> 2;
}
