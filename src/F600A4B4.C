#include "ENT.H"
extern struct { int f0, f4, f8, f12, health, absorb, armor, items; char pad[79], level; } D_06074a40;
extern int D_06065830, D_06074c60, D_0605beb0, D_0605bc50, D_0605be8c, D_0605be90[], D_0606582c;
extern int D_0605bddc[3];
extern short D_060b0a40[];
extern unsigned short func_0601312c();
extern void func_0601df28();
extern int abs(int);

/* colour the screen for a moment, unless it is coloured a lot already */
static __inline__ void flash(int a, int b, int c)
{
    int x, y, z;

    x = D_0605bddc[0] + a;
    if (abs(x) > 255)
        return;
    y = D_0605bddc[1] + b;
    if (abs(y) > 255)
        return;
    z = D_0605bddc[2] + c;
    if (abs(z) > 255)
        return;
    D_0605bddc[0] = x;
    D_0605bddc[1] = y;
    D_0605bddc[2] = z;
}

/* tip the view to one side, for a blow. The original has it in five nearly equal forms */
static __inline__ void kick(int s, int n)
{
    if (func_0601312c() & 1)
        n = s * (n >> 1);
    else
        n = n >> 1;
    D_0606582c += n << 16;
}

static __inline__ void tilt(int n)
{
    D_0606582c += (n >> 1) << 16;
}

static __inline__ void tiltback(int n)
{
    D_0606582c -= (n >> 1) << 16;
}

static __inline__ void kick2(int n)
{
    if (func_0601312c() & 1)
        tiltback(n);
    else
        tilt(n);
}

static __inline__ void kick3(int n)
{
    int k = func_0601312c() & 1;

    n >>= 1;
    if (k)
        D_0606582c -= n << 16;
    else
        D_0606582c += n << 16;
}

static __inline__ int kick4(int v, int n)
{
    return (func_0601312c() & 1) ? v - ((n >> 1) << 16) : v + ((n >> 1) << 16);
}

/* Hurt the player: dmg is how much, by is who or what did it.
   D_0605be8c keeps the cause, for the message if the player dies. "level" is a wrong name here:
   it is the weapon in the player's hands. */
void func_0600a4b4(int dmg, ent_t *by)
{
    int saved = 0, s, t, u;

    /* a quarter less in an easy game, a quarter more in a hard one */
    if (D_06074a40.items & 4)
        dmg -= dmg >> 2;
    else if (D_06074a40.items & 8)
        dmg += dmg >> 2;
    if (dmg <= 0)
        return;
    if (D_06065830)
        return;
    /* Pentagram of Protection: only a sound */
    if (D_06074c60) {
        if (D_0605beb0 <= 0) {
            func_0601df28(0, D_060b0a40[1] + 13);
            D_0605beb0 = 30;
        }
    } else {
        /* the armour takes its part */
        saved = dmg * D_06074a40.absorb / 100;
        /* not with the "Paul Mode" cheat */
        if (!D_0605bc50) {
            D_06074a40.health -= dmg - saved;
            if (by) {
                /* by the player: name the weapon (grenade, rocket, thunderbolt) */
                if (by->kind == 13) {
                    switch (D_06074a40.level) {
                    case 5: D_0605be8c = 43; break;
                    case 6: D_0605be8c = 22; break;
                    case 7: D_0605be8c = 10; break;
                    case 0: case 1: case 2: case 3: case 4:
                    default: D_0605be8c = 13; break;
                    }
                /* a grenade: thrown by an ogre? */
                } else if (by->kind == 43) {
                    if (*(short *)by->f28 == 246)
                        D_0605be8c = 246;
                    else
                        D_0605be8c = 43;
                /* a laser: fired by an enforcer? */
                } else if (by->kind == 77) {
                    if (*(short *)by->f28 == 245)
                        D_0605be8c = 245;
                    else
                        D_0605be8c = 77;
                } else
                    D_0605be8c = by->kind;
            } else
                D_0605be8c = 0;
            /* the armour is used up */
            D_06074a40.armor -= saved;
            if (D_06074a40.armor <= 0) {
                D_06074a40.health += D_06074a40.armor;
                D_06074a40.absorb = 0;
                D_06074a40.armor = 0;
            }
            /* a cry of pain, once a second at most; other ones for drowning and burning */
            if (D_0605beb0 <= 0) {
                switch (D_0605be8c) {
                case 102:
                    s = (func_0601312c() & 1) ? 7 : 8;
                    break;
                case 103:
                case 104:
                    s = (func_0601312c() & 1) ? 16 : 17;
                    break;
                default:
                    s = D_0605be90[func_0601312c() & 7];
                    break;
                }
                func_0601df28(0, D_060b0a40[0] + s);
                D_0605beb0 = 30;
            }
        }
        /* tip the view, but not more than 18 degrees */
        kick2(dmg - saved);
        D_0606582c = D_0606582c < -0x120000 ? -0x120000 : D_0606582c > 0x120000 ? 0x120000 : D_0606582c;
    }
    /* a red flash, brighter for more harm */
    t = (dmg - saved) * 2;
    if (t > 63)
        t = 63;
    flash(t, -t, -t);
}
