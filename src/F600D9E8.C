#include "ENT.H"
extern int D_06074a40[], D_0605bf00, D_0605bf00_4, D_0605bf00_8, D_0605beb4, D_0605bc58, D_0605bf0c, D_0605bf10[], D_06074bd0;
extern int D_0605bddc[3];
extern char *D_0605bf1c[2][3], D_06065760_8[], D_06074ab0[], D_06074aaf;
extern short D_060b0a42;
extern ent_t *D_060b1540;
/* names for places that have no label of their own */
__asm__(".set _rune,0x0600d9d4");     /* You got the rune! */
__asm__(".set _D_0605bf00_4,0x0605bf04");
__asm__(".set _D_0605bf00_8,0x0605bf08");
__asm__(".set _D_06065760_8,0x06065768");
extern char rune[];
extern int func_0600d5dc(), func_0600d65c(), func_0603488c(), func_06043f2c(), func_06043fd4();
extern void func_060344f0(), func_0601df28(), func_06009d00(), func_0602a7d4(), func_0600a758(), func_0600a86c(), func_0600a9ac(), func_0600aacc(), func_060157a0();

/* tint the screen, unless it is tinted a lot already */
static __inline__ void tint(int a, int b, int c)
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

/* show a message for 240 screen refreshes (4 seconds) */
static __inline__ void say(char *s)
{
    if (s) {
        func_06043f2c(D_06074ab0, s);
        D_06074bd0 = 240;
    }
}

/* The player touches thing e: pick it up. Returns 0 if there is no use for it, so it stays.
   D_06074a40 is the player's state: [0] weapons and runes, [4] health, [5] how much the armour
   stops (%), [6] armour left, [7] settings (4 = easy game). */
int func_0600d9e8(ent_t *e)
{
    int kind, w, a, b;

    if (!e)
        return 0;
    kind = e->kind;
    switch (kind) {
    /* things that are only remembered, one bit for each */
    case 205 ... 226:
        D_06074a40[1] |= 1 << (kind - 205);
        D_0605bf00 = 1;
        D_0605bf00_4 = 2;
        D_0605bf00_8 = 6;
        break;
    /* a backpack with m rounds for weapon n */
    case 265: {
        int n = ((unsigned char *)e)[26], m = ((unsigned char *)e)[27], t;

        /* This comes back for all ammunition below: if the player holds the best weapon there is
           ammunition for, and the new ammunition makes a better one usable, change to that one. */
        w = func_0600d5dc();
        t = func_0600d65c(n, m);
        if (!t)
            return 0;
        if (D_06074aaf == w)
            func_060344f0(func_0600d5dc());
        func_0601df28(0, D_060b0a42 + 5);
        switch (t) {
        case 1:
            func_06043fd4(D_06065760_8, (char *)0x0600d7fc /* You get %d shells */, m);
            break;
        case 2:
            func_06043fd4(D_06065760_8, (char *)0x0600d810 /* You get %d nails */, m);
            break;
        case 3:
            func_06043fd4(D_06065760_8, (char *)0x0600d824 /* You get %d rockets */, m);
            break;
        case 4:
            func_06043fd4(D_06065760_8, (char *)0x0600d838 /* You get %d cells */, m);
            break;
        }
        func_06009d00(D_06065760_8);
        break;
    }
    /* small health: 15, or 20 in an easy game; never above 100 */
    case 46:
        if (D_06074a40[4] > 99)
            return 0;
        if (D_06074a40[7] & 4) {
            D_06074a40[4] += 20;
            func_06009d00((char *)0x0600d84c /* You receive 20 health */);
        } else {
            D_06074a40[4] += 15;
            func_06009d00((char *)0x0600d864 /* You receive 15 health */);
        }
        if (D_06074a40[4] > 100)
            D_06074a40[4] = 100;
        func_0601df28(0, D_060b0a42);
        break;
    /* health: 25, or 30 in an easy game */
    case 28:
        if (D_06074a40[4] > 99)
            return 0;
        if (D_06074a40[7] & 4) {
            D_06074a40[4] += 30;
            func_06009d00((char *)0x0600d87c /* You receive 30 health */);
        } else {
            D_06074a40[4] += 25;
            func_06009d00((char *)0x0600d894 /* You receive 25 health */);
        }
        if (D_06074a40[4] > 100)
            D_06074a40[4] = 100;
        func_0601df28(0, D_060b0a42 + 1);
        break;
    /* megahealth: 100 more, up to 200; starts to drain after 5 seconds */
    case 44:
        if (D_06074a40[4] > 199)
            return 0;
        D_06074a40[4] += 100;
        if (D_06074a40[4] > 200)
            D_06074a40[4] = 200;
        D_0605beb4 = 150;
        func_0601df28(0, D_060b0a42 + 2);
        func_06009d00((char *)0x0600d8ac /* You receive 100 health */);
        break;
    /* green, yellow and red armour */
    case 88:
    case 98:
    case 99:
        a = 0;
        b = 0;
        switch (kind) {
        case 88:
            a = 30;
            b = 100;
            break;
        case 98:
            a = 60;
            b = 150;
            break;
        case 99:
            a = 80;
            b = 200;
            break;
        }
        /* only if it is better than what is left of the old one */
        if (D_06074a40[5] * D_06074a40[6] >= a * b)
            return 0;
        D_06074a40[5] = a;
        D_06074a40[6] = b;
        func_0601df28(0, D_060b0a42 + 3);
        func_06009d00((char *)0x0600d8c4 /* You got the armor */);
        break;
    /* weapons: each comes with some ammunition, and is taken in hand at once */
    case 1:
        D_06074a40[0] |= 0x400;
        func_0600d65c(kind, 5);
        func_060344f0(2);
        func_0601df28(0, D_060b0a42 + 4);
        func_06009d00((char *)0x0600d8d8 /* You got the Double-barrelled Shotgun */);
        break;
    case 4:
        D_06074a40[0] |= 0x800;
        func_0600d65c(kind, 30);
        func_060344f0(3);
        func_0601df28(0, D_060b0a42 + 4);
        func_06009d00((char *)0x0600d900 /* You got the nailgun */);
        break;
    case 3:
        D_06074a40[0] |= 0x1000;
        func_0600d65c(kind, 30);
        func_060344f0(4);
        func_0601df28(0, D_060b0a42 + 4);
        func_06009d00((char *)0x0600d914 /* You got the Super Nailgun */);
        break;
    case 6:
        D_06074a40[0] |= 0x2000;
        func_0600d65c(kind, 5);
        func_060344f0(5);
        func_0601df28(0, D_060b0a42 + 4);
        func_06009d00((char *)0x0600d930 /* You got the Grenade Launcher */);
        break;
    case 0:
        D_06074a40[0] |= 0x4000;
        func_0600d65c(kind, 5);
        func_060344f0(6);
        func_0601df28(0, D_060b0a42 + 4);
        func_06009d00((char *)0x0600d950 /* You got the Rocket Launcher */);
        break;
    case 10:
        D_06074a40[0] |= 0x8000;
        func_0600d65c(kind, 15);
        func_060344f0(7);
        func_0601df28(0, D_060b0a42 + 4);
        func_06009d00((char *)0x0600d96c /* You got the Thunderbolt */);
        break;
    /* shells: 20 or 40 */
    case 9:
    case 29:
        w = func_0600d5dc();
        if (!func_0600d65c(kind, kind == 29 ? 20 : 40))
            return 0;
        if (D_06074aaf == w)
            func_060344f0(func_0600d5dc());
        func_0601df28(0, D_060b0a42 + 5);
        func_06009d00((char *)0x0600d984 /* You got the shells */);
        break;
    /* nails: 25 or 50 */
    case 12:
    case 47:
        w = func_0600d5dc();
        if (!func_0600d65c(kind, kind == 47 ? 25 : 50))
            return 0;
        if (D_06074aaf == w)
            func_060344f0(func_0600d5dc());
        func_0601df28(0, D_060b0a42 + 5);
        func_06009d00((char *)0x0600d998 /* You got the nails */);
        break;
    /* rockets: 5 or 10 */
    case 2:
    case 7:
        w = func_0600d5dc();
        if (!func_0600d65c(kind, kind == 2 ? 5 : 10))
            return 0;
        if (D_06074aaf == w)
            func_060344f0(func_0600d5dc());
        func_0601df28(0, D_060b0a42 + 5);
        func_06009d00((char *)0x0600d9ac /* You got the rockets */);
        break;
    /* cells: 6 or 12 */
    case 11:
    case 48:
        w = func_0600d5dc();
        if (!func_0600d65c(kind, kind == 11 ? 6 : 12))
            return 0;
        if (D_06074aaf == w)
            func_060344f0(func_0600d5dc());
        func_0601df28(0, D_060b0a42 + 5);
        func_06009d00((char *)0x0600d9c0 /* You got the cells */);
        break;
    /* not for picking up */
    case 70:
    case 74:
        return 0;
    /* silver key; its name depends on the level (key, runekey or keycard) */
    case 24:
        D_0605bc58 |= 1;
        func_0601df28(0, D_060b0a42 + D_0605bf10[D_0605bf0c]);
        func_06009d00(D_0605bf1c[0][D_0605bf0c]);
        break;
    /* gold key */
    case 27:
        D_0605bc58 |= 2;
        func_0601df28(0, D_060b0a42 + D_0605bf10[D_0605bf0c]);
        func_06009d00(D_0605bf1c[1][D_0605bf0c]);
        break;
    /* the four runes. The first one also sends a signal to the level (0xfeeb) */
    case 101 ... 104:
        D_06074a40[0] |= 0x10000 << (kind - 101);
        func_0601df28(0, D_060b0a42 + 7);
        say(rune);
        if (kind == 101)
            func_0602a7d4(D_060b1540, 12, 0xfeeb, 0);
        break;
    /* Ring of Shadows, Quad Damage, Biosuit, Pentagram of Protection */
    case 93:
        func_0600a758();
        break;
    case 94:
        func_0600a86c();
        break;
    case 8:
        func_0600a9ac();
        D_0605bf00 = 1;
        D_0605bf00_4 = 2;
        D_0605bf00_8 = 1;
        break;
    case 69:
        func_0600aacc();
        break;
    /* the map: shows all of the level */
    case 95:
        func_060157a0();
        func_06009d00(func_0603488c(3, 22));
        func_0601df28(0, D_060b0a42);
        break;
    case 45:
        func_0601df28(0, D_060b0a42 + 4);
        break;
    }
    /* a yellow flash for everything that was taken */
    tint(47, 47, 0);
    return 1;
}
