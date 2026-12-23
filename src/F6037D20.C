#include "ENT.H"
#include "SPAWN.H"
#include "MKENT.H"
typedef struct { short r[12]; int snd; } regs_t;       /* one voice of the sound chip */
#define I32(e) (*(info_t **)((char *)(e) + 32))
extern sector_t *D_060745b8;
extern info_t *D_06074b74, *func_060134a4();
extern struct { int flags; short s4, s6, s8, s10, s12, s14; int hp, f20, f24, items; char pad[78]; char level; } D_06074a40;
extern char D_06074aae, D_06064b68;
extern short D_06074856, *D_060b0a20, D_06064954[], D_060b0a46, D_060b1270[];
extern int D_06074c80[3];
extern int func_06013018(), func_06015f54(), func_0601d5ac(), func_06012f6c(), func_06014e10(), func_06012d68();
extern char *func_0601dce8();
extern void func_06032624(), func_060375b0(), func_06037c68(), func_0600acf8(), func_0601d704(), func_06012f80(), func_06015fc0(), func_060162ac(), func_06018288(), func_0601601c(), func_0601dbd8(), func_0601358c(), func_0601833c(), func_060182ec(), func_0600d294(), func_0601df3c(), func_0600e3d8(), func_0601df28();

/* where in sound memory (less the ring's own place) the next sample goes */
static __inline__ int spot(ent_t *e)
{
    return S32(e, 52) * 2 + 0x05a00000;
}

/* read one screen refresh worth of sound (735 samples) into the ring that the sound chip plays;
   the ring holds 32 of those and starts again at the beginning when it is full */
static __inline__ void feed(ent_t *e)
{
    int n = 735, k;

    do {
        k = 23520 - S32(e, 52);
        if (k > n) {
            func_0601601c(S32(e, 44), S32(e, 48) + spot(e), n * 2);
            S32(e, 52) += n;
            break;
        }
        func_0601601c(S32(e, 44), S32(e, 48) + spot(e), k * 2);
        S32(e, 52) = 0;
        n -= k;
    } while (n);
}

/* start a voice that plays the ring over and over */
static __inline__ void start(ent_t *e)
{
    regs_t regs;

    func_0601dbd8(0, 0, 0, &regs);
    regs.r[0] = ((S32(e, 48) >> 16) & 15) | 0x1820;
    regs.r[1] = S32(e, 48);
    regs.r[0] |= 32;
    regs.r[2] = 0;
    regs.r[3] = 23519;
    regs.r[8] = 0x7800;
    regs.snd = D_060b0a46;
    S8(e, 68) = (func_0601dce8(e, &regs) - (char *)0x05b00000) >> 5;
    *(short *)0x05b00408 = S8(e, 68) << 11;
}

/* A talking head that floats down, says something, and rises again. Its voice comes straight from
   the disc, and the ".LIP" file holds a mouth picture for each moment of it.
   Probably left over from Lobotomy's earlier game PowerSlave; it is not known to appear in Quake.
   Stages (e + 18): 1 pull the player to the right place, 5 something else flies past first,
   2 appear and come down, 3 talk, 4 go away, 7 and 6 what happens after that. */
void func_06037d20(ent_t *e, int msg)
{
    char name[80];
    int i, r, k;

    switch (msg) {
    /* the player stands on its spot: open the sound file and take control away from the player */
    case 4:
        if (S32(e, 28)) {
            S32(e, 28) = 5;
            break;
        }
        func_0602a664(e, D_060b1540);
        func_06032624(0);
        S16(e, 18) = 1;
        if (D_06074a40.items & 0x800)
            func_060375b0(12, 0x32084561, 0);
        func_06037c68(name);
        S32(e, 44) = func_06015f54(name);
        func_0600acf8(0);
        S32(e, 24) = 0;
        S32(e, 28) = 5;
        /* the colours of the head */
        {
            short *a = (short *)0x25f00000;

            for (i = 0; i < 256; i++)
                a[i + 0x500] = D_06064954[i];
        }
        break;
    /* it can be seen */
    case 5:
        if (S16(e, 18) == 5)
            break;
        I32(e)->flags |= 8;
        break;
    case 0:
        /* A: skip the talking (only in level 3) */
        if (D_06074aae == 3 && S16(e, 18) == 3 && !(D_06074856 & 0x400)) {
            S16(e, 18) = 4;
            I32(e)->s70 = D_060b0a20[67] + 2;
            func_0601d704(e);
            func_06012f80(S32(e, 64));
            func_06015fc0(S32(e, 44));
        }
        switch (S16(e, 18)) {
        /* slow the player to a stop over the spot, and turn the view straight ahead */
        case 1:
            func_060162ac();
            D_06074b74->vel.x += ((D_060745b8[S16(e, 16)].x << 16) - D_06074b74->pos.x) >> 5;
            D_06074b74->vel.z += ((D_060745b8[S16(e, 16)].z << 16) - D_06074b74->pos.z) >> 5;
            D_06074b74->vel.x -= D_06074b74->vel.x >> 3;
            D_06074b74->vel.z -= D_06074b74->vel.z >> 3;
            D_06074c80[0] = func_06013018(D_06074c80[0] - (D_06074c80[0] >> 3));
            D_06074c80[1] = func_06013018(D_06074c80[1] - (D_06074c80[1] >> 3));
            D_06074c80[2] = 0;
            if (S32(e, 24)++ <= 30)
                break;
            if (D_06074aae != 3 && !D_06064b68) {
                S32(e, 24) = 0;
                S16(e, 18) = 5;
                I32(e) = func_060134a4(S32(e, 40), 0x100000, 0x10000, 0, D_060b0a20[100], 39, e);
                I32(e)->pos.x = (D_060745b8[S32(e, 40)].x << 16) + 0x190000;
                I32(e)->pos.y = (D_060745b8[S32(e, 40)].y << 16) + 0x800000;
                I32(e)->pos.z = D_060745b8[S32(e, 40)].z << 16;
                I32(e)->f36 = 0x9470;
            /* make the head, read the mouth pictures, fill the ring and start the voice */
            } else {
                short n;

                S16(e, 18) = 2;
                I32(e) = func_060134a4(S32(e, 40), 0x100000, 0x10000, 0, D_060b0a20[67], 0x80a7, e);
                I32(e)->pos.x = (D_060745b8[S32(e, 40)].x << 16) + 0x190000;
                I32(e)->pos.y = (D_060745b8[S32(e, 40)].y << 16) + (-32 << 16);
                I32(e)->pos.z = D_060745b8[S32(e, 40)].z << 16;
                I32(e)->f36 = 0x13e80;
                func_06018288(I32(e), 0, 0, 0);
                S32(e, 24) = 0;
                S32(e, 48) = (func_0601d5ac() + 3) & -4;
                S32(e, 52) = 0;
                func_0601601c(S32(e, 44), &n, 2);
                S32(e, 56) = n;
                S32(e, 64) = func_06012f6c(0, S32(e, 56));
                S32(e, 60) = 0;
                func_0601601c(S32(e, 44), S32(e, 64), S32(e, 56));
                for (i = 0; i < 16; i++)
                    feed(e);
                start(e);
                S8(e, 69) = 0;
            }
            break;
        /* something falls past for 6 seconds, then back to stage 1 */
        case 5:
            if (S32(e, 24)++ > 179) {
                func_0601358c(I32(e));
                S16(e, 18) = 1;
                D_06064b68 = 1;
                break;
            }
            I32(e)->pos.y += -1 << 16;
            break;
        /* come down slowly while the light on it grows */
        case 2:
            feed(e);
            S32(e, 60)++;
            if (S32(e, 24) > 20) {
                I32(e)->pos.y += 0x10000;
                D_06074c80[1] += 0x8000;
                I32(e)->flags &= ~128;
                r = func_06014e10(I32(e));
                if (r & 0x4000) {
                    S16(e, 18) = 3;
                    I32(e)->s70 = D_060b0a20[67] + 3;
                    func_0601833c(I32(e));
                    S32(e, 36) = I32(e)->pos.y;
                    S32(e, 24) = 0;
                    break;
                }
            }
            if (S32(e, 24) <= 63) {
                k = func_06012d68((S32(e, 24) << 16) >> 6, 0, 0x190000, 0, 0) >> 16;
                func_060182ec(I32(e), k, k, k);
            }
            S32(e, 24)++;
            break;
        /* talk: stay just ahead of the sound chip, and show the mouth that goes with the sound */
        case 3:
            if (S32(e, 60) + 2 < S32(e, 56)) {
                feed(e);
                if ((S32(e, 60) & 31) != 31)
                    S32(e, 60)++;
                /* where the chip is now; if it has started the ring again, catch up */
                r = (*(unsigned short *)0x05b00408 >> 7) & 15;
                if (r < S8(e, 69))
                    S32(e, 60) = (S32(e, 60) + 32) & -32;
                S8(e, 69) = r;
                if (S32(e, 60) + 2 < S32(e, 56))
                    I32(e)->f40 = ((char *)S32(e, 64))[S32(e, 60) + 2];
            /* the end of the speech */
            } else {
                I32(e)->f40 = 0;
                func_0601d704(e);
                func_06015fc0(S32(e, 44));
                S16(e, 18) = 4;
                I32(e)->s70 = D_060b0a20[67] + 2;
                func_06012f80(S32(e, 64));
            }
            break;
        /* go away, and let the player look down again */
        case 4:
            r = func_06014e10(I32(e));
            if (I32(e)->f40 > 8) {
                D_06074c80[1] -= D_06074c80[1] >> 2;
                if (abs(D_06074c80[1]) <= 0xffff)
                    D_06074c80[1] = 0;
            }
            /* gone: give control back, and tell the level (1020) */
            if (r & 0x4000) {
                func_0601358c(I32(e));
                S32(e, 28) = 5;
                S16(e, 18) = 7;
                func_0600acf8(1);
                func_06032624(1);
                func_060375b0(12, 1020, 0);
                if (D_06074a40.level == 30) {
                    if ((D_06074a40.flags & 0xff0000) == 0xff0000)
                        func_060375b0(12, 0x115560d5, 0);
                    else {
                        func_0600d294();
                        break;
                    }
                }
                func_0601df3c(D_06074aae);
            }
            break;
        /* wait a moment, then rest until next time */
        case 7:
            if (--S32(e, 28) > 0)
                break;
            if (D_06074aae == 30) {
                S16(e, 18) = 6;
                S32(e, 28) = 1;
                S32(e, 24) = 0;
            } else {
                S32(e, 28) = 0;
                func_0602a664(e, D_060c2620);
            }
            break;
        /* level 30: the ground shakes now and then */
        case 6:
            if (S32(e, 24)-- <= 0) {
                func_0600e3d8(25);
                func_0601df28(e, D_060b1270[67]);
                S32(e, 24) = func_0601312c() & 127;
            }
            break;
        }
        break;
    }
}
