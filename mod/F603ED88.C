/* MOD: mouse look.
 *
 * This file takes the place of func_0603ed88, a spark effect that nothing in the game calls, so it
 * has room for 576 bytes. F6007588.C calls mod_pads from here instead of func_060072e8, which reads
 * the controllers 60 times a second. F60217BC.C then turns the view;
 * F601E8B0.C swaps turning and side steps.
 */

typedef struct { unsigned char c0, count; } port_t;
extern port_t * volatile D_06074850;    /* one for each of the two ports */
extern unsigned char *D_06074880;
extern volatile unsigned char D_0607484c;
extern volatile unsigned short D_06074860[], D_06074856, D_0607488e;
extern unsigned short D_06061be0[];     /* the pad button of each action */
extern unsigned char D_06061bf0[];      /* 0: fire, 1: jump */
extern void func_060072e8(void), mod_keys();

#define BUTTON(action) D_06061be0[D_06061bf0[action]]
extern volatile int mod_x, mod_y;       /* mouse movement not used yet */
extern volatile int mod_idle;           /* how many frames it has been waiting */

/* read the pads as before, then look for a mouse */
void mod_pads(void)
{
    unsigned char *p;
    int i, b, x, y, keep, found = 0;

    func_060072e8();
    if (++mod_idle > 8) {       /* paused or in a menu: forget old movement */
        mod_x = 0;
        mod_y = 0;
    }
    p = D_06074880;
    if (p == 0)
        return;
    for (i = D_06074850[0].count + D_06074850[1].count; i > 0; i--, p += 17) {
        b = p[0] & 0xf0;
        if ((b != 0xe0 && b != 0x20) || p[1] != 3)
            continue;
        b = p[2];
        x = p[3];
        y = p[4];
        if (b & 0x40)           /* moved further than it can say */
            x = b & 0x10 ? 0 : 255;
        if (b & 0x10)
            x -= 256;
        if (b & 0x80)
            y = b & 0x20 ? 0 : 255;
        if (b & 0x20)
            y -= 256;
        found = 1;
        mod_x += x;
        mod_y += y;
        keep = 0xffff;          /* buttons are 0 while pressed */
        if (b & 1)
            keep = ~BUTTON(0);
        if (b & 2)
            keep &= ~BUTTON(1);
        D_06074860[(D_0607484c - 1) & 15] &= keep;
        D_06074856 &= keep;
        D_0607488e &= keep;
    }

    if (found)
        mod_keys(&D_06074860[(D_0607484c - 1) & 15]);
}

__asm__(".align 2\n\t.global _mod_x\n\t.global _mod_y\n\t.global _mod_idle\n\t.global _mod_ok\n"
        "_mod_x:\t.long 0\n_mod_y:\t.long 0\n_mod_idle:\t.long 0\n_mod_ok:\t.long 0\n"
        "\t.org 576");
