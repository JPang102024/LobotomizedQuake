#include "FADE.H"
extern char D_06074b64, D_06065838;
extern void func_0602d630();

/* fade to black */
void func_060090c8(int step, int fade)
{
    int n, m, k;

    n = 255;
    D_06074b64 = 2;
    m = n;
    k = -m;
    set_step(step, step, step);
    set_target(k, -n, -n);
    func_0602d630(0);
    if (fade)
        D_0606588c = fade_dist();
    else
        D_0606588c = 0;
    D_06065838 = 0;
}
