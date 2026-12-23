#include "ENT.H"
#include "PAD.H"
typedef struct { int type, value; char *text; } item_t;
typedef struct {
    int flags;
    short pad[6];
    int hp, armour, f24;
    int items;
    int ammo[8];
    char f64[11];
    char done[35];
    char level;
} game_t;
extern game_t D_06074a40;
extern item_t *D_060647a8[];
extern int D_060647e4, D_060647e8, D_060647ec, D_060647f0, D_06064260;
extern int D_060c3130[], D_06064794[], D_060647d0[], D_0606464c[];
extern int D_060c314c, D_060c3150, D_060c3144, D_060c35e0;
extern int D_0605becc, D_0605bc50, D_0605bc58, D_06074a28, D_0605bc30, D_06063d90, D_06074cb4, D_06074ca8;
extern volatile int D_06057394;
extern int D_0605bc2c;
extern volatile unsigned short D_06074856;
extern int D_06032498[];
extern volatile char D_0607489a;
extern char D_06074a37, D_06074b33;
extern unsigned char D_06074a8a;
extern unsigned short D_06061be0[8];
extern char D_06061bf0[8];
extern char D_060c31f0[];
extern info_t *D_06074b74;
extern short D_060b0a40[];
extern short D_060647f4[];
extern int D_060647a8_14[];
__asm__(".set _D_060647a8_14,0x060647bc");
extern char *D_06064804[], *D_06064824, *D_060646a4, *D_06064714[];
extern int func_0602d7a4(), func_0601312c(), func_06043f2c(), func_06043fd4(), func_0601259c();
extern int func_060317d4(), func_06031ab0(), func_06031a6c(), func_06031aa0();
extern void func_06016de0(), func_0602d1bc(), func_060091c0(), func_060344f0(), func_0600d0e0(), func_0601df28();
extern void func_0602d470(), func_06031b08(), func_0602d5bc(), func_0601d54c(), func_0601d58c(), func_0602db08();
extern void func_060121a4(), func_0603d618();
extern void func_060357c8(short, short, short *, int);
extern char D_0602dce0[], D_0602dcf8[], D_0602dd10[], D_0602dd20[], D_0602dd30[], D_0602dd44[], D_0602dd50[], D_0602dd60[], D_0602dd68[];
extern char D_0602dd70[], D_0602dd8c[], D_0602dda4[], D_0602ddbc[], D_0602ddd4[], D_0602ddec[], D_0602de04[], D_0602de18[], D_0602de34[];
extern char D_0602de50[], D_0602de60[], D_0602de70[], D_0602de90[], D_0602deb0[], D_0602dec0[], D_0602ded4[], D_0602dee8[], D_0602defc[];
extern char D_0602df0c[], D_0602df38[], D_0602df70[], D_0602df88[], D_0602df90[], D_0602dfbc[], D_0602dfc0[], D_0602dfc4[], D_0602dfc8[];

/* was button b pressed since the last picture? (buttons read 0 while down) */
#define PRESSED(b) (!(D_06074856 & (b)) && (D_0605bc2c & (b)))
/* the console's own settings chip: busy flag, registers, and its four saved bytes
   with the stereo bit put in */
#define SF (*(volatile unsigned char *)0x20100063)
#define IREG(n) (*(volatile unsigned char *)(0x20100001 + (n) * 2))
#define SMEM ((unsigned)(D_06074cb4 & ~0x200) | (D_060647a8[3][4].value ? 0 : 0x200))

static __inline__ void poke(volatile unsigned char *p, unsigned char v)
{
    *p = v;
}

/* may line v of page "item" be chosen now? "Save" only between levels, "load" only if there is a save */
static __inline__ int allowed(int item, int v)
{
    if (item == 4 && v == 2)
        return 0;
    if (item == 0 && v == 2 && D_06074ca8 == 0)
        return 0;
    if (item == 0) {
        if (func_06031a6c() == 0 && v == 1)
            return 0;
        if (func_06031aa0() == 0 && v == 2)
            return 0;
    }
    if (item == 0 && v == 4) {
        if (D_06074ca8 == 0)
            return 0;
        if (!(D_06074a40.items & 1))
            return 0;
    }
    return 1;
}

/* close the menu and put every page back in order */
static __inline__ void reset(void)
{
    int i;

    D_060c314c = 0;
    D_060647e4 = 0;
    D_060c3150 = 0;
    D_060c3144 = D_06057394 + 6;
    D_060c35e0 = D_06057394 + 15;
    for (i = 0; i < 5; i++) {
        if (D_060c3130[i] < 0)
            D_060c3130[i] = 0;
        if (D_060c3130[i] > D_06064794[i])
            D_060c3130[i] = D_06064794[i];
    }
}

/* ask the player a yes/no question; ask(0) takes it away */
static __inline__ void ask(char *msg)
{
    if (msg) {
        if (!D_060647ec) {
            D_060647ec = 1;
            D_060647f0 = 1;
            func_06043f2c(D_060c31f0, msg);
        }
    } else {
        D_060647ec = 0;
        D_060c31f0[0] = 0;
    }
}

/* turn a setting on or off; returns the new state */
static __inline__ int toggle(int bit)
{
    if (bit == 0)
        return -1;
    if (D_06074a40.items & bit)
        D_06074a40.items &= ~bit;
    else
        D_06074a40.items |= bit;
    return D_06074a40.items & bit;
}

/* load saved game i; returns what the level loop must do (0 = that slot is empty) */
static __inline__ int load(int i)
{
    if (func_060317d4(i)) {
        func_06031ab0(i);
        return D_06074a8a;
    }
    return 0;
}

/* save the game in slot i, with the secrets found in this level */
static __inline__ void save(int i)
{
    D_06074a40.done[D_06074a40.level] = ((D_06074a37 & 15) << 4) | (D_06074b33 & 15);
    func_06031b08(i);
    func_0602d470();
}

/* One picture of the pause menu: cheats, then buttons, then drawing.
   D_060647e4 is the page: 0 = main, 1 = load, 2 = save, 3 = options, 4 = buttons.
   D_060c3130 holds the chosen line of each page. D_060647ec = a yes/no question is up,
   D_060647f0 = its answer.
   Returns what the game must do next (see func_0600ef5c), or 0 to stay in the menu. */
int func_0602dfcc(void)
{
    char c[2], num[4];
    int i, has, result, cur, type, act, col, y;
    char *text;

    c[0] = 0;
    c[1] = 0;
    result = 0;
    cur = func_0602d7a4(0);
    type = D_060647a8[D_060647e4][cur].type;
    func_06016de0();
    act = 0;
    func_0602d1bc();
    /* Cheats. func_0602d1bc watches for the secret button presses and puts a number in
       D_06064260. They work on the options page, and the chosen line decides which set is used. */
    if (D_06064260) {
        if (D_060647e4 == 3) {
            switch (cur) {
            /* line "Customize controls" */
            case 0:
                switch (D_06064260) {
                /* Jevons-Control: another way to steer, only with an analog pad */
                case 1:
                    D_0605becc = !D_0605becc;
                    if (!D_0607489a)
                        D_0605becc = 0;
                    if (D_0605becc)
                        func_060091c0(D_0602dce0);
                    else
                        func_060091c0(D_0602dcf8);
                    break;
                /* Paul Mode: nothing hurts the player; writes "Paulmode" on the screen */
                case 2:
                    D_0605bc50 = !D_0605bc50;
                    if (D_0605bc50)
                        func_060091c0(D_0602dd10);
                    else
                        func_060091c0(D_0602dd20);
                    break;
                /* all weapons, both keys, full ammo */
                case 3:
                    D_0605bc58 |= 3;
                    D_06074a40.flags |= 0xfc00;
                    {
                        int i;

                        for (i = 0; i < 8; i++)
                            D_06074a40.ammo[i] = D_06032498[i];
                    }
                    func_060344f0(6);
                    func_060091c0(D_0602dd30);
                    break;
                /* full health */
                case 4:
                    D_06074a40.hp = 100;
                    func_060091c0(D_0602dd44);
                    break;
                /* all four runes, but only when standing in one place in level 8 */
                case 5:
                    if (D_06074a40.level == 8 && D_06074b74->sect == 9) {
                        D_06074a40.flags |= 0xf0000;
                        func_060091c0(D_0602dd50);
                    }
                    break;
                /* see the map */
                case 6:
                    if ((D_06074a28 = !D_06074a28))
                        func_060091c0(D_0602dd60);
                    else
                        func_060091c0(D_0602dd68);
                    break;
                }
                break;
            /* line "Reset to Defaults" */
            case 1:
                switch (D_06064260) {
                /* choose a level: needs all four runes, or standing in one of two places */
                case 1:
                    if ((D_06074a40.flags & 0xf0000) == 0xf0000 || (D_06074a40.level == 1 && D_06074b74->sect == 26) ||
                        (D_06074a40.level == 32 && D_06074b74->sect == 26))
                        result = 5;
                    break;
                /* start the level again */
                case 2:
                    result = 2;
                    break;
                }
                break;
            /* line "Music Volume": how hard the game is (normal, easy, hard) */
            case 2:
                switch (D_06064260) {
                case 1:
                    D_06074a40.items &= ~12;
                    func_060091c0(D_0602dd70);
                    break;
                case 2:
                    D_06074a40.items = (D_06074a40.items & ~12) | 4;
                    func_060091c0(D_0602dd8c);
                    break;
                case 3:
                    D_06074a40.items = (D_06074a40.items & ~12) | 8;
                    func_060091c0(D_0602dda4);
                    break;
                }
                break;
            /* line "Stereo": hidden ways out, each only in one place in one level */
            case 4:
                switch (D_06064260) {
                case 1:
                {
                    int k = D_06074a40.level;

                    if (k == 3 && (D_06074b74->sect == 87 || D_06074b74->sect == 114)) {
                        D_0605bc30 = 1;
                        func_0600d0e0(k);
                    }
                }
                    break;
                case 2:
                    if (D_06074a40.level == 6 && D_06074b74->sect == 475) {
                        D_0605bc30 = 1;
                        func_0600d0e0(33);
                    } else if (D_06074a40.level == 7 && D_06074b74->sect == 54)
                        func_060091c0(D_0602ddbc);
                    break;
                case 3:
                    if ((D_06074a40.level == 22 && D_06074b74->sect == 305) || (D_06074a40.level == 21 && D_06074b74->sect == 266)) {
                        func_060091c0(D_0602ddd4);
                        func_0600d0e0(34);
                    }
                    break;
                /* rain */
                case 5:
                    if (toggle(0x100))
                        func_060091c0(D_0602ddec);
                    else
                        func_060091c0(D_0602de04);
                    break;
                /* "the good stuff": another loading picture (+TELE.PIC) for the first level of each episode */
                case 20:
                    if (D_06074a40.items & 0x400) {
                        func_060091c0(D_0602de18);
                        D_06074a40.items &= ~0x400;
                    } else {
                        func_060091c0(D_0602de34);
                        D_06074a40.items |= 0x400;
                    }
                    break;
                }
                break;
            /* line "Lookspring" */
            case 6:
                switch (D_06064260) {
                /* Zero-G: swim through the air */
                case 1:
                    if (toggle(16))
                        func_060091c0(D_0602de50);
                    else
                        func_060091c0(D_0602de60);
                    break;
                }
                break;
            /* line "Auto targeting" */
            case 8:
                switch (D_06064260) {
                /* the player's weapons fire what monsters fire */
                case 1:
                    if (toggle(2))
                        func_060091c0(D_0602de70);
                    else
                        func_060091c0(D_0602de90);
                    break;
                /* nails leave a trail */
                case 2:
                    if (toggle(32))
                        func_060091c0(D_0602deb0);
                    else
                        func_060091c0(D_0602dec0);
                    break;
                /* cluster bombs */
                case 3:
                    if (toggle(128))
                        func_060091c0(D_0602ded4);
                    else
                        func_060091c0(D_0602dee8);
                    break;
                case 25:
                    func_060091c0(D_0602defc);
                    break;
                }
                break;
            }
        }
        D_06064260 = 0;
    }
    /* the moving marker next to the chosen line, and the blinking arrow */
    while ((unsigned)D_060c3144 <= (unsigned)D_06057394) {
        D_060c3144 += 6;
        if (++D_060c3150 > 5)
            D_060c3150 = 0;
    }
    while ((unsigned)D_060c35e0 <= (unsigned)D_06057394) {
        D_060c35e0 += 15;
        D_060647e8 = !D_060647e8;
    }
    /* down and up: move to another line */
    if (!D_060647ec && PRESSED(0x2000)) {
        func_0601df28(0, D_060b0a40[4]);
        D_060647e8 = 1;
        func_0602d7a4(1);
    } else if (!D_060647ec && PRESSED(0x1000)) {
        func_0601df28(0, D_060b0a40[4]);
        D_060647e8 = 1;
        func_0602d7a4(-1);
    /* buttons page: the pressed button and the one on the chosen line change places */
    } else if (D_060647e4 == 4 && (~D_06074856 & D_0605bc2c & 0x7f8)) {
        int i, j;

        for (i = 0; i < 8; i++)
            if ((~D_06074856 & D_0605bc2c & 0x7f8) == D_06061be0[i])
                break;
        if (i <= 7) {
            for (j = 0; j < 8; j++)
                if (D_06061bf0[j] == i)
                    break;
            if (j <= 7) {
                int t = D_06061bf0[j];

                D_06061bf0[j] = D_06061bf0[cur];
                D_06061bf0[cur] = t;
                act = 1;
            }
        }
    /* B: take the question away, or go back a page */
    } else if (PRESSED(0x100)) {
        if (D_060647e4 || D_060647ec)
            func_0601df28(0, D_060b0a40[4] + 1);
        if (D_060647ec)
            ask(0);
        else {
            switch (D_060647e4) {
            case 0:
                break;
            case 1: case 2: case 3:
                D_060647e4 = 0;
                break;
            case 4:
                D_060647e4 = 3;
                break;
            }
        }
    /* A or C: choose this line */
    } else if (PRESSED(0x200) || PRESSED(0x400)) {
        act = 1;
        switch (D_060647e4) {
        case 0:
            switch (cur) {
            /* new game */
            case 0:
                if (D_06074a40.level == 0 || D_060647ec) {
                    if (D_06074a40.level == 0 || D_060647f0) {
                        reset();
                        result = 3;
                    }
                    ask(0);
                } else
                    ask(D_0602df0c);
                break;
            /* load */
            case 1:
                D_060647e4 = 1;
                func_0602d470();
                break;
            /* save */
            case 2:
                D_060647e4 = 2;
                func_0602d470();
                break;
            /* options */
            case 3:
                D_060647e4 = 3;
                break;
            /* the hidden film; only offered between levels to players who have unlocked it */
            case 4:
                if (D_060647ec) {
                    if (D_060647f0)
                        result = 6;
                    ask(0);
                } else
                    ask(D_0602df38);
                break;
            /* quit; asks one of eight rude questions */
            case 5:
                if (D_060647ec) {
                    if (D_060647f0) {
                        reset();
                        result = 1;
                    }
                    ask(0);
                } else
                    ask(D_06064804[func_0601312c() & 7]);
                break;
            default:
                act = 0;
                break;
            }
            break;
        /* load page */
        case 1:
            result = load(cur);
            break;
        /* save page: ask first if the slot is used */
        case 2:
            if (!func_060317d4(cur) || D_060647ec) {
                if (!func_060317d4(cur) || D_060647f0)
                    save(cur);
                ask(0);
            } else
                ask(D_0602df70);
            break;
        /* options page: type 2 is an on/off line */
        case 3:
            if (D_060647a8[D_060647e4][cur].type == 2) {
                D_060647a8[D_060647e4][cur].value = !D_060647a8[D_060647e4][cur].value;
                if (D_060647e4 == 3) {
                    switch (cur) {
                    /* stereo: also store it in the console's settings (command 23) */
                    case 4:
                        while (SF & 1)
                            ;
                        SF = 1;
                        {
 volatile unsigned char *p = (volatile unsigned char *)0x20100001;

 do {
 *p = SMEM >> 24;
 } while (0);
}
                        {
 volatile unsigned char *p = (volatile unsigned char *)0x20100003;

 do {
 *p = SMEM >> 16;
 } while (0);
}
                        {
 volatile unsigned char *p = (volatile unsigned char *)0x20100005;

 do {
 *p = SMEM >> 8;
 } while (0);
}
                        {
 volatile unsigned char *p = (volatile unsigned char *)0x20100007;

 do {
 *p = SMEM;
 } while (0);
}
                        IREG(15) = 23;
                        while (SF & 1)
                            ;
                        break;
                    /* auto targeting */
                    case 8:
                        D_06063d90 = D_060647a8[D_060647e4][cur].value;
                        break;
                    }
                }
            } else {
                switch (cur) {
                /* to the buttons page */
                case 0:
                    D_060647e4 = 4;
                    break;
                /* back to the normal settings */
                case 1:
                    func_0602d5bc();
                    break;
                default:
                    act = 0;
                    break;
                }
            }
            break;
        default:
            act = 0;
            break;
        }
    /* left and right: move a volume slider, or change yes to no */
    } else if (PRESSED(0x4000) || PRESSED(0x8000)) {
        act = 0;
        if (D_060647a8[D_060647e4][cur].type == 3) {
            int d = -1;

            if (PRESSED(0x8000))
                d = 1;
            if (D_060647e4 == 3) {
                switch (cur) {
                case 2: case 3:
                    D_060647a8[D_060647e4][cur].value += d;
                    if (D_060647a8[D_060647e4][cur].value > 7)
                        D_060647a8[D_060647e4][cur].value = 7;
                    else if (D_060647a8[D_060647e4][cur].value < 0)
                        D_060647a8[D_060647e4][cur].value = 0;
                    else {
                        if (cur == 2)
                            func_0601d54c(D_060647a8[D_060647e4][cur].value);
                        else
                            func_0601d58c(D_060647a8[D_060647e4][cur].value);
                        act = 1;
                    }
                    break;
                }
            }
        } else if (D_060647ec) {
            D_060647f0 = !D_060647f0;
            func_0601df28(0, D_060b0a40[4] + 2);
        }
    }
    /* a sound for a choice that did something */
    if (act)
        func_0601df28(0, D_060b0a40[4] + D_0606464c[type]);

    /* from here on: draw. First the dark box, then the title of the page */
    func_060357c8(235, 0x8465, D_060647f4, 0);
    switch (D_060647e4) {
    case 1: case 2:
        col = 1;
        break;
    case 4:
        col = 2;
        break;
    default:
        col = 0;
        break;
    }
    /* the word at the top of the main and options pages */
    if (!col) {
        c[0] = 133;
        func_0603d618(-144, -112, c, 0, 64);
    }
    c[0] = D_060647a8_14[D_060647e4] + 48;
    func_0603d618(D_060647d0[D_060647e4] - 160, -112, c, 0, 64);
    /* headings of the save and buttons pages */
    y = -83;
    switch (col) {
    case 1:
        func_060121a4(34, y, col, D_0602df88);
        func_060121a4(88, y, col, D_0602df90);
        y = -67;
        break;
    case 2:
        text = D_06064824;
        func_060121a4(-func_0601259c(1, text) >> 1, y, 1, text);
        y = -67;
        break;
    }
    /* the lines, one by one */
    for (i = 0; i < D_06064794[D_060647e4] + 1; i++) {
        if (!allowed(D_060647e4, i))
            continue;
        text = D_060647a8[D_060647e4][i].text;
        has = text != 0;
        /* mark the chosen line */
        if (D_060c3130[D_060647e4] == i) {
            if (has) {
                if (D_060647e8) {
                    c[0] = 150;
                    switch (col) {
                    case 1:
                        func_0603d618(-156, y + 2, c, 0, 0);
                        break;
                    case 2:
                        func_0603d618(-20, y + 2, c, 0, 0);
                        break;
                    case 0:
                    default:
                        func_0603d618(44, y + 2, c, 0, 0);
                        break;
                    }
                }
            /* the main page has pictures for its lines, not text; its marker has six pictures */
            } else {
                c[0] = D_060c3150 + 151;
                func_0603d618(-105, y + 2, c, 0, has);
            }
        }
        if (has) {
            if (col) {
                func_060121a4(-144, y, 1, text);
                switch (col) {
                /* saved games: kills and secrets, found / total */
                case 1:
                    if (text != D_060646a4) {
                        short *s = (short *)D_060647a8[D_060647e4][i].value;

                        func_060121a4(48, y, col, D_0602dfbc);
                        func_060121a4(112, y, col, D_0602dfbc);
                        func_06043fd4(num, D_0602dfc0, s[5]);
                        func_060121a4(47 - func_0601259c(col, num), y, col, num);
                        func_06043fd4(num, D_0602dfc0, s[4]);
                        func_060121a4(79 - func_0601259c(col, num), y, col, num);
                        func_06043fd4(num, D_0602dfc0, s[7]);
                        func_060121a4(111 - func_0601259c(col, num), y, col, num);
                        func_06043fd4(num, D_0602dfc0, s[6]);
                        func_060121a4(143 - func_0601259c(col, num), y, col, num);
                    }
                    break;
                /* which button does this now */
                case 2:
                    func_060121a4(-8, y, 1, D_06064714[D_06061bf0[i]]);
                    break;
                }
            }
            else
                func_060121a4(34 - func_0601259c(2, text), y, 1, text);
        } else {
            c[0] = D_060647a8[D_060647e4][i].value + 48;
            func_0603d618(-84, y, c, 0, has);
        }
        /* on or off, or the volume slider */
        switch (D_060647a8[D_060647e4][i].type) {
        case 2:
            if (D_060647a8[D_060647e4][i].value)
                func_060121a4(63, y, 1, D_0602dfc4);
            else
                func_060121a4(63, y, 1, D_0602dfc8);
            break;
        case 3:
            c[0] = 148;
            func_0603d618(55, y, c, 0, 0);
            c[0] = 149;
            func_0603d618(D_060647a8[D_060647e4][i].value * 11 + 59, y, c, 0, 0);
            break;
        }
        if (has)
            y += 8;
        else
            y += 21;
    }
    func_0602db08();
    return result;
}
