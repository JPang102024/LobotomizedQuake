/* MOD: just before each picture is drawn, turn the view through mod_view (F60217BC.C); after the
   status bar, draw the crosshair through mod_cross (F601F4F8.C). The original never let "lim", the refreshes
   to wait before showing a picture, go below 1, which held it to 30 pictures a second; here it can
   reach 0, for 60 */
#include "ENT.H"
#include "FADE.H"
typedef struct { short x0, y0, x1, y1; } rect_t;
typedef struct { int n; int *cur, *base; } mat_t;
typedef struct { char pad[8]; unsigned char b8, b9, b10, b11, b12, b13, b14, b15; } scl_t;
typedef struct { unsigned char b0, b1, b2, b3, b4, b5, b6, b7; short s8, s10; int i12; char pad[124]; } cfg_t;
typedef struct { short kind; char pad[142]; } fake_t;
typedef struct { int flags, f4; short s8, s10, s12, s14; int hp, f20, f24, items; int ammo[8]; char f64[10]; unsigned char next; } game_t;
typedef struct { short a, b, x, y, z, h, first, last, flags, pad[4]; char light, text; } sect_t;   /* 28 bytes */

extern volatile int D_06057380;
extern int D_0605bc54, D_060748a4, D_06074ca4, D_06074bd8, D_06074b44, D_06065970, D_06064bbc, D_06074b60, D_06074bc0, D_06074bc4;
extern int D_06074ca8, D_06074b58, D_0605bf38, D_06074578, D_0605bf0c, D_06074a28, D_06065830, D_0606587c, D_06065880, D_06065884, D_0605bc30;
extern int D_06074a30, D_06074b4c, D_0605bdc8, D_06074c5c, D_06074b34, D_06074bdc, D_06065834, D_06074bd4, D_06074bcc, D_06074a04, D_0605bc28;
extern int D_06064948, D_0605bc34, D_06074b68, D_06074c64, D_0605bf34, D_0605bc58, D_0606596c, D_06065828, D_0606582c, D_0605bf00, D_06074c54;
extern int D_06074c58;
extern int D_06065950, D_0605beb8, D_060c314c, D_0605beb0, D_06065888, D_060c3130[], D_06074b48, D_060748a0, D_06074b50, D_06074b54, D_0605beb4;
extern int D_06074a24, D_06074b40, D_0605bdcc, D_0605bdd0, D_0605bdd4, D_06074c50, D_06074bc8, D_06074b70, D_06074cac, D_06074c60, D_06074b6c;
extern int D_0605bc4c, D_0605bc50, D_06063d64, D_0605bc2c, D_06074b3c, D_06074a0c;
extern volatile int D_06057388, D_0605738c;
extern int D_06074c80[];
extern char D_06074ab0[], D_06065890[][64], D_06074c70, D_06074b80[], D_060ce5e0, D_0605beea[];
extern volatile char D_06074854, D_0607484c;
extern unsigned char D_06074b64;
extern short D_060ce66c, D_060b1270[], D_060b0a40[];
extern short D_060a0180, D_060847c0, D_06085778, D_060a1138;
extern sect_t *D_060745b8;
extern ent_t *D_06074a08, *D_06074a2c, *D_060c2620, *D_060b1540;
extern info_t *D_06074b74;
extern game_t D_06074a40, D_06074be0;
extern volatile unsigned short D_06074856;
extern char *D_0605bc70[][17], *D_0605bf3c[];
extern int D_060748b0[][17], D_0605bc5c[];
extern void (*D_06000344)();
extern int func_06011e20(), func_06016878(), func_0602d1ac(), func_06015f54(), func_0603d4a0(), func_0601db80(), func_0601764c(), func_06007054();
extern int func_0601ceac(), func_0603d754(), func_0601cf9c(), func_0601d07c(), func_06013018(), func_0604c584(), func_0601259c(), func_0602dfcc();
extern char func_0602d06c();
extern unsigned func_06044028();
extern ent_t *func_0601e514();
extern void func_06016270(), func_0601d844(), func_06012e4c(), func_060361c0(), func_0603fc5c(), func_06040248(), func_06040280(), func_0604073c(), func_06040950();
extern void func_060409a8(), func_06013248(), func_0604bde8(), func_0603495c(), func_0603ddc8(), func_06034b44(), func_06035680(), func_06035cb8(), func_0603de80();
extern void func_0604c07c(), func_0604c088(), func_0602d554(), func_0602a6f8(), func_060212d4(), func_0601cc48(), func_0604131c(), func_06008f84(), func_060162c4();
extern void func_060162f4(), func_0600c584(), func_06015fc0(), func_0601601c(), func_060409d0(), func_06040a2c(), func_06016de0(), func_060361e8(), func_06017680();
extern void func_0601db04(), func_06017660(), func_0603d3e0(), func_0601634c(), func_0601a978(), func_0601a9c4(), func_060132c8(), func_060348a8(), func_0602c8b0();
extern void func_060157ac(), func_060166f8(), func_060132e8(), func_060324b8(), func_06007540(), func_0601df3c(), func_0600abc8(), func_0602abd8(), func_0600ea2c();
extern void func_0600eaf8(), func_0602bdec(), func_0600d0e0(), func_0600ecf8(), func_060180dc(), func_06032624(), func_0603618c(), func_06041518(), func_060375b0();
extern void func_0603d3d8(), func_0603e210(), func_0601c128(), func_0601d758(), func_0601df28(), func_0600edcc(), func_0601d534();
extern int func_060090c8(), func_0600d9e8();
extern void func_0604c0a0(), func_0604c2c4(), func_0604c11a(), func_0604c1f4(), func_0604c0c0(), func_060355c0(), func_06035514(), func_0601ad7c(), func_0600be3c();
extern void func_06036034(), func_06037530(), func_0603e44c(), func_06008d34(), func_0600ad44(), func_0602a684(), func_06009d00(), func_0600d2d8();
extern void func_06040054(int, int, short, short, short);
extern void func_0600a918(), func_0601b484(), func_060166a4(), func_06018144(), func_06014f00(), func_0602a6a4(), func_0603e188(), func_060159e0(), func_06034238();
extern void func_0604c0b8(), func_06009dc0(), func_0600cd3c(), func_060121a4(), mod_cross(), func_0604bfc4(), func_0600cfd0(), func_0600e4b4();
extern void func_0602d630(), func_0603d3dc(), func_06036058(), mod_view(), func_0603616c();
extern void func_06016844();

/* was button b pressed since the last picture? (buttons read 0 while down) */
#define PRESSED(b) (!(D_06074856 & (b)) && (D_0605bc2c & (b)))

static const int counts[7] = { 1, 1, 1, 1, 8, 40, -1 };

/* add to one colour of the screen tint, unless it would go out of range */
static __inline__ int shift(int *v, int dx, int dy, int dz)
{
    int x, y, z;

    x = v[0] + dx;
    if (abs(x) > 255)
        return 0;
    y = v[1] + dy;
    if (abs(y) > 255)
        return 0;
    z = v[2] + dz;
    if (abs(z) > 255)
        return 0;
    v[0] = x;
    v[1] = y;
    v[2] = z;
    return 1;
}

/* start fading the picture in from black */
static __inline__ void fade_in(int step, int fade)
{
    D_06074b64 = 4;
    set_step(step, step, step);
    set_target(0, 0, 0);
    if (fade)
        D_0606588c = fade_dist();
    else
        D_0606588c = 0;
}

/* let the player control the game, unless dead or busy */
static __inline__ void idle(int busy)
{
    D_06065834 = D_06065830 == 0 && busy == 0;
}

static __inline__ void move(mat_t *m, int x, int y, int z)
{
    func_0604c0c0(m, x, y, z);
}

/* see through the eyes of e */
static __inline__ void look(ent_t *e)
{
    info_t *o = e->info;

    if (o) {
        D_06074b74 = o;
        D_06074c80[0] = o->f76;
        D_06074c80[1] = o->f80;
    }
}

/* set up the background screens */
static __inline__ void screen(void)
{
    scl_t scl, *s = &scl;

    func_0603fc5c(1);
    func_06040248(s);
    s->b8 = 1;
    s->b9 = 1;
    s->b10 = 3;
    s->b11 = 2;
    s->b14 = 1;
    func_06040280(s);
    func_0604073c(0xff00, 7);
    func_0604073c(4, 6);
    func_0604073c(2, 7);
    func_0604073c(0x100, 4);
    func_06040950(1, 1, 1);
    func_060409a8(D_0605beea);
}

/* load a 256 KB picture from file f into video memory for a background screen */
static __inline__ void bitmap(int f)
{
    cfg_t cfg;

    func_0601601c(f, 0x25e40000, 0x40000);
    func_060409d0(&cfg);
    cfg.b0 = 1;
    cfg.b4 = 1;
    cfg.b5 = 1;
    cfg.b6 = 1;
    cfg.b7 = 0;
    cfg.i12 = 0x40000;
    cfg.s10 = 0;
    func_06040a2c(4, &cfg);
}

/* The main loop of the game: load level "name", then play it until something ends it.
   level 0 is the title screen, where a camera flies through a level. "music" is a wrong
   name: it is the number of the picture to show while loading (func_0602d090).
   Returns what to do next: 1 = title screen, 2 = try this level again, 3 = new game,
   5 = choose a level, 100 to 199 = go to that level + 100. */
int func_0600ef5c(char *name, int level, int music)
{
    rect_t r;
    mat_t mat;
    int stack[4][12];
    int snd, tics, dt, x, lim, slow, yaw, pitch, n, respawn, state, slot, pause, nopad;
    int cd, zero;

    /* the whole screen, 320 x 240 */
    r.x0 = 0;
    r.y0 = 0;
    r.x1 = 319;
    r.y1 = 239;
    zero = 0;
    n = 0;
    respawn = 0;
    state = 0;
    pause = 0;
    nopad = 0;
    cd = 0;
    if (!level)
        D_06057380 = 1;
    else
        D_06057380 = 0;
    /* blank the screen and get the hardware ready */
    D_0605bc54 = 0;
    func_06016270();
    func_0601d844();
    D_060748a4 = 0;
    D_06074ca4 = 0;
    func_06012e4c();
    func_060361c0();
    screen();
    {
    int f, g, pics;

    func_06013248(0);
    func_0604bde8(0, 1, 0);
    func_0603495c(1448, 200, 1224, 240, 0x8000);
    func_0603ddc8(0xfffe);
    /* draw three empty pictures, so nothing old is left in either frame buffer */
    {
        int i;

        for (i = 0; i < 3; i++) {
            func_06034b44();
            func_06035680();
            func_06035cb8();
            func_0603de80();
        }
    }
    /* fonts, picture memory and the matrix stack */
    slot = func_06011e20(4, 7);
    slot = func_06016878(slot, counts);
    func_0604c07c(&mat, 4, stack);
    func_0604c088(&mat);
    func_0602d554();
    /* forget the messages and counters of the last level */
    D_06074ab0[0] = 0;
    D_06065890[0][0] = 0;
    D_06065890[1][0] = 0;
    D_06065890[2][0] = 0;
    D_06074bd8 = 0;
    D_06074b44 = 0;
    D_06065970 = 0;
    D_06064bbc = 0;
    D_06074b60 = 0;
    D_06074bc0 = 0;
    D_06074bc4 = 240;
    D_06074a08 = 0;
    D_06074ca8 = 0;
    D_06074b58 = 0;
    D_0605bf38 = 0;
    func_0602a6f8();
    func_060212d4();
    func_0601cc48();
    func_0604131c(1, 0, 1, 0xfffffff, 0, 0, 0, 0);
    func_06008f84(0, 0, 0);
    /* work out the total size of the three files, for the loading progress */
    if (level)
        func_060162c4(1);
    func_060162f4(func_0602d1ac(music));
    func_060162f4("+STATIC.DAT");
    func_060162f4(name);
    /* file 1: the picture shown while loading */
    f = func_06015f54(func_0602d1ac(music));
    func_0600c584(f);
    func_06013248(1);
    func_06015fc0(f);
    /* file 2: what every level uses: font, sounds, weapon pictures */
    f = func_06015f54("+STATIC.DAT");
    slot = func_0603d4a0(f, slot);
    bitmap(f);
    func_06016de0();
    snd = func_0601db80(f);
    pics = func_0601764c(f);
    func_0601d07c(f);
    func_06015fc0(f);
    /* file 3: the level itself */
    g = func_06015f54(name);
    func_060361e8(g);
    func_06017680(g);
    func_06007054(g, pics);
    func_0601db04(g);
    func_06017660(g);
    func_0601ceac(g, pics, snd);
    func_0603d3e0(g);
    func_0603d754(g, slot);
    func_0601cf9c(g, pics);
    func_06015fc0(g);
    func_0601634c();
    /* choose a light for the special sectors (under water, slime, lava) */
    {
        int i;

        for (i = 0; i < D_06074578; i++) {
            if (D_060745b8[i].flags & 64)
                D_060745b8[i].light = 3;
            else if (D_060745b8[i].flags & 128)
                D_060745b8[i].light = 4;
            else if (D_060745b8[i].flags & 256)
                D_060745b8[i].light = 5;
            else if (D_060745b8[i].flags & 1)
                D_060745b8[i].light = 2;
        }
    }
    func_0601a9c4(func_0601a978);
    func_060132c8(1);
    /* go black, and stay black until the level is ready */
    func_06008f84(-255, -255, -255);
    func_060348a8(240, 0);
    func_0602c8b0();
    func_060157ac();
    func_060166f8();
    func_060132e8();
    /* clear everything that belongs to one play of the level */
    D_0605bf0c = func_0602d06c(level);
    D_06074a28 = 0;
    tics = 0;
    func_060324b8();
    D_06065830 = tics;
    D_0606587c = tics;
    D_06065880 = tics;
    D_06065884 = tics;
    func_06007540();
    /* start the music */
    if (D_0605bc30 && level == 3)
        func_0601df3c(35);
    else
        func_0601df3c(level);
    func_0600abc8();
    D_06074c70 = 0;
    D_06074a30 = 0;
    D_06074b4c = 0;
    D_0605bdc8 = 360;
    D_06074c5c = 0;
    D_06074b34 = 0;
    D_06074bdc = 0;
    /* fade in, then put the monsters and items in their places */
    D_06065834 = D_06065830 == 0 && D_06074b60 == 0;
    fade_in(15, 1);
    D_06074a2c = 0;
    D_06074b74 = 0;
    D_06074c80[1] = 0;
    D_06074c80[0] = 0;
    func_0602abd8();
    func_0600ea2c();
    func_0600eaf8();
    /* the level clock: steps left in this second, seconds, minutes */
    D_06074bd4 = 30;
    D_06074bcc = 0;
    D_06074a04 = 0;
    func_0602bdec();
    /* no start position in the level? then make a player anyway */
    if (!D_06074a2c)
        D_06074a2c = func_0601e514(0, 0);
    look(D_06074a2c);
    /* title screen: "leave" at once, which starts the flying camera */
    if (!D_0605bc28) {
        D_06074b44 = 1;
        func_0600d0e0(1);
        func_0600ecf8();
    }
    if (D_0605bc28 == 29 || D_0605bc28 == 33)
        D_06064948 = 1;
    else
        D_06064948 = 0;
    /* the end of the game, with the rolling credits */
    if (D_0605bc34) {
        D_0605bc34 = 0;
        state = 4;
    }
    if (D_0605bc30) {
        D_0605bc30 = 0;
        D_0605bc34 = 1;
        D_06074b68 = 0;
        D_06074c64 = 0;
        D_0605bf34 = 0;
        func_0600d0e0(0);
    }
    func_060180dc();
    D_0605bc58 = 0;
    D_0606596c = 0;
    /* start the clocks and the view */
    slow = 0;
    dt = 0;
    x = 0;
    yaw = D_06074c80[0];
    pitch = D_06074c80[1];
    D_06074c80[2] = D_06065828 = D_0606582c = x;
    D_0605bf00 = x;
    func_06032624(1);
    func_0603618c();
    D_06057388 = x;
    lim = 1;
    D_060ce5e0 |= 0x80;
    D_060ce66c |= 1;
    func_06041518(4, 0);
    /* things carried over from the last level: six doors or switches to set off once */
    if (D_06074a40.items & 0x1000) {
        D_06074a40.items &= ~0x1000;
        {
            int i;

            for (i = 0; i < 6; i++)
                func_060375b0(12, i + 11000, 0);
        }
        }
    /* on the start map, show the four runes already won */
    if (level == 1) {
        if (D_06074a40.flags & 0x10000)
            func_060375b0(12, 5001, 0);
        if (D_06074a40.flags & 0x20000)
            func_060375b0(12, 5002, 0);
        if (D_06074a40.flags & 0x40000)
            func_060375b0(12, 5003, 0);
        if (D_06074a40.flags & 0x80000)
            func_060375b0(12, 5004, 0);
    }
    D_06074c54 = 0;
    D_06074c58 = 0x4fcd139e;
    func_0603d3d8();
    func_0603e210();
    func_0601c128();
    {
    fake_t e;

    /* easy game: start with some armour */
    if ((D_06074a40.items & 4) && (unsigned)D_0605bc28 > 1 && !D_0605bc34) {
        e.kind = 88;
        func_0600d9e8(&e);
    }
    for (;;) {
        int ta[6], tb[6];

        /* --- from here on, once for every picture --- */
        D_06074c54++;
        if (D_06074c54 & 1)
            D_06074c58 = (D_06074c58 << 1) | (D_06074c58 < 0);
        D_0605738c = 0;
        /* after a long delay, catch up by 8 screen refreshes at most */
        if (dt > 8)
            dt = 8;
        /* title screen: the camera flight takes turns with full-screen pictures */
        if (!D_0605bc28) {
            /* cd counts down how long a picture stays up */
            if (cd) {
                cd--;
                /* nearly over: start fading out */
                if (cd == 1) {
                    if (state == 1)
                        func_060090c8(10, 0);
                    else if (state == 2)
                        D_06074b64 = 3;
                    else if (state == 3) {
                        func_0601d758(0xfeed, D_060b1270[254] + 3);
                        func_0601df28(0xfeeb, D_060b1270[254] + 2);
                        func_060090c8(state, 1);
                    } else if (state == 4)
                        func_060090c8(state, 1);
                    else
                        func_060090c8(10, 0);
                }
                /* faded out: go on to the next picture */
                if (!cd && D_06074b64 == 3) {
                    switch (state) {
                    case 0:
                        state = 1;
                        func_060348a8(240, 0);
                        func_0601df3c(0);
                        fade_in(10, 1);
                        break;
                    case 1:
                        state = 2;
                        func_06016270();
                        func_060132c8(3);
                        func_0600edcc(state);
                        cd = 200;
                        fade_in(10, 1);
                        func_0601df28(0xfeeb, D_060b1270[254]);
                        break;
                    case 2:
                        state = 3;
                        cd = 120;
                        func_060132c8(state);
                        func_0600edcc(state);
                        func_0601d758(0xfeeb, D_060b1270[254]);
                        D_06074b64 = 0;
                        D_0606588c = 0;
                        func_0601d534(15);
                        func_0601df28(0xfeeb, D_060b1270[254] + 1);
                        break;
                    case 3:
                        goto quit;
                    case 4:
                        state = 0;
                        func_060132c8(3);
                        func_0600edcc(0);
                        cd = 130;
                        fade_in(4, 1);
                        break;
                    }
                } else if (!cd)
                    cd = 1;
                /* hidden sound test: on this picture, hold R and press L, X, Y, Z, B or C */
                else if (state == 3) {
                    if (!(D_06074856 & 0x80)) {
                        if (PRESSED(8))
                            func_0601df28(0xfeed, D_060b1270[254] + 3);
                        else if (!(D_0605bc2c & 8) && (D_06074856 & 8)) {
                            func_0601d758(0xfeed, D_060b1270[254] + 3);
                            func_0601df28(0xfeed, D_060b1270[254] + 4);
                        }
                        if (PRESSED(0x40))
                            func_0601df28(0xfeed, D_060b1270[254] + 5);
                        else if (PRESSED(0x20))
                            func_0601df28(0xfeed, D_060b1270[254] + 6);
                        else if (PRESSED(0x10))
                            func_0601df28(0xfeed, D_060b1270[254] + 7);
                        else if (PRESSED(0x100))
                            func_0601df28(0xfeed, D_060b1270[254] + 8);
                        else if (PRESSED(0x200))
                            func_0601df28(0xfeed, D_060b1270[254] + 9);
                    }
                }
            }
            /* the camera has flown all the way round: back to the pictures */
            if (respawn && D_06074b64 == 3) {
                respawn = 0;
                D_06065950 = respawn;
                D_06065890[0][0] = 0;
                func_060132c8(3);
                func_0600edcc(state);
                fade_in(10, 0);
                D_06074a08->info->f76 = func_06013018(0x1640000);
                cd = 130;
            }
        }
        /* build the view matrix: roll, pitch, yaw, then the player's position */
        func_0604c0a0(&mat);
        func_0604c2c4(&mat, D_06074c80[2]);
        func_0604c11a(&mat, D_06074c80[1]);
        func_0604c1f4(&mat, D_06074c80[0]);
        /* an explosion near by shakes the view */
        if (D_0606596c) {
            D_06074b74->pos.x += func_0604c584() % (unsigned)(D_0606596c << 15) - (D_0606596c << 14);
            D_06074b74->pos.y += func_0604c584() % (unsigned)(D_0606596c << 15) - (D_0606596c << 14);
            D_06074b74->pos.z += func_0604c584() % (unsigned)(D_0606596c << 15) - (D_0606596c << 14);
            D_0606596c--;
        }
        func_0604c0c0(&mat, -D_06074b74->pos.x, -D_06074b74->pos.y + D_0605beb8, -D_06074b74->pos.z);
        /* draw the world */
        func_06034b44();
        func_06035680();
        func_060355c0(&r);
        func_06035514(160, 120);
        if (!cd)
            func_0601ad7c(mat.cur);
        func_060355c0(&r);
        /* move everything, unless the menu is open */
        if (!D_060c314c) {
            /* the player moves once for every screen refresh (60 a second) */
            func_0600be3c(x, dt);
            D_06074b74->f32 = (ent_t *)D_06074c80[0];
            if (tics > 8)
                tics = 8;
            n = tics;
            /* the rest of the world moves once for every two (30 a second) */
            while (tics > 1) {
                /* sky, monsters and objects, particles, screen colour, view height */
                func_06036034();
                func_06037530();
                func_0603e44c();
                func_06008d34();
                func_0600ad44();
                D_0605beb0--;
                if (D_06065888)
                    D_06065888--;
                if (D_06074bd8)
                    D_06074bd8--;
                /* the level is over, or this is the title screen: the camera flies along its path */
                if (D_06074a40.next && !D_0606587c) {
                    /* faded out: show the totals and jump to the next camera */
                    if (D_06074a08 && D_06074b64 == 3 && !respawn && !cd && !D_06074ca4) {
                        D_06074b60 = 1;
                        if (D_0605bc28) {
                            D_06074ca8 = 1;
                            D_06074b44 = 1;
                            D_060c3130[0] = 2;
                        }
                        D_06074bc4 = 240;
                        if (D_06074a08) {
                            func_0602a684(D_06074a08, D_060c2620);
                            D_06074a08 = D_06074a08->f28;
                            func_0602a684(D_06074a08, D_060b1540);
                        }
                        fade_in(12, 1);
                    }
                    /* change to another camera after 8 seconds */
                    if (D_06074bc0 > 1 && D_06074b64 == 0) {
                        if (D_06074bc4)
                            D_06074bc4--;
                        else
                            func_060090c8(12, 1);
                    }
                    /* title screen */
                    if (!D_0605bc28) {
                        int k;

                        if (!D_06074bd8 && D_06074b64 == 0 && !cd) {
                            func_06009d00("Press \"START\" to begin");
                            D_06074bd8 = 180;
                        }
                        /* a full circle done? then the pictures come next */
                        k = *(short *)&D_06074a08->info->f76;
                        if (k <= 0)
                            k += 360;
                        if (cd)
                            D_06074a08->info->f76 = func_06013018(0x1640000);
                        switch (k) {
                        case 357 ... 359:
                            respawn = 1;
                            func_060090c8(10, respawn);
                            break;
                        }
                    }
                /* playing: run the level clock */
                } else if (D_06074b64 == 0) {
                    if (!D_06074bd4) {
                        D_06074bd4 = 30;
                        if (++D_06074bcc == 60) {
                            D_06074bcc = 0;
                            D_06074a04++;
                        }
                    }
                    D_06074bd4--;
                }
                /* story text: one more letter every 5 steps */
                if (D_0605bf38) {
                    D_0605bf38--;
                    if (D_0605bc30)
                        D_06065888 = 60;
                    if (!D_0605bf38) {
                        if (D_06074b48 < D_060748a0) {
                            D_06074b80[D_06074b48] = D_0605bc70[D_06074b50][D_06074b54][D_06074b48];
                            D_06074b48++;
                            D_06074b80[D_06074b48] = 0;
                        } else {
                            D_06074b54++;
                            if (D_06074b54 < D_0605bc5c[D_06074b50]) {
                                D_060748a0 = func_06044028(D_0605bc70[D_06074b50][D_06074b54]);
                                D_06074b48 = 0;
                                D_06074b80[0] = 0;
                            }
                        }
                        if (D_06074b54 < D_0605bc5c[D_06074b50])
                            D_0605bf38 = 5;
                    }
                }
                /* water, slime and lava */
                func_0600d2d8();
                /* health above 100 drops by 1 every second */
                if (D_06074a40.hp > 100) {
                    if (D_0605beb4)
                        D_0605beb4--;
                    else {
                        D_06074a40.hp--;
                        D_06074be0.hp = D_06074a40.hp;
                        D_0605beb4 = 30;
                    }
                }
                /* power-ups run for a set time and warn during the last 3 seconds: a message,
                   then a sound and a flash of colour every second */
                if (!D_06065830) {
                    /* Ring of Shadows (invisible) */
                    if (D_06074a24) {
                        int k, m, a, b;

                        D_06074a24--;
                        if (D_06074a24 <= 89) {
                            if (D_06074b40 <= 0) {
                                if (D_06074b40 == -1)
                                    func_06009d00("Ring of Shadows magic is fading");
                                shift(D_0605bddc, -32, -32, -32);
                                func_0601df28(0, D_060b0a40[1] + 10);
                                D_06074b40 = 30;
                            } else
                                D_06074b40--;
                            if (!D_06074a24) {
                                if (D_0605bdcc) {
                                    D_0605bdcc = 0;
                                    shift(D_0605bdf4, -48, -48, -48);
                                }
                                D_06074a24 = 0;
                                D_06074b40 = -1;
                            }
                        }
                        /* just started: a short flash of colour */
                        k = 900 - D_06074a24;
                        if (k > 16 && k < 36)
                            func_06041518(4, (unsigned char)(k - 16));
                        if (k <= 31) {
                            m = 16 - abs(k - 16);
                            a = m << 4;
                            if (a > 255)
                                a = 255;
                            b = m << 5;
                            if (b > 255)
                                b = 255;
                            func_06040054(1, 4, a, a, b);
                        }
                        if (D_06074a24 <= 19)
                            func_06041518(4, (unsigned char)D_06074a24);
                    }
                    /* Quad Damage */
                    if (D_06074c50) {
                        D_06074c50--;
                        if (D_06074c50 <= 89) {
                            if (D_06074bc8 <= 0) {
                                if (D_06074bc8 == -1)
                                    func_06009d00("Quad Damage is wearing off");
                                shift(D_0605bddc, 0, 0, -48);
                                func_0601df28(0, D_060b0a40[1] + 17);
                                D_06074bc8 = 30;
                            } else
                                D_06074bc8--;
                            if (!D_06074c50)
                                func_0600a918();
                        }
                    }
                    /* Biosuit (breathe under water) */
                    if (D_06074b70) {
                        D_06074b70--;
                        D_0605bdc8 = 360;
                        if (D_06074b70 <= 89) {
                            if (D_06074cac <= 0) {
                                if (D_06074cac == -1)
                                    func_06009d00("Air supply in Biosuit expiring");
                                shift(D_0605bddc, 0, -48, 0);
                                func_0601df28(0, D_060b0a40[1] + 15);
                                D_06074cac = 30;
                            } else
                                D_06074cac--;
                            if (!D_06074b70) {
                                if (D_0605bdd4) {
                                    D_0605bdd4 = 0;
                                    shift(D_0605bdf4, 16, -64, 16);
                                }
                                D_06074b70 = 0;
                                D_06074cac = -1;
                            }
                        }
                    }
                    /* Pentagram of Protection (cannot be hurt) */
                    if (D_06074c60) {
                        D_06074c60--;
                        if (D_06074c60 <= 89) {
                            if (D_06074b6c <= 0) {
                                if (D_06074b6c == -1)
                                    func_06009d00("Protection is almost burned out");
                                shift(D_0605bddc, -48, 0, 0);
                                func_0601df28(0, D_060b0a40[1] + 12);
                                D_06074b6c = 30;
                            } else
                                D_06074b6c--;
                            if (!D_06074c60) {
                                if (D_0605bdd0) {
                                    D_0605bdd0 = 0;
                                    shift(D_0605bdf4, -64, 16, 16);
                                }
                                D_06074c60 = 0;
                                D_06074b6c = -1;
                            }
                        }
                    }
                }
                tics -= 2;
            }
        }
        /* count down the time allowed between the buttons of a cheat code */
        {
            int i = D_06057388;

            while (i--)
                if (D_0605bc4c)
                    D_0605bc4c--;
        }
        /* wait for the second processor to finish its walls */
        if (!cd)
            func_0601b484();
        /* moving textures and ripples on water */
        while (n > 1) {
            func_060166a4();
            func_06018144();
            n -= 2;
        }
        /* moving doors and lifts, then the queued changes */
        func_06014f00();
        func_0602a6a4();
        func_0603e188();
        /* on top of the world: map, weapon, messages, status bar */
        if (D_06074a28)
            func_060159e0(D_06074b74->pos.x, D_06074b74->pos.z, D_06074b74->pos.y, D_06074c80[0], D_06074b74->sect);
        if (!D_060c314c)
            func_06034238(dt, D_06074a24);
        func_0604c0b8(&mat);
        func_06009dc0(dt);
        func_0600cd3c();
        if (D_0605bc50)
            func_060121a4(90, D_06063d64 - 8, 1, "Paulmode");
        D_0605738c;
        mod_cross();
        func_06016844(ta, tb);
        /* something asked to end the level at once */
        if (D_06065880 || D_06065884) {
            func_06035cb8();
            func_0604bfc4();
            func_0603de80();
            return D_06065884 ? D_06065884 : 3;
        }
        /* A, B, C and Start together: back to the title screen */
        if (!(D_06074856 & 0x400) && !(D_06074856 & 0x100) && !(D_06074856 & 0x200) && !(D_06074856 & 0x800)) {
        quit:
            return 1;
        }
        /* the pause menu; its answer is acted on after a fade to black */
        if (D_06074b64 == 0 && D_060c314c) {
            int k = func_0602dfcc();

            D_06074ca4 = k;
            if (k) {
                /* case 100 and up: a saved game was loaded */
                switch (k) {
                case 1: case 2: case 5:
                    break;
                case 3:
                    D_06074a40.next = 0;
                    break;
                case 100 ... 199:
                    D_0606587c = 1;
                    break;
                case 6:
                    D_06074ca4 = 0;
                    D_0606587c = 1;
                    D_06074a0c = 1;
                    break;
                }
                func_0600cfd0();
                func_060090c8(4, 1);
            }
        } else if (D_06074ca8)
            func_0600e4b4();
        if (D_06074ca4 && D_06074b64 == 3)
            return D_06074ca4;
        /* Start opens or closes the menu; so does pulling the control pad out */
        if (D_06074b64 == 0) {
            if (D_06074854)
                nopad = 20;
            else if (nopad)
                nopad = (signed char)(nopad - 1);
            if (nopad) {
                if (PRESSED(0x800) && !cd && !D_0605bc34 && !D_0605bc30)
                    pause = 1;
            } else if (!D_060c314c && level)
                pause = 1;
        }
        if (pause) {
            func_0602d630(D_060c314c == 0);
            pause = 0;
            if (D_060c314c)
                D_06074ab0[0] = 0;
        }
        D_0605bc2c = D_06074856;
        func_0603d3dc(dt);
        /* send the drawing list to the hardware, then wait for the screen */
        func_06035cb8();
        func_0604bfc4();
        D_0605738c;
        (*D_06000344)(-1, 0x2800);
        /* lim = screen refreshes to spend on each picture, 0 to 2 (MOD: was 1 to 2), so the speed stays even.
           Ten quick pictures in a row lower it; one slow picture raises it again.
           (-1, 0x2800) and (0xffffd7ff, 0) hold back and let through two hardware interrupts:
           "drawing finished" and "memory copy finished". */
        if ((unsigned)D_06057388 < (unsigned)lim) {
            slow++;
            if (slow > 10) {
                lim = D_06057388;
                slow = 0;
            }
        } else
            slow = 0;
        (*D_06000344)(0xffffd7ff, 0);
        while ((unsigned)D_06057388 < (unsigned)lim)
            ;
        /* waits for one more refresh, then shows the picture; so with lim at 0, up to 60 a second */
        func_0603de80();
        (*D_06000344)(-1, 0x2800);
        if ((unsigned)(D_06057388 - 1) > (unsigned)lim) {
            lim = D_06057388 - 1;
            if ((unsigned)lim > 2)
                lim = 2;
            slow = 0;
        }
        /* dt = how long that picture took; x = where the button records are up to */
        tics += D_06057388;
        dt = D_06057388;
        x = D_0607484c;
        D_06057388 = 0;
        (*D_06000344)(0xffffd7ff, 0);
        /* move the sky to match the view that is now on the screen */
        func_06036058(yaw, pitch);
        func_0604131c(1, 0, 1, 0xfffffff, (unsigned short)(D_060a0180 + 160), (unsigned short)(D_060847c0 + 120), (unsigned short)(D_06085778 + 160), (unsigned short)(D_060a1138 + 120));
        mod_view();
        yaw = D_06074c80[0];
        pitch = D_06074c80[1];
        func_0603616c(1);
        if (!D_060c314c) {
            /* dead: "Press A to continue", fade out, and try the level again */
            if (D_06065830 && !D_06065888) {
                if (!D_06074bd8) {
                    func_06009d00(D_0605bf3c[0]);
                    D_06074bd8 = 180;
                }
                if (D_06074b64 == 0 && !(D_06074856 & 0x400))
                    func_060090c8(4, 1);
                else if (D_06074b64 == 3)
                    return 2;
            }
            /* the level is over: hold the player still, watch the camera */
            if (D_06074a40.next) {
                D_06074b74->vel.x = 0;
                D_06074b74->vel.y = 0;
                D_06074b74->vel.z = 0;
                idle(1);
                func_06016de0();
                if (D_06074b60 && D_06074a08)
                    look(D_06074a08);
                /* A pressed: show the story text if there is one, else go on */
                if (D_0605bc28 && !D_06065888 && ((D_06074b64 == 0 && !(D_06074856 & 0x400)) || D_0605bc28 == 1 || !D_06074a08)) {
                    if (D_06074b3c) {
                        D_06065888 = 30;
                        D_06074b50 = D_06074b3c - 1;
                        D_06074b3c = 0;
                        D_06074b58 = 1;
                        D_06074b54 = 0;
                        D_060748a0 = func_06044028(D_0605bc70[D_06074b50][D_06074b54]);
                        D_06074b80[0] = 0;
                        D_06074b48 = 0;
                        D_0605bf38 = 5;
                        /* centre each line of the story */
                        {
                            int i;

                            for (i = 0; i < D_0605bc5c[D_06074b50]; i++)
                                D_060748b0[D_06074b50][i] = -func_0601259c(1, D_0605bc70[D_06074b50][i]) / 2;
                        }
                    } else {
                        D_0606587c = 1;
                        if (D_06074b64 == 0)
                            func_060090c8(4, 1);
                    }
                /* C: change to the next camera now */
                } else if (!(D_06074856 & 0x200))
                    D_06074bc4 = 0;
                if (D_0606587c && D_06074b64 == 3) {
                    func_0603616c(0);
                    return D_06074a40.next;
                }
            }
        }
        zero = 1;
        if (D_060748a4)
            return D_060748a4;
    }
    }
    }
}

__asm__("\t.org 8620");
