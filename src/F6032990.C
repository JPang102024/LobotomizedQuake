#include "ENT.H"
typedef struct { char pad[24]; int radius; char pad2[28]; ent_t *ent; char pad3[24]; } hit_t;   /* 84 bytes */
typedef struct { short a[18]; ent_t *obj; } wall_t;   /* 40 bytes */
extern int D_060648b8, D_060648bc, D_06074c80[], D_06074c50, D_06074a30, D_06074b4c, D_0606b790;
extern int D_06074a40[];
extern info_t *D_06074b74;
extern ent_t *D_06074a2c;
extern hit_t D_06074cc0[];
extern wall_t *D_0607459c;
extern short *D_060b0a20, D_060b1270[], D_060b0a40[];
extern const int D_06032454[];
extern const struct { short a, b; } D_06032478[];
extern volatile unsigned short D_06074856;
extern unsigned short D_06061be0[];
extern char D_06061bf0[], D_0606b7a8;
extern int D_060648e0[], D_06064910[];
extern unsigned short func_0601312c();
extern int func_06013018(), func_060154cc(), func_0602c500(), func_0603a714(), func_0601e41c(), func_0602c7d8(), func_0602b7c8();
extern int func_0602b5c8(), func_0602b6cc(), func_0602b68c(), func_0601e784(), func_060128ac(), func_0601d164(), func_06039520();
extern int func_060201fc(), func_06039b40();
extern ent_t *func_0601ecf8(int, vec_t *, vec_t *, ent_t *, int, int, int, int, int, char, char, char);
extern void func_06013054(), func_06032820(), func_0602b738(), func_0603ea50(), func_0603e98c(), func_0602a7c4(), func_0602b9f4();
extern void func_0601df28(), func_0601d11c(), func_0601d4fc();

/* where the player looks, and the ammo. Each kind is counted twice, once for each of the
   two weapons that use it */
#define YAW D_06074c80[0]
#define PITCH D_06074c80[1]
#define SHELLS D_06074a40[9]
#define SHELLS2 D_06074a40[10]
#define NAILS D_06074a40[11]
#define NAILS2 D_06074a40[12]
#define ROCKETS D_06074a40[13]
#define ROCKETS2 D_06074a40[14]
#define CELLS D_06074a40[15]
#define ITEMS D_06074a40[7]
/* random spread in whole degrees: -1 to 2, or -4 to 3 */
#define RND4 (0x20000 - ((func_0601312c() & 3) << 16))
#define RND8 (0x30000 - ((func_0601312c() & 7) << 16))
/* NOT zero while the fire button is up (buttons read 0 while down) */
#define PRESSED (D_06074856 & D_06061be0[D_06061bf0[0]])

/* Quad Damage: four times the harm */
static __inline__ int quad(int d)
{
    if (D_06074c50)
        return d << 2;
    return d;
}

static __inline__ int quad2(int d)
{
    if (D_06074c50)
        d <<= 2;
    return d;
}

/* "Nail Tracers" cheat: two nails out of five leave a trail */
static __inline__ int tracer(void)
{
    if (ITEMS & 32) {
        if (D_0606b790 > 0)
            D_0606b790--;
        else
            D_0606b790 = 4;
        if (D_0606b790 == 3 || D_0606b790 == 4)
            return 32;
    }
    return 0;
}

static __inline__ int quad4(int d)
{
    return d << 2;
}

static __inline__ int quad4(int d)
{
    return d << 2;
}

/* Fire the player's weapon, D_060648b8: 0 axe, 1 shotgun, 2 double-barrelled shotgun,
   3 nailgun, 4 super nailgun, 5 grenade launcher, 6 rocket launcher, 7 thunderbolt.
   With the "Monster attack mode" cheat (ITEMS & 2) most of them fire what monsters fire,
   as long as the level has that monster's pictures loaded.
   Angles are degrees * 65536: 0xa0000 is 10 degrees, 0x5a0000 is 90. */
void func_06032990(void)
{
    vec_t dir, vel, v, pos, hit;
    int list[14], cnt[14];
    ent_t *near[6];
    int hsect;
    int dmg, i, h, sect, d, fl, x, y, t;

    switch (D_060648b8) {
    /* grenade: starts in front of the player and is thrown a little upwards */
    case 5:
        ROCKETS--;
        ROCKETS2--;
        func_06013054(func_06013018(YAW), func_06013018(PITCH - 0xa0000), &dir);
        pos.x = D_06074b74->pos.x + (dir.x << 6);
        pos.y = D_06074b74->pos.y + (dir.y << 6);
        pos.z = D_06074b74->pos.z + (dir.z << 6);
        func_06013054(func_06013018(YAW), func_06013018(PITCH), &v);
        vel.x = v.x * 12;
        vel.y = v.y * 12;
        vel.z = v.z * 12;
        vel.y += 0x60000;
        func_06039b40(func_060154cc(&pos, D_06074b74->sect), &pos, &vel, -YAW, -PITCH, D_06074a2c, 43, 120);
        break;
    /* thunderbolt */
    case 7:
        /* cheat: the enforcer's shot instead */
        if ((ITEMS & 2) && D_060b0a20[77] > -1) {
            CELLS--;
            x = RND4;
            y = RND4;
            func_06032820(&v, x, y, 1);
            func_06013054(func_06013018(YAW), func_06013018(PITCH), &dir);
            vel.x = v.x << 5;
            vel.y = v.y << 5;
            vel.z = v.z << 5;
            pos.x = D_06074b74->pos.x + (dir.x << 5) + (dir.x << 4);
            pos.y = D_06074b74->pos.y + (dir.y << 5) + (dir.y << 4);
            pos.z = D_06074b74->pos.z + (dir.z << 5) + (dir.z << 4);
            func_0601df28(0, D_060b1270[77]);
            func_0601ecf8(func_060154cc(&pos, D_06074b74->sect), &pos, &vel, D_06074a2c, -YAW, func_06013018(PITCH + 0x3c0000), 77, 9, 0, 0, 0, 0);
        /* fired with the player deep in water: every cell goes off at once, 35 harm for each */
        } else if (D_06074a30 && D_06074b4c > 1) {
            dmg = CELLS * 35;
            CELLS = 0;
            if (D_06074c50)
                dmg = quad4(dmg);
            func_0602b9f4(D_06074a2c, D_06074a2c, D_06074a2c->info, D_06074a2c->info->sect, dmg, 0, D_06074c50);
            func_0601e784(D_06074a2c->info->sect, D_06074a2c->info->pos.x, D_06074a2c->info->pos.y, D_06074a2c->info->pos.z, D_060648e0, 0x3000);
        /* the bolt: find what it hits, then draw it from the gun to there */
        } else {
            info_t *me;

            CELLS--;
            dmg = quad(30);
            func_06013054(func_06013018(YAW), func_06013018(PITCH - 0x140000), &dir);
            pos.x = D_06074a2c->info->pos.x + (dir.x << 5);
            pos.y = D_06074a2c->info->pos.y + (dir.y << 5);
            pos.z = D_06074a2c->info->pos.z + (dir.z << 5);
            func_06013054(func_06013018(YAW), func_06013018(PITCH), &v);
            me = D_06074a2c->info;
            sect = func_060154cc(&pos, me->sect);
            h = func_0602c500(me, &v, &pos, sect, &hit, &hsect);
            if (h) {
                func_0603a714(sect, &pos, &hit);
                if (h & 0x80000) {
                    hit_t *e = &D_06074cc0[h & 0xffff];

                    /* a monster (kind 5 or one of two others): hurt it */
                    if (e->ent->type == 5 || e->ent->kind == 70 || e->ent->kind == 74) {
                        func_0602b5c8(&pos, &hit, &v);
                        func_0602b738(e, me->f56, dmg, &v);
                        func_0603ea50(&hit, hsect, 2, 8);
                        /* the bolt may jump on to others close by, each with one chance in four; they share the harm */
                        i = func_0602b7c8(hsect, &hit, (dmg * 9) << 16, near, 0, 6);
                        d = dmg / i;
                        for (i--; i != -1; i--) {
                            info_t *o;
                            vec_t p;

                            if (!(func_0601312c() & 3) && (o = near[i]->info) != (info_t *)e && o != me && func_0602c7d8(e, o)) {
                                p = o->pos;
                                p.y += ((func_0601312c() & 31) - 15) << 16;
                                func_0603a714(hsect, &hit, &p);
                                func_0602b5c8(&hit, &p, &v);
                                func_0602b738(o, me->f56, d, &v);
                                func_0603ea50(&hit, hsect, 2, 6);
                            } else if (i)
                                d += d / i;
                        }
                    }
                /* a wall: sparks, and set off the switch if it is one */
                } else if (h & 0x40000) {
                    if (!func_0601e41c(h)) {
                        func_0603ea50(&hit, hsect, 1, 6);
                        if (D_0607459c[h & 0xffff].obj)
                            func_0602a7c4(D_0607459c[h & 0xffff].obj, 2, &hit, 0);
                    }
                }
            }
        }
        break;
    default:
        switch (D_060648b8) {
        /* axe: hits only what is within 80 units */
        case 0: {
            int reach;

            func_06032820(&v, 0, 0, 0);
            h = func_0602c500(D_06074b74, &v, D_06074b74, D_06074b74->sect, &hit, &hsect);
            reach = 0x500000;
            dmg = quad(20);
            /* fire button let go: finish the swing */
            if (PRESSED && func_0601d164() <= 1)
                func_0601d11c(D_06032454[0], D_06032478[0].a, D_06032478[0].b);
            if (h & 0x80000)
                reach += D_06074cc0[h & 0xffff].radius;
            if (!h)
                return;
            if (func_060128ac(D_06074b74->pos.x - hit.x, D_06074b74->pos.y - hit.y, D_06074b74->pos.z - hit.z) > reach)
                return;
            if (h & 0x80000) {
                func_0602b738(&D_06074cc0[h & 0xffff], D_06074a2c, dmg, 0);
                func_0603ea50(&hit, hsect, 2, 5);
            }
            if (h & 0x40000) {
                if (!func_0601e41c(h)) {
                    func_0603ea50(&hit, hsect, 1, 3);
                    if (D_0607459c[h & 0xffff].obj)
                        func_0602a7c4(D_0607459c[h & 0xffff].obj, 2, &hit, 0);
                    func_0601df28(0, D_060b0a40[0] + 18);
                }
            }
            break;
        }
        /* shotgun: 6 pellets of 4; with the cheat, one shot of the scrag */
        case 1:
            if ((ITEMS & 2) && D_060b0a20[75] > -1) {
                SHELLS--;
                SHELLS2--;
                x = RND4;
                y = RND4;
                func_06032820(&v, x, y, 1);
                func_06013054(func_06013018(YAW), func_06013018(PITCH), &dir);
                vel.x = v.x << 4;
                vel.y = v.y << 4;
                vel.z = v.z << 4;
                pos.x = D_06074b74->pos.x + (dir.x << 5) + (dir.x << 4);
                pos.y = D_06074b74->pos.y + (dir.y << 5) + (dir.y << 4);
                pos.z = D_06074b74->pos.z + (dir.z << 5) + (dir.z << 4);
                func_0601ecf8(func_060154cc(&pos, D_06074b74->sect), &pos, &vel, D_06074a2c, -YAW, -PITCH, 75, 9, 0, 0, 0, 0);
            } else {
                SHELLS--;
                SHELLS2--;
                dmg = quad(4);
                /* add the harm up for each monster hit, so each is hurt once and not once a pellet */
                for (i = 0; i < 6; i++) {
                    list[i] = -1;
                    cnt[i] = 0;
                }
                for (i = 0; i < 6; i++) {
                    x = RND4;
                    y = RND4;
                    func_06032820(&v, x, y, 1);
                    h = func_0602c500(D_06074b74, &v, D_06074b74, D_06074b74->sect, &hit, &hsect);
                    if (h & 0x80000) {
                        func_0602b68c(h & 0xffff, dmg, list, cnt, 6);
                        func_0603e98c(&hit, hsect, 2);
                    } else if (h & 0x40000) {
                        if (!func_0601e41c(h)) {
                            func_0603e98c(&hit, hsect, 1);
                            if (D_0607459c[h & 0xffff].obj)
                                func_0602a7c4(D_0607459c[h & 0xffff].obj, 2, &hit, 0);
                        }
                    }
                }
                t = func_0602b5c8(D_06074b74, &hit, &v);
                func_0602b6cc(D_06074a2c, t ? &v : 0, list, cnt, 6);
            }
            break;
        /* double-barrelled shotgun: 14 pellets of 4, and more spread */
        case 2:
            /* cheat: the death knight's fire, three shots side by side, 10 degrees apart */
            if ((ITEMS & 2) && D_060b0a20[14] > -1) {
                SHELLS -= 2;
                SHELLS2 -= 2;
                x = RND4;
                y = RND4;
                func_06032820(&v, x, y, 1);
                func_06013054(func_06013018(YAW), func_06013018(PITCH), &dir);
                vel.x = v.x << 4;
                vel.y = v.y << 4;
                vel.z = v.z << 4;
                pos.x = D_06074b74->pos.x + (dir.x << 5) + (dir.x << 4);
                pos.y = D_06074b74->pos.y + (dir.y << 5) + (dir.y << 4);
                pos.z = D_06074b74->pos.z + (dir.z << 5) + (dir.z << 4);
                func_0601ecf8(func_060154cc(&pos, D_06074b74->sect), &pos, &vel, D_06074a2c, -YAW, func_06013018(-0x5a0000 - PITCH), 14, 9, 0, 0, 0, 0);
                x -= 0xa0000;
                func_06032820(&v, x, y, 1);
                vel.x = v.x << 4;
                vel.y = v.y << 4;
                vel.z = v.z << 4;
                func_0601ecf8(func_060154cc(&pos, D_06074b74->sect), &pos, &vel, D_06074a2c, -YAW, func_06013018(-0x5a0000 - PITCH), 14, 9, 0, 0, 0, 0);
                x += 0x140000;
                func_06032820(&v, x, y, 1);
                vel.x = v.x << 4;
                vel.y = v.y << 4;
                vel.z = v.z << 4;
                func_0601ecf8(func_060154cc(&pos, D_06074b74->sect), &pos, &vel, D_06074a2c, -YAW, func_06013018(-0x5a0000 - PITCH), 14, 9, 0, 0, 0, 0);
            /* only the normal shot ends with a break. After the cheat shot the original goes on into
               the nailgun below, and fires a nail as well */
            } else {
                SHELLS -= 2;
                SHELLS2 -= 2;
                dmg = quad(4);
                for (i = 0; i < 14; i++) {
                    list[i] = -1;
                    cnt[i] = 0;
                }
                for (i = 0; i < 14; i++) {
                    x = RND8;
                    y = RND8;
                    func_06032820(&v, x, y, 1);
                    h = func_0602c500(D_06074b74, &v, D_06074b74, D_06074b74->sect, &hit, &hsect);
                    if (h & 0x80000) {
                        func_0602b68c(h & 0xffff, dmg, list, cnt, 14);
                        func_0603e98c(&hit, hsect, 2);
                    } else if (h & 0x40000) {
                        if (!func_0601e41c(h)) {
                            func_0603e98c(&hit, hsect, 1);
                            if (D_0607459c[h & 0xffff].obj)
                                func_0602a7c4(D_0607459c[h & 0xffff].obj, 2, &hit, 0);
                        }
                    }
                }
                t = func_0602b5c8(D_06074b74, &hit, &v);
                func_0602b6cc(D_06074a2c, t ? &v : 0, list, cnt, 14);
                break;
            }
        /* nailgun: nails of 9, from the left and right barrel in turn */
        case 3:
            x = RND4;
            y = RND4;
            func_06032820(&v, x, y, 1);
            func_0602c500(D_06074b74, &v, D_06074b74, D_06074b74->sect, &hit, &hsect);
            /* fire button let go, or out of nails: end the firing pictures */
            if ((PRESSED && func_0601d164() <= 1) || !NAILS) {
                func_0601d4fc();
                func_0601d11c(D_06032454[3], D_06032478[3].a, D_06032478[3].b);
            }
            NAILS--;
            NAILS2--;
            D_0606b7a8++;
            dmg = quad(9);
            if (D_0606b7a8 & 1)
                func_06013054(func_06013018(YAW - 0xa0000), func_06013018(PITCH - 0x140000), &dir);
            else
                func_06013054(func_06013018(YAW + 0xa0000), func_06013018(PITCH - 0x140000), &dir);
            vel.x = v.x * 50;
            vel.y = v.y * 50;
            vel.z = v.z * 50;
            pos.x = D_06074b74->pos.x + (dir.x << 5) + (dir.x << 4);
            pos.y = D_06074b74->pos.y + (dir.y << 5) + (dir.y << 4);
            pos.z = D_06074b74->pos.z + (dir.z << 5) + (dir.z << 4);
            fl = tracer();
            func_0601ecf8(func_060154cc(&pos, D_06074b74->sect), &pos, &vel, D_06074a2c, -YAW, -PITCH, 18, dmg, fl, 0, 0, 0);
            break;
        /* super nailgun: nails of 18, two used each time */
        case 4:
            x = RND8;
            y = RND8;
            func_06032820(&v, x, y, 1);
            func_0602c500(D_06074b74, &v, D_06074b74, D_06074b74->sect, &hit, &hsect);
            if ((PRESSED && func_0601d164() <= 1) || !NAILS2) {
                func_0601d4fc();
                func_0601d11c(D_06032454[4], D_06032478[4].a, D_06032478[4].b);
            }
            NAILS -= 2;
            NAILS2 -= 2;
            dmg = quad(18);
            func_06013054(func_06013018(YAW), func_06013018(PITCH - 0x140000), &dir);
            vel.x = v.x * 50;
            vel.y = v.y * 50;
            vel.z = v.z * 50;
            pos.x = D_06074b74->pos.x + (dir.x << 5) + (dir.x << 4);
            pos.y = D_06074b74->pos.y + (dir.y << 5) + (dir.y << 4);
            pos.z = D_06074b74->pos.z + (dir.z << 5) + (dir.z << 4);
            fl = tracer();
            func_0601ecf8(func_060154cc(&pos, D_06074b74->sect), &pos, &vel, D_06074a2c, -YAW, -PITCH, 18, dmg, fl, 0, 0, 0);
            break;
        /* rocket launcher */
        case 6:
            x = RND4;
            y = RND4;
            func_06032820(&v, x, y, 1);
            func_0602c500(D_06074b74, &v, D_06074b74, D_06074b74->sect, &hit, &hsect);
            ROCKETS--;
            ROCKETS2--;
            func_06013054(func_06013018(YAW), func_06013018(PITCH), &dir);
            vel.x = v.x;
            vel.y = v.y;
            vel.z = v.z;
            pos.x = D_06074b74->pos.x + (dir.x << 5) + (dir.x << 4) + vel.x;
            pos.y = D_06074b74->pos.y + (dir.y << 5) + (dir.y << 4) + vel.y;
            pos.z = D_06074b74->pos.z + (dir.z << 5) + (dir.z << 4) + vel.z;
            /* cheat: the vore's missile */
            if (D_060b0a20[76] > -1 && (ITEMS & 2))
                func_060201fc(func_060154cc(&pos, D_06074b74->sect), pos.x, pos.y, pos.z, func_06013018(YAW + 0x5a0000), 0, D_06074a2c, 76, 1);
            else
                func_06039520(1, func_060154cc(&pos, D_06074b74->sect), &pos, &vel, 40, -YAW, -PITCH, D_06074a2c);
            break;
        default:
            return;
        }
    }
    /* all but the axe: kick the view up, up to 15 steps of a quarter degree, and light up the room */
    if (D_060648b8) {
        int k = 15 - D_060648bc;

        D_060648bc += k;
        PITCH += k << 14;
        func_0601e784(D_06074b74->sect, D_06074b74->pos.x, D_06074b74->pos.y + 0x50000, D_06074b74->pos.z, D_06064910, 0x3000);
    }
}
