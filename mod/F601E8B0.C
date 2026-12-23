/* MOD: mouse look, third part: left and right step sideways.
 *
 * This file takes the place of func_0601e8b0, which nothing in the game calls (276 bytes of room).
 * mod_pads in F603ED88.C calls it once a frame while a mouse is connected.
 */
extern unsigned short D_06061be0[];     /* the pad button of each action */
extern unsigned char D_06061bf0[];      /* 6 and 7: step left and right */
extern int D_06074a28;                  /* on: button 2 held with left or right does something else */

#define BUTTON(action) D_06061be0[D_06061bf0[action]]
#define LEFT 0x4000
#define RIGHT 0x8000

/* swap left and right with the side step buttons; a button is 0 while pressed. 'now' is only read
   by the player's movement, so the menus are not affected */
void mod_keys(volatile unsigned short *now)
{
    int pad = *now, keep, l = BUTTON(6), r = BUTTON(7);

    if (D_06074a28 && !(BUTTON(2) & pad))
        return;
    keep = pad | LEFT | RIGHT | l | r;
    if (!(pad & LEFT))
        keep &= ~l;
    if (!(pad & RIGHT))
        keep &= ~r;
    if (!(pad & l))
        keep &= ~LEFT;
    if (!(pad & r))
        keep &= ~RIGHT;
    *now = keep;
}

__asm__("\t.org 276");
