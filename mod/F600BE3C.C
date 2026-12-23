/* MOD: walk and swim through mod_walk and mod_swim (F60217BC.C) */
#include "ENT.H"
#include "FIXED.H"
typedef struct { char pad[56]; ent_t *ent; char pad2[24]; } hit_t;
typedef struct { char pad[36]; ent_t *ref; } wall_t;   /* 40 bytes */
typedef struct { short a[8], flags, pad[4]; char b, text; } sect_t;     /* 28 bytes */
extern hit_t D_06074cc0[];
extern wall_t *D_0607459c;
extern sect_t *D_060745b8;
extern unsigned short D_06061be0[], D_06074860[], D_0605bee8;
typedef struct { char a, b, c, d, e, f, g, h; } key_t;
extern char D_06061bf0[];
#define KEY(f) (((key_t *)D_06061bf0)->f)
extern int D_06074a28, D_06065834, D_0605bdc4, D_06065830, D_0605bc44, D_0605bc48, D_06074b4c, D_06065828, D_0606582c, D_06074b44, D_0605be8c, D_06065888, D_0605bee4, D_06074bd0;
extern int D_06074c80[3];
extern struct { int flags, f4; short s8, s10, s12, s14; int hp, f20, f24, items; } D_06074a40;
extern char D_06074c70, D_0605bec8, D_06074ab0[];
extern volatile char D_0607488c;
extern short D_06074858, D_06074892, D_060b0a40[];
extern info_t *D_06074b74;
extern ent_t *D_06074a2c;
extern char *D_0605be10[];
extern int func_0604b75c(), func_0604b710(), func_0601d194(), func_06015274(), func_06043f64(), func_06043f2c();
extern void func_0601574c(), func_06015778(), func_06032500(), func_06016de0(), func_0601df28(), mod_swim(), mod_walk(), func_060096ac(), func_06032630(), func_06034508(), func_06034534(), func_0602a7c4(), func_0600ebcc(), func_0603422c();

/* words that appear in some places */
static __inline__ void sign(int n)
{
    if (func_06043f64(D_06074ab0, D_0605be10[n]) || D_06074bd0 <= 0) {
        func_0601df28(0, D_060b0a40[0] + 23);
        if (D_0605be10[n]) {
            func_06043f2c(D_06074ab0, D_0605be10[n]);
            D_06074bd0 = 240;
        }
    }
}

/* the special floors */
static __inline__ void place(int n)
{
    if (D_060745b8[n].flags & 0x400)
        func_0600ebcc(n);
    else if (D_060745b8[n].flags & 0x800)
        sign(D_060745b8[n].text);
}

/* Run the player through the last b screen refreshes, one by one. The buttons of each are kept in
   a ring of 16 (D_06074860); a is where the newest one ends. */
void func_0600be3c(int a, int b)
{
    key_t *k = (key_t *)D_06061bf0;
    int i, h, save;
    unsigned short pad, changed, down;

    i = a - b;
    if (i < 0)
        i += 16;
    while (i != a) {
        pad = D_06074860[i];
        /* map on and C held: left and right change its size, instead of turning */
        if (D_06074a28 && !(D_06061be0[D_06061bf0[2]] & pad)) {
            if (!(pad & 0x4000)) {
                func_0601574c();
                pad |= 0x4000;
            }
            if (!(pad & 0x8000)) {
                func_06015778();
                pad |= 0x8000;
            }
        }
        /* which buttons are different from last time, and which were just pressed */
        changed = D_0605bee8 ^ pad;
        down = ~pad & changed;
        /* no control: dead, or held for a moment */
        if (!D_06065834 || D_0605bdc4) {
            if (D_0605bdc4)
                D_0605bdc4--;
            /* dead: lower the weapon, and let the view tip up to the sky */
            if (D_06065830) {
                func_06032500(0, 0x40000);
                func_06016de0();
                if (D_06074c80[1] <= 0x4fffff) {
                    D_0605bc44 += 0x1000;
                    D_06074c80[1] += D_0605bc44;
                    if (D_06074c80[1] > 0x5a0000)
                        D_06074c80[1] = 0x5a0000;
                    if (D_06074c80[1] < -0x5a0000)
                        D_06074c80[1] = -0x5a0000;
                } else
                    D_0605bc44 = 0;
            }
        } else {
            /* under water. When coming up out of it, get a few pushes upwards */
            if ((D_06074b74->flags & 16) && D_06074b4c > 2)
                D_06074c70 = 5;
            else {
                if (D_06074c70 == 5) {
                    if (D_06074b74->vel.y >= 0) {
                        D_0605bec8 = 1;
                        pad &= ~D_06061be0[D_06061bf0[3]];
                    } else
                        D_06074c70 = 0;
                    func_0601df28(0, D_060b0a40[0] + 4);
                }
                if (D_06074c70) {
                    D_06074b74->vel.y += 0x2666;
                    D_06074c70--;
                }
            }
            /* a special way to play in which the player always swims */
            if (D_06074a40.items & 64)
                mod_swim(pad, changed);
            else
                mod_walk(pad, changed);
            /* lean over a little when stepping sideways: with analog triggers as far as they are pressed */
            if (D_0607488c && D_06061be0[KEY(g)] == 8 && D_06061be0[D_06061bf0[7]] == 128)
                D_06065828 = FIXED_MUL(0x30000, (D_06074858 - D_06074892) << 8);
            else if (!(D_06061be0[D_06061bf0[7]] & pad) || !(D_06061be0[KEY(g)] & pad)) {
                if (!(D_06061be0[D_06061bf0[7]] & pad) && D_06065828 < 0x30000)
                    D_06065828 += 0x6000;
                if (!(D_06061be0[KEY(g)] & pad) && D_06065828 > -0x30000)
                    D_06065828 -= 0x6000;
            /* and straighten up again */
            } else {
                if (D_06065828) {
                    if (D_06065828 > 0) {
                        D_06065828 -= 0x6000;
                        if (D_06065828 < 0)
                            D_06065828 = 0;
                    } else {
                        D_06065828 += 0x6000;
                        if (D_06065828 > 0)
                            D_06065828 = 0;
                    }
                }
            }
            /* a blow also tips the view; this dies away */
            if (D_0606582c) {
                if (D_0606582c > 0) {
                    D_0606582c -= 0x9000;
                    if (D_0606582c < 0)
                        D_0606582c = 0;
                }
                if (D_0606582c < 0) {
                    D_0606582c += 0x9000;
                    if (D_0606582c > 0)
                        D_0606582c = 0;
                }
            }
            D_06074c80[2] = D_06065828 - D_0606582c;
            /* dead: a sound, and thrown backwards */
            if (D_06074a40.hp <= 0) {
                D_06065830 = 1;
                D_06074b44 = 1;
                D_06065834 = !D_06065830;
                func_060096ac(D_0605be8c);
                func_0601df28(0, D_060b0a40[0] + 2);
                save = 0;
                D_0605bc44 = save;
                D_0605bc48 = save;
                D_06074b74->vel.y += 0x60000;
                D_06074b74->vel.x += func_0604b710(D_06074c80[0]) * 5;
                D_06074b74->vel.z -= func_0604b75c(D_06074c80[0]) * 5;
                D_06065888 = 120;
            }
            /* fire button held: fire, unless the weapon is still busy */
            if (!(D_06061be0[D_06061bf0[0]] & pad)) {
                if (func_0601d194())
                    func_06032630();
            } else
                D_0605bee4 = 0;
            /* next and previous weapon */
            if (D_06061be0[k->f] & down)
                func_06034508((unsigned char)(D_06074a40.flags >> 8));
            if (D_06061be0[k->e] & down)
                func_06034534((unsigned char)(D_06074a40.flags >> 8));
            /* turn the view; keep the direction within half a circle, and up and down within 90 degrees */
            D_06074c80[0] += D_0605bc48;
            D_06074c80[1] += D_0605bc44;
            if (D_06074c80[0] > 0xb40000)
                D_06074c80[0] -= 0x1680000;
            if (D_06074c80[0] < -0xb40000)
                D_06074c80[0] += 0x1680000;
            if (D_06074c80[1] > 0x5a0000)
                D_06074c80[1] = 0x5a0000;
            if (D_06074c80[1] < -0x5a0000)
                D_06074c80[1] = -0x5a0000;
        }
        /* move, and tell what was bumped into */
        save = D_06074b74->flags;
        if (D_06074a40.items & 64)
            D_06074b74->flags |= 16;
        h = func_06015274();
        if (h & 0x80000) {
            if (D_06074cc0[h & 0xffff].ent)
                func_0602a7c4(D_06074cc0[h & 0xffff].ent, 21, D_06074a2c, 0);
        } else if (h & 0x40000) {
            if (D_0607459c[h & 0xffff].ref)
                func_0602a7c4(D_0607459c[h & 0xffff].ref, 4, 0, 0);
        }
        if (D_06074a40.items & 64)
            D_06074b74->flags = save;
        /* secret areas and signs belong to the sector the player is in */
        place(D_06074a2c->info->sect);
        func_0603422c(D_0605bc48);
        i++;
        D_0605bee8 = pad;
        if (i == 16)
            i = 0;
    }
}
