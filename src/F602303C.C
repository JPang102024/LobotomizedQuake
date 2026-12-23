#include "ENT.H"
#include "SPAWN.H"
typedef struct { short kind; char pad[38]; int f40, f44; char pad2[96]; } mon_t;     /* 144 bytes */
typedef struct { char pad[12]; short s12, s14; char pad2[59]; char found[35]; char level; } game_t;
extern mon_t D_060b1550[];
extern game_t D_06074a40;
extern int D_060b14f0[], D_0605bc30;
extern short D_060b1270[], *D_060b0a20;
extern void func_06036b00(), func_06036d28(), func_0600d0e0(), func_0602a7c4(), func_0603695c(), func_0602a810(), func_0601e044(), func_0601f00c();

/* Shub-Niggurath, the last monster. It cannot be shot: the player must step into the teleporter while
   the spiked ball that flies around (kind 255) is inside it. So it takes the place of the other end of that
   teleporter (number 7), and answers when someone wants to use it. */
void func_0602303c(ent_t *me, int msg, int a, ent_t *by)
{
    ent_t *e = me;
    vec_t v;
    int i, r, n, k, m;
    char *o;

    switch (msg) {
    case 11:
        func_06036b00(e, a);
        break;
    /* someone uses teleporter 7: they come out where the ball is now */
    case 23:
        if (a != 7)
            break;
        if (e == by)
            break;
        o = (char *)D_060b14f0;
        S16(o, 16) = ((ent_t *)e->f60)->info->sect;
        S32(o, 32) = 0;
        /* the ball is inside it: it dies, and the player is sent somewhere else (sector 479) */
        if (S16(o, 16) == e->info->sect) {
            func_06036d28(e, 1);
            e->f64 = 2;
            S16(o, 16) = 479;
            S32(o, 32) = 0xb40000;
            /* was every secret of every level found? That decides which level is behind the credits */
            for (n = 2; n < 32; n++)
                if (((D_06074a40.found[n] >> 4) & 15) != (D_06074a40.found[n] & 15))
                    break;
            if (n == 32)
                func_0600d0e0(33);
            else if (D_06074a40.s12 == D_06074a40.s14)
                func_0600d0e0(33);
            else
                func_0600d0e0(3);
            /* the credits come next */
            D_0605bc30 = 1;
        }
        func_0602a7c4(by, 24, 7, D_060b14f0);
        break;
    case 5:
        func_0603695c(e);
        break;
    case 0:
        /* the first time: remove the real other end of the teleporter, and find the ball */
        if (!e->f56) {
            for (i = 0; i <= 484; i++) {
                if (D_060b1550[i].kind == 164) {
                    if (D_060b1550[i].f44 == 7 && !D_060b1550[i].f40)
                        func_0602a810(&D_060b1550[i]);
                } else if (D_060b1550[i].kind == 255)
                    e->f60 = (int)&D_060b1550[i];
            }
            e->f56 = 1;
        }
        func_06015310(e->info);
        r = func_06014e10(e->info);
        switch (S16(e, 24)) {
        case 0:
            break;
        /* dying */
        case 1:
            if (r & 0x4000) {
                if (e->f64)
                    e->f64--;
                else {
                    e->info->flags |= 7;
                    func_06036d28(e, 2);
                    e->f64 = 1;
                    e->f68 = 0;
                }
            }
            break;
        /* burst: ten times three pieces, then once more after a while */
        case 2:
            if (e->f68) {
                e->f68--;
                break;
            }
            if (e->f64) {
                v = e->info->pos;
                v.y += 0xc80000;
                func_0601e044(e, e->info, D_060b1270[266]);
                k = D_060b0a20[266];
                for (m = 0; m < 10; m++) {
                    func_0601f00c(e->info->sect, &v, k, e->info->s72 != -1, 0);
                    func_0601f00c(e->info->sect, &v, k + 1, e->info->s72 != -1, 0);
                    func_0601f00c(e->info->sect, &v, k + 2, e->info->s72 != -1, 1);
                }
                e->f64--;
                e->f68 = 70;
            }
            break;
        }
        break;
    }
}
