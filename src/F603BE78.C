#include "ENT.H"
#include "SPAWN.H"
#include "MKENT.H"
#define S32E(e, o) (*(ent_t **)((char *)(e) + (o)))
#define S32I(e, o) (*(info_t **)((char *)(e) + (o)))
typedef struct { short kind, type; struct ent *next, *prev; void (*think)(); info_t *info; int f20; short s24; unsigned char b26, b27; int f28; int pad[28]; } slot_t;       /* 144 bytes */
extern slot_t D_060b1550[];
extern ent_t *func_060261f8(), *func_06022f38(), *func_06024cc0(), *func_06025adc(), *func_06027060(), *func_0602214c();
extern void func_0601358c(), func_06036c94(), func_060091c0(), func_060375b0(), func_0601e2a0();

/* fill in the parameters for a monster that appears at o */
static __inline__ void place(parm_t *p, info_t **o)
{
    p->pos.x = (*o)->pos.x;
    p->pos.y = (*o)->pos.y;
    p->pos.z = (*o)->pos.z;
    p->sect = (*o)->sect;
    p->ang = 0;
    p->flags = 0;
    p->link = 0;
}

/* Master of the arena: the player picks a monster to fight the computer's; three wins open
   the way out. A lost fight takes one win away.
   msg says what happened: 0 = one step of time, 11 = something is removed, 12 = a switch or
   door sent number a, 25 = monster a was killed.
   What the bytes of e hold:
     24 stage          28 player's fighter    32 computer's fighter
     36, 40 where the two fighters appear     44 wait before the next stage
     48 wait before the next sound            52, 56 which kind each fighter is
     60, 64 a sound that repeats              68, 72 last health of the fighters
     76 not set up yet                        77 wins */
void func_0603c110(ent_t *me, int msg, int a)
{
    ent_t *e = me;
    parm_t p;
    int i, n;

    switch (msg) {
    /* the arena itself goes: free its place in the world */
    case 11:
        if (a == (int)me)
            func_0601358c(e->info);
        break;
    /* one of the fighters was killed: a sound for the other side */
    case 25:
        if (a == S32(e, 32))
            func_06036c94(e, 1);
        else if (a == S32(e, 28))
            func_06036c94(e, 2);
        break;
    case 12:
        /* the player walks in: begin */
        if (a == 5000) {
            if (!S16(e, 24)) {
                func_060091c0("Choose your competitor wisely\nto escape!\n");
                S16(e, 24) = 1;
                S32(e, 44) = 120;
                S32(e, 60) = 2;
                S32(e, 64) = 3;
                break;
            }
        }
        /* switches 5001 to 5006 choose a fighter; not the one the computer has */
        if (S16(e, 24) != 3)
            break;
        place(&p, &S32I(e, 36));
        switch (a) {
        case 5001:
            if (S32E(e, 32)->kind != 245) {
                S32E(e, 28) = func_060261f8(&p);
                S32(e, 52) = 1;
                func_060091c0("Summoning an Enforcer...");
            }
            break;
        case 5002:
            if (S32E(e, 32)->kind != 253) {
                S32E(e, 28) = func_06022f38(&p);
                S32(e, 52) = 2;
                func_060091c0("Summoning a Fiend...");
            }
            break;
        case 5003:
            if (S32E(e, 32)->kind != 248) {
                S32E(e, 28) = func_06024cc0(&p);
                S32(e, 52) = 3;
                func_060091c0("Summoning a Death Knight...");
            }
            break;
        case 5004:
            if (S32E(e, 32)->kind != 246) {
                S32E(e, 28) = func_06025adc(&p);
                S32(e, 52) = 4;
                func_060091c0("Summoning an Ogre...");
            }
            break;
        case 5005:
            if (S32E(e, 32)->kind != 242) {
                S32E(e, 28) = func_06027060(&p);
                S32(e, 52) = 5;
                func_060091c0("Summoning a Shambler...");
            }
            break;
        case 5006:
            if (S32E(e, 32)->kind != 16) {
                S32E(e, 28) = func_0602214c(&p);
                S32(e, 52) = 6;
                func_060091c0("Summoning a Vore...");
            }
            break;
        default:
            return;
        }
        /* it worked: tell the level who was chosen, and keep the monster still for now */
        if (S32E(e, 28)) {
            func_060375b0(12, 5201, 0);
            func_060375b0(12, S32(e, 52) + 5100, 0);
            func_0602a664(S32E(e, 28), D_060c2620);
            S32E(e, 28)->info->flags |= 128;
            S16(e, 24) = 4;
            S32(e, 44) = 120;
        } else
            func_060091c0("The computer chose this one.\nPlease choose another.");
        break;
    /* one step of time */
    case 0:
        /* first time: look up the two places where fighters appear */
        if (S8(e, 76)) {
            for (i = 0; i < 485; i++) {
                if (D_060b1550[i].kind == 238) {
                    if (D_060b1550[i].b26 == 201)
                        S32I(e, 36) = D_060b1550[i].info;
                    else if (D_060b1550[i].b26 == 202)
                        S32I(e, 40) = D_060b1550[i].info;
                }
            }
            if (!S32(e, 36))
                S32I(e, 36) = e->info;
            if (!S32(e, 40))
                S32I(e, 40) = e->info;
            S8(e, 76) = 0;
        }
        /* repeat the sound a few times */
        if (S32(e, 60))
            S32(e, 60)--;
        if (S32(e, 60) == 1) {
            func_06036c94(e, 0);
            if (--S32(e, 64))
                S32(e, 60) = 12;
        }
        if (S32(e, 48))
            S32(e, 48)--;
        if (S32(e, 44)) {
            S32(e, 44)--;
            break;
        }
        /* the stages */
        switch (S16(e, 24)) {
        case 0:
            break;
        /* the computer chooses; enforcer, death knight and ogre are twice as likely */
        case 1:
            place(&p, &S32I(e, 40));
            switch (func_0601312c() & 7) {
            case 0:
            case 1:
                S32E(e, 32) = func_060261f8(&p);
                func_060091c0("The computer chooses the Enforcer!\n\nPlease choose your fighter.");
                S32(e, 56) = 1;
                break;
            case 2:
                S32E(e, 32) = func_06022f38(&p);
                func_060091c0("The computer chooses the Fiend!\n\nPlease choose your fighter.");
                S32(e, 56) = 2;
                break;
            case 3:
            case 4:
                S32E(e, 32) = func_06024cc0(&p);
                func_060091c0("The computer chooses the Death Knight!\n\nPlease choose your fighter.");
                S32(e, 56) = 3;
                break;
            case 5:
            case 6:
                S32E(e, 32) = func_06025adc(&p);
                func_060091c0("The computer chooses the Ogre!\n\nPlease choose your fighter.");
                S32(e, 56) = 4;
                break;
            case 7:
                S32E(e, 32) = func_0602214c(&p);
                func_060091c0("The computer chooses the Vore!\n\nPlease choose your fighter.");
                S32(e, 56) = 6;
                break;
            }
            func_060375b0(12, S32(e, 56) + 5100, 0);
            func_060375b0(12, 5202, 0);
            func_0602a664(S32E(e, 32), D_060c2620);
            S32E(e, 32)->info->flags |= 128;
            S16(e, 24) = 2;
            S32(e, 44) = 120;
            break;
        /* show its fighter, with a flash */
        case 2:
            func_0601e2a0(S32I(e, 40), S32I(e, 40)->sect);
            S32E(e, 32)->info->flags &= ~128;
            S16(e, 24) = 3;
            S32(e, 44) = 100;
            func_06036c94(e, 2);
            break;
        /* wait for the player to choose, with a reminder now and then */
        case 3:
            if (S32(e, 48))
                break;
            func_060091c0("Please choose your fighter.");
            S32(e, 48) = 120;
            break;
        /* show the player's fighter */
        case 4:
            func_0601e2a0(S32I(e, 36), S32I(e, 36)->sect);
            S32E(e, 28)->info->flags &= ~128;
            S16(e, 24) = 5;
            S32(e, 44) = 100;
            S32(e, 60) = 80;
            S32(e, 64) = 2;
            func_06036c94(e, 1);
            break;
        /* tell the level to start (5200) and make the two fight each other */
        case 5:
            func_060375b0(12, 5200, 0);
            S32E(e, 32)->f32 = S32E(e, 28);
            S32E(e, 28)->f32 = S32E(e, 32);
            func_0602a664(S32E(e, 32), D_060b1540);
            func_0602a664(S32E(e, 28), D_060b1540);
            S32(e, 72) = S16(S32E(e, 32), 28);
            S32(e, 68) = S16(S32E(e, 28), 28);
            S16(e, 24) = 6;
            break;
        /* the fight: a kind of 0x2004 means that one is dead */
        case 6:
            if (S32E(e, 32)->kind == 0x2004) {
                S32(e, 32) = 0;
                S32(e, 48) = 0;
                S16(e, 24) = 7;
            } else if (S32E(e, 28)->kind == 0x2004) {
                S32(e, 28) = 0;
                S32(e, 48) = 0;
                S16(e, 24) = 8;
            }
            /* a sound when a fighter has lost health. One may be gone (0) by now; the original looks anyway */
            if (!S32(e, 48)) {
                if (S16(S32E(e, 28), 28) < S32(e, 68)) {
                    func_06036c94(e, 2);
                    S32(e, 48) = (func_0601312c() & 47) + 30;
                } else if (S16(S32E(e, 32), 28) < S32(e, 72)) {
                    func_06036c94(e, 1);
                    S32(e, 48) = (func_0601312c() & 47) + 30;
                }
            }
            S32(e, 72) = S16(S32E(e, 32), 28);
            S32(e, 68) = S16(S32E(e, 28), 28);
            break;
        /* won: tell the level (5007 to 5009), and the winner disappears */
        case 7:
            S8(e, 77)++;
            switch (S8(e, 77)) {
            case 1:
                func_060375b0(12, 5007, 0);
                break;
            case 2:
                func_060375b0(12, 5008, 0);
                break;
            case 3:
                func_060375b0(12, 5009, 0);
                break;
            }
            func_0601e2a0(S32E(e, 28)->info, S32E(e, 28)->info->sect);
            func_0602a810(S32E(e, 28));
            S32(e, 28) = 0;
            S16(e, 24) = 10;
            break;
        /* lost: one win is taken back, and the winner disappears */
        case 8:
            if (S8(e, 77)) {
                S8(e, 77)--;
                switch (S8(e, 77)) {
                case 0:
                    func_060375b0(12, 7010, 0);
                    break;
                case 1:
                    func_060375b0(12, 7011, 0);
                    break;
                case 2:
                    func_060375b0(12, 5009, 0);
                    break;
                }
            }
            func_0601e2a0(S32E(e, 32)->info, S32E(e, 32)->info->sect);
            func_0602a810(S32E(e, 32));
            S32(e, 32) = 0;
            S16(e, 24) = 10;
            break;
        case 9:
            break;
        /* clear up, then go again or let the player out */
        case 10:
            func_060375b0(12, 5200, 0);
            func_060375b0(12, S32(e, 52) + 5100, 0);
            func_060375b0(12, S32(e, 56) + 5100, 0);
            func_060375b0(12, 5201, 0);
            func_060375b0(12, 5202, 0);
            n = S8(e, 77);
            if (n <= 2) {
                if (n == 0)
                    func_060091c0("You need 3 wins...");
                else if (n == 1)
                    func_060091c0("2 more wins...");
                else if (n == 2)
                    func_060091c0("Only 1 win left!");
                S16(e, 24) = 1;
                S32(e, 44) = 120;
            } else {
                func_060091c0("You are free to go.");
                S32(e, 48) = 120;
                S16(e, 24) = 11;
            }
            break;
        case 11:
            break;
        }
        break;
    }
}
