#include "ENT.H"
#include "SPAWN.H"
#include "MKENT.H"
extern area_t *D_060745b4;
extern info_t *D_0607e120[];
extern ent_t *D_06074a2c;
extern int D_0606494c, D_06064c5c, D_0605bf0c, D_060b1260;
extern char *D_06064c60[], *D_06064c6c[];
extern short D_060b0a46;
extern void func_0602a7c4(), func_060091c0(), func_0601df28(), func_060375b0(), func_0602bc94(), func_0602bcfc(), func_0601d704(), func_0603773c(), func_060376ec(), func_06037694();

/* tell the others which way it has started to move (without hearing its own signal) */
static __inline__ void pass(ent_t *e)
{
    if (S16(e, 18) == 1 && S16(e, 46)) {
        int k = S16(e, 48);

        S16(e, 48) = 0;
        func_060375b0(12, S16(e, 46), 0);
        S16(e, 48) = k;
    }
    if (S16(e, 18) == 3 && S16(e, 48)) {
        int k = S16(e, 46);

        S16(e, 46) = 0;
        func_060375b0(12, S16(e, 48), 0);
        S16(e, 46) = k;
    }
}

/* the "locked" sound, but not over and over */
static __inline__ void grumble(int n)
{
    if (D_0606494c - D_06064c5c > n)
        func_0601df28(0, D_060b0a46);
    D_06064c5c = D_0606494c;
}

/* Platform, lift or door that moves along one axis between two stops.
   What the bytes of e hold:
     16 part of the level that moves     18 stage: 0 at the start, 1 going, 2 at the end, 3 coming back
     20 how long it has waited           28 where it is now      32 how far it goes
     34 direction, 1 or -1               36 axis: 0 and 2 z, 1 and 3 x, 4 and 5 up and down
     38 speed                            40, 42 how long to wait at the end and at the start; 0 = stay
     44 signal that unlocks it           46, 48 signals that make it go and come back
     50, 52 signals it sends on arrival  54 resting: gets no time steps
     56 steps since the player last stood on it               84 locked
     64 to 74 sounds for the stages      76 the stage in the last step
     60 what makes it move, 4 bits (one for each stage) for each: walking against it, a signal,
        being in its way, standing on it, shooting it. The top bit: it hurts whoever is in its way */
void func_0603ac94(ent_t *me, int msg, int a)
{
    ent_t *e = me;
    int locked = S8(e, 84), bit, s, k, stop, idle, d;
    info_t *i;
    char *text;

    switch (msg) {
    /* stood on: only counts when the player was off it for a while, so it does not start again and again */
    case 4:
        if (S8(e, 84))
            break;
        if (!(S32(e, 60) & 0xf000))
            break;
        S32(e, 20) = 0;
        if (S16(e, 56) <= 0) {
            S16(e, 56) = -10;
            break;
        }
        if (!((S32(e, 60) >> (S16(e, 18) + 12)) & 1))
            break;
        if (S16(e, 54)) {
            func_0602a664(e, D_060b1540);
            S16(e, 54) = 0;
        }
        S16(e, 56) = -10;
        /* at a stop: start; on the way: turn round */
        switch (S16(e, 18)) {
        case 0:
        case 2:
            S16(e, 18) = (S16(e, 18) + 1) & 3;
            break;
        case 1:
        case 3:
            S16(e, 34) = -S16(e, 34);
            S16(e, 18) = (S16(e, 18) + 2) & 3;
            break;
        }
        pass(e);
        break;
    /* a signal: unlock, or move if it is the right one for this stage. Goes on into the next cases */
    case 12:
        if (S16(e, 44) && S16(e, 44) == a) {
            S8(e, 84) = 0;
            if (S16(e, 54)) {
                func_0602a664(me, D_060b1540);
                S16(e, 54) = 0;
            }
        }
        if (S16(e, 18) == 1 || S16(e, 18) == 2) {
            if (!S16(e, 48) || S16(e, 48) != a)
                break;
        } else {
            if (!S16(e, 46) || S16(e, 46) != a)
                break;
        }
    /* shot, in the way, walked against */
    case 2:
    case 3:
    case 22:
        /* coming back with the player in between: hurt */
        if ((S32(e, 60) & 0x80000000) && (msg == 3 || msg == 22) && S16(e, 34) == -1 && (S16(e, 18) & 1))
            func_0602a7c4(D_06074a2c, 10, 4, e);
        bit = 0;
        /* locked: say which key it needs, or that it is opened elsewhere */
        if (locked && S8(e, 84)) {
            if (msg != 22)
                break;
            switch (S16(e, 44)) {
            case 6000:
                text = D_06064c60[D_0605bf0c];
                break;
            case 6001:
                text = D_06064c6c[D_0605bf0c];
                break;
            default:
                text = "This is opened elsewhere.";
                break;
            }
            func_060091c0(text);
            if (D_0606494c - D_06064c5c > 10)
                func_0601df28(0, D_060b0a46);
            D_06064c5c = D_0606494c;
            break;
        }
        /* which group of 4 bits to look at */
        switch (msg) {
        case 22:
            bit = 0;
            break;
        case 3:
            bit = 8;
            break;
        case 12:
            bit = 4;
            break;
        case 2:
            bit = 16;
            break;
        }
        s = S16(e, 18);
        if (!((S32(e, 60) >> (bit + s)) & 1))
            break;
        if (msg == 3 && S16(e, 34) == -1 && (s & 1))
            func_0602a7c4(D_06074a2c, 10, 1, e);
        if (S16(e, 54)) {
            func_0602a664(me, D_060b1540);
            S16(e, 54) = 0;
        }
        /* the same as above: start, or turn round */
        switch (S16(e, 18)) {
        case 0:
        case 2:
            S16(e, 18) = (S16(e, 18) + 1) & 3;
            break;
        case 1:
        case 3:
            S16(e, 34) = -S16(e, 34);
            S16(e, 18) = (S16(e, 18) + 2) & 3;
            break;
        }
        if (msg == 12)
            break;
        pass(e);
        break;
    /* one step of time */
    case 0:
        if ((S32(e, 60) >> (S16(e, 18) + 12)) & 1)
            S16(e, 56)++;
        /* a new stage: its sounds */
        if (S16(e, 18) != S16(e, 76)) {
            if (S16(e, 18) == 1) {
                if (S16(e, 64) >= 0)
                    func_0602bc94(e, S16(e, 64) + D_060b1260);
                if (S16(e, 66) >= 0)
                    func_0602bc94(e, S16(e, 66) + D_060b1260);
            }
            if (S16(e, 18) == 3) {
                if (S16(e, 70) >= 0)
                    func_0602bc94(e, S16(e, 70) + D_060b1260);
                if (S16(e, 72) >= 0)
                    func_0602bc94(e, S16(e, 72) + D_060b1260);
            }
            if (S16(e, 18) == 2) {
                func_0601d704(e);
                if (S16(e, 74) >= 0)
                    func_0602bc94(e, S16(e, 74) + D_060b1260);
            }
            if (S16(e, 18) == 0) {
                func_0601d704(e);
                if (S16(e, 68) >= 0)
                    func_0602bc94(e, S16(e, 68) + D_060b1260);
            }
            S16(e, 76) = S16(e, 18);
        }
        /* at a stop: wait, then move on. Rest if there is nothing to wait for */
        switch (S16(e, 18)) {
        case 0:
        case 2:
            stop = 0;
            idle = 0;
            S32(e, 20)++;
            if (S8(e, 84))
                idle = 1;
            if (S16(e, 18) == 2) {
                if (S16(e, 40)) {
                    if (S32(e, 20) >= S16(e, 40))
                        stop = 1;
                } else if (S16(e, 56) > 0)
                    idle = 1;
            } else {
                if (S16(e, 42)) {
                    if (S32(e, 20) >= S16(e, 42))
                        stop = 1;
                } else if (S16(e, 56) > 0)
                    idle = 1;
            }
            if (idle) {
                S16(e, 54) = 1;
                func_0602a664(e, D_060c2620);
                break;
            }
            if (stop)
                S16(e, 18) = (S16(e, 18) + 1) & 3;
            break;
        /* on the way: one step further, but not past the stop */
        case 1:
        case 3:
            func_0602bcfc(e);
            d = S32(e, 28) + S16(e, 34) * (S16(e, 38) << 16);
            if (d < 0)
                d = 0;
            if (d > S16(e, 32) << 16)
                d = S16(e, 32) << 16;
            switch (S16(e, 36)) {
            case 0:
            case 2:
                func_0603773c(e, d - S32(e, 28));
                break;
            case 1:
            case 3:
                func_060376ec(e, d - S32(e, 28));
                break;
            case 4:
            case 5:
                func_06037694(e, d - S32(e, 28));
                break;
            }
            /* arrived */
            if ((S16(e, 34) == 1 && S32(e, 28) >= S16(e, 32) << 16) || (S16(e, 34) == -1 && S32(e, 28) <= 0)) {
                /* shut again: clear away one dead monster, and send the signal */
                if (S16(e, 18) == 3 && S16(e, 52)) {
                    for (i = D_0607e120[D_060745b4[S16(e, 16)].obj]; i; i = i->next) {
                        ent_t *o = (ent_t *)i->f56;

                        if (o && o->type == 5 && S16(o, 28) <= 0) {
                            func_0602a810(o);
                            break;
                        }
                    }
                    func_060375b0(12, S16(e, 52), 0);
                }
                if (S16(e, 18) == 1 && S16(e, 50))
                    func_060375b0(12, S16(e, 50), 0);
                S16(e, 18) = (S16(e, 18) + 1) & 3;
                S32(e, 20) = 0;
                S16(e, 34) = -S16(e, 34);
                S32(e, 80) = 0;
            }
            break;
        }
        break;
    }
}
