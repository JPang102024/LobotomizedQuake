/* MOD: a small "+" in the middle of the view, like the PC version's crosshair.
 *
 * This file takes the place of func_0601f4f8, which nothing in the game calls (296 bytes of room).
 * F600EE94.C, the main loop, calls mod_cross instead of func_0601d96c after the status bar is drawn.
 */

/* settings */
#define SIZE 2                  /* dots on each side of the middle */
#define COLOUR 0xffff           /* white; 0x8000 | blue << 10 | green << 5 | red, each 0 to 31 */

extern int D_06065834;                  /* 1 while the player is in control */
extern int D_060c314c;                  /* 1 while a menu is open */
extern int D_06074a28;                  /* 1 while the map is shown */
extern void func_0601d96c(), func_06035af8(int, short, short *, int);

void mod_cross(void)
{
    short p[4];         /* a line from p[0], p[1] to p[2], p[3]; 0, 0 is the middle of the view */

    func_0601d96c();
    if (!D_06065834 || D_060c314c || D_06074a28)
        return;
    p[0] = -SIZE;
    p[1] = 0;
    p[2] = SIZE;
    p[3] = 0;
    func_06035af8(0xe8, COLOUR, p, 0);
    p[0] = 0;
    p[1] = -SIZE;
    p[2] = 0;
    p[3] = SIZE;
    func_06035af8(0xe8, COLOUR, p, 0);
}

__asm__("\t.org 296");
