#include "FADE.H"
#include "PAD.H"
extern char D_06074b64;

/* fade back in */
void func_06009158(int step, int fade)
{
    D_06074b64 = 4;
    set_step(step, step, step);
    set_target(0, 0, 0);
    if (fade)
        D_0606588c = fade_dist();
    else
        D_0606588c = 0;
}
MORE_FOLLOWS
