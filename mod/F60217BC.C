/* MOD: mouse look, second part.
 *
 * This file takes the place of func_060217bc, which nothing in the game calls (288 bytes of room).
 * F600BE3C.C calls mod_walk and mod_swim from here instead of func_0600ae48 and func_0600b940, and
 * F600EE94.C, the main loop, calls mod_view instead of func_06016cb4 right before it draws.
 */

/* settings: angle per step of the mouse, 0x10000 = one degree */
#define TURN 0x2400             /* left and right */
#define LOOK 0x2000             /* up and down; make it negative to swap them */

extern int D_06074c80[];                /* where the player looks: 0 around, 1 up and down */
extern volatile int D_0605bedc;         /* the game's own look button: 3 = look straight ahead again */
extern volatile char D_0605bec0;        /* 1 = the view follows the slope of the floor */
extern volatile int mod_x, mod_y, mod_idle;     /* from F603ED88.C */
extern volatile int mod_ok;             /* the player was in control during the last picture */
extern void func_06016cb4(), func_0600ae48(), func_0600b940();

/* turn the view by the mouse movement since the last picture */
void mod_view(void)
{
    int x, y, a;

    func_06016cb4();
    if (!mod_ok)
        return;
    mod_ok = 0;
    x = mod_x;
    y = mod_y;
    mod_x = 0;
    mod_y = 0;
    mod_idle = 0;
    if (x == 0 && y == 0)
        return;
    D_0605bec0 = 0;             /* don't level the view by itself */
    D_0605bedc = 0;
    a = D_06074c80[0] - x * TURN;
    if (a > 0xb40000)
        a -= 0x1680000;
    if (a < -0xb40000)
        a += 0x1680000;
    D_06074c80[0] = a;
    a = D_06074c80[1] + y * LOOK;
    if (a > 0x5a0000)
        a = 0x5a0000;
    if (a < -0x5a0000)
        a = -0x5a0000;
    D_06074c80[1] = a;
}

void mod_walk(unsigned short pad, unsigned short changed)
{
    mod_ok = 1;
    func_0600ae48(pad, changed);
}

void mod_swim(unsigned short pad, unsigned short changed)
{
    mod_ok = 1;
    func_0600b940(pad, changed);
}

__asm__("\t.org 288");
