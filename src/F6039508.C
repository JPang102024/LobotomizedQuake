#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
typedef struct { char pad[36]; int *ref; } wall_t;   /* 40 bytes */
typedef struct { char pad[56]; ent_t *ent; int flags; char pad2[20]; } hit_t;
extern wall_t *D_0607459c;
extern hit_t D_06074cc0[];
extern ent_t *D_06074a2c;
extern int D_06074c50;
extern short D_06064bb8[];
extern int func_06013018();
extern void D_060390a0(), func_0602a7c4(), func_0602b9f4(), func_0603e790(), func_06018288();

static __inline__ void turn(int *p, int a, int b)
{
    a += b;
    *p = a;
}

/* throw a grenade, or set it off at once when something is in the way */
ent_t *func_06039520(int lit, int sect, vec_t *pos, vec_t *dir, int speed, int yaw, int pitch, ent_t *owner)
{
    vec_t at;
    int s, r, dmg, range, small;
    ent_t *e, *t;

    r = func_0602c500(owner->info, dir, pos, sect, &at, &s);
    if (r && func_060128ac(pos->x - at.x, pos->y - at.y, pos->z - at.z) < 0x640000) {
        t = 0;
        small = 0;
        if (r & 0x80000)
            t = D_06074cc0[r & 0xffff].ent;
        if ((r & 0x40000) && owner == D_06074a2c && D_0607459c[r & 0xffff].ref)
            func_0602a7c4(D_0607459c[r & 0xffff].ref, 2, pos, 0);
        range = 120;
        dmg = func_0601312c() / 65535.0 * 20.0 + 100.0;
        if (owner == D_06074a2c && D_06074c50) {
            dmg <<= 2;
            range <<= 2;
            small = 1;
        }
        if (t) {
            if (*(int *)t == 0xf20005)
                dmg /= 2;
            func_0602a7c4(t, 10, dmg, owner);
        }
        func_0602b9f4(owner, owner, &at, s, range, t, small);
        func_06028290(s, at.x, at.y, at.z, 36, 80000, 0, 0);
        func_0603e790(&at, s);
        return 0;
    }
    if (lit)
        e = (ent_t *)func_0602a7a0(D_060390a0, 22, 4);
    else
        e = (ent_t *)func_0602a7a0(D_060390a0, 87, 4);
    if (!e)
        return 0;
    e->info = (info_t *)func_060134a4(sect, 0x100000, 0x10000, 0, 0, 0x2000007, e);
    if (!e->info)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->pos = *pos;
    e->info->vel = *dir;
    e->info->vel.x *= speed;
    e->info->vel.y *= speed;
    e->info->vel.z *= speed;
    e->f20 = (int)D_06064bb8;
    e->f28 = (int)owner;
    func_06036d28(e, 0);
    S32(e, 32) = 150;
    e->info->f76 = func_06013018(yaw);
    turn(&e->info->f80, pitch, 0x5a0000);
    e->info->s74 = 14;
    if (e->info->f80 > 0xb40000)
        e->info->f80 -= 0x1680000;
    if (lit) {
        e->info->f36 = 48000;
        func_06018288(e->info, 21, 26, 31);
    } else
        e->info->f36 = 32000;
    return e;
}
