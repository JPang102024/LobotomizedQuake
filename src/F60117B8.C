typedef struct { int flags, f4; short s8, s10, s12, s14; int hp, pad[12]; char c68, c69; short s70, s72; char c74, c75; char pad2[34]; char level, c111; } game_t;     /* 112 bytes */
typedef struct { char pad[8]; char a, b, c, d, e, f, g, h; } scr_t;     /* 16 bytes */
typedef struct { int id, pad; } pad_t;
extern game_t D_06074a40, D_06074be0;
extern char D_06065660[], D_060cf0f0[], D_06074cb1, D_0605beea[];
extern volatile unsigned char D_060ceca2;
extern int D_060cecb0[], D_060745d0[];
extern int D_06057380, D_06074a0c, D_0605bc30, D_06074cb4, D_0605bc28, D_06074c68, D_060ce550, D_0605bc50, D_0605bc34;
extern char D_06074aae;
extern void func_06011040(), func_06032150(), func_06015e74(), func_0603f444(), func_06042514(), func_0604bef4(), func_06013248(), func_0603fc5c(), func_06040248(), func_06040280(), func_0604073c(), func_06040950(), func_060409a8(), func_060075e4(), func_06012e4c(), func_0602f914(), func_060347f8(), func_06015fc0(), func_06034584(), func_0603495c(), func_0603ddc8(), func_0604bde8(), func_06035ed4(), func_06031ec4(), func_0602d5bc(), func_06031cdc(), func_0603db58(), func_0601d680(), func_06016de0(), func_06008f84(), func_06031c38(), func_0601143c(), func_06011168();
#define REG(n) (*(volatile unsigned short *)(0x25f80000 + (n)))

/* read and set the processor's status; used to allow all interrupts */
static __inline__ int getsr(void)
{
    int sr;

    __asm__ volatile ("stc sr,%0" : "=r" (sr));
    return sr;
}

static __inline__ void setsr(int sr)
{
    __asm__ volatile ("ldc %0,sr" : : "r" (sr));
}

/* the data of the first joypad, or 0 when none is there yet */
static __inline__ int *joypad(void)
{
    if (D_060ceca2)
        return D_060cecb0;
    return 0;
}

/* set up the background screens */
static __inline__ void screen(scr_t *s)
{
    func_0603fc5c(1);
    func_06040248(s);
    s->a = 1;
    s->b = 1;
    s->c = 3;
    s->d = 2;
    s->g = 1;
    func_06040280(s);
    func_0604073c(0xff00, 7);
    func_0604073c(4, 6);
    func_0604073c(2, 7);
    func_0604073c(256, 4);
    func_06040950(1, 1, 1);
    func_060409a8(D_0605beea);
}

/* The main program: start the machine, then run the title screen and levels for ever. */
void func_060117c8(void)
{
    int demo = 0, again = 0, mode, f, r, c, fl;
    int *p;
    scr_t s;
    game_t save;

    /* fade out what the console was showing, clear the memory, and go black */
    func_06011040();
    func_060441e0(D_06065660, 0, D_060cf0f0 - D_06065660);
    D_06074cb1 = 1;
    D_06057380 = 1;
    D_06074a0c = demo;
    D_0605bc30 = demo;
    REG(0x112) = 0;
    REG(0x114) = 0x101;
    REG(0x116) = 0x101;
    REG(0x118) = 0x101;
    /* interrupts, the disc, then the control pads */
    func_06032150();
    func_06015e74();
    setsr(getsr() & 0xffffff0f);
    func_0604a4a4(0, 6, 2, D_060745d0, demo);
    /* wait until there is a pad; it also tells the console's own settings */
    do {
        p = joypad();
    } while (!p);
    D_06074cb4 = p[1];
    func_0603f444();
    func_06042514(0, 1, 0);
    func_0604bef4(0x8000, 0, 0, 319, 239);
    func_06013248(0);
    screen(&s);
    func_060075e4();
    func_06012e4c();
    /* sounds, texts and pictures that always stay in memory */
    f = func_06015f54("+INITLOAD.DAT");
    func_0602f914(f);
    func_060347f8(f);
    func_06015fc0(f);
    func_06034584();
    func_0603495c(0x604, 8, 0x5f4, 240, 0x8000);
    func_0603ddc8(0xfffe);
    func_0604bde8(0, 1, 0);
    func_06011e20(1, 7);
    func_06035ed4();
    REG(0x114) = 0;
    REG(0x116) = 0;
    REG(0x118) = 0;
    /* picture on; find the saved games */
    func_06013248(1);
    func_06031ec4();
    D_0605bc28 = 0;
    mode = 0;
    func_0602d5bc();
/* start again from the title screen. After "choose a level" the player keeps everything */
menu:
    if (!again)
        func_06031cdc(&D_06074a40);
    again = 0;
    D_06074be0 = D_06074a40;
    D_06074be0.flags = D_06074a40.flags;
    D_06074be0.s72 = 0;
    D_06074be0.s70 = 0;
    D_06057380 = again;
    func_0603f444();
    func_06013248(0);
    func_06042514(0, 1, 0);
    screen(&s);
    func_0603db58();
    /* one level after the other. "mode" is the picture to show while the next one loads */
    while (1) {
        save = D_06074a40;
        if (D_0605bc28 == -1)
            break;
        D_06074aae = D_0605bc28;
        f = func_0602d05c(D_0605bc28);
        D_06074c68 = func_0602d080(D_0605bc28);
        /* load and play the level; r says why it ended (see func_0600ef5c) */
        r = func_0600ef5c(f, D_0605bc28, mode);
        D_060ce550 = 0;
        func_0601d680();
        func_06016de0();
        func_06035ed4();
        func_06008f84(0, 0, 0);
        switch (r) {
        /* done: go to the next level */
        case 100 ... 199:
            if (D_0605bc50 == 2)
                D_0605bc50 = 0;
            fl = D_06074a40.flags & 0xf0000;
            c = (unsigned char)D_06074a40.c74 - 100;
            D_06074a40.c74 -= 100;
            mode = func_0602d090();
            D_06074a40.c74 = 0;
            /* the last level of an episode: start with nothing again but the runes. With all four
               runes, go to the last level of the game */
            switch (D_06074aae) {
            case 8:
            case 14:
            case 20:
            case 27:
                func_06031c38(&D_06074a40);
                if ((fl & 0xf0000) == 0xf0000)
                    c = 32;
                break;
            }
            /* the hidden film was chosen in the menu */
            if (D_06074a0c) {
                func_0601143c();
                D_06074a0c = 0;
            }
            /* start with 50 to 100 health */
            D_06074a40.flags |= fl;
            if (D_06074a40.hp > 100)
                D_06074a40.hp = 100;
            if (D_06074a40.hp < 50)
                D_06074a40.hp = 50;
            D_06074aae = c;
            func_06012e4c();
            D_0605bc28 = D_06074aae;
            continue;
        /* choose a level */
        case 5:
            func_06011168();
            D_06074a40.c74 = D_0605bc28;
            mode = func_0602d090();
            D_06074a40.c74 = 0;
            again = 1;
            break;
        /* back to the title screen */
        case 1:
            D_0605bc28 = 0;
            if (D_0605bc34)
                D_06074aae = 55;
            D_06074a40.c74 = 0;
            mode = func_0602d090();
            if (D_0605bc34)
                D_06074aae = 0;
            break;
        /* dead: the same level again, with everything as it was at its start */
        case 2:
            D_06074a40.c74 = D_06074aae;
            mode = func_0602d090();
            D_06074a40.c74 = 0;
            D_06074a40 = save;
            D_06074be0 = D_06074a40;
            D_06074be0.s70 = 0;
            D_06074be0.s72 = 0;
            continue;
        /* new game */
        case 3:
            D_0605bc28 = 1;
            D_06074aae = 0;
            D_06074a40.c74 = 1;
            mode = func_0602d090();
            D_06074a40.c74 = 0;
            break;
        /* not used by the code we know: show another picture on the title screen */
        case 4:
            mode = demo ? 33 : 32;
            demo = !demo;
            D_0605bc28 = 0;
            break;
        case 200:
        case 201:
        default:
            continue;
        }
        break;
    }
    goto menu;
}

const char D_06011e14[12] = { 0xe9, 0xc9, 0, 0, 0xfa, 0xda, 0, 0, 0xed, 0xcd, 0, 0 };
