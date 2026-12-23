#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
typedef struct { char pad[16]; info_t *info; int f20, f24; int *curve; int speed, t; } glow_t;
extern void func_0601833c(), func_0601358c(), func_060182ec();

/* a flash of light: follows its curve of colours, then disappears */
void func_0601e6c8(glow_t *e, int msg, glow_t *who)
{
    int r, g, b;

    switch (msg) {
    case 5:
        break;
    case 11:
        if (who == e) {
            func_0601833c(e->info);
            func_0601358c(e->info);
        }
        break;
    case 0:
        r = func_06012d68(e->t, e->curve[0], e->curve[1], e->curve[2], e->curve[3]) >> 16;
        g = func_06012d68(e->t, e->curve[4], e->curve[5], e->curve[6], e->curve[7]) >> 16;
        b = func_06012d68(e->t, e->curve[8], e->curve[9], e->curve[10], e->curve[11]) >> 16;
        func_060182ec(e->info, r, g, b);
        e->t += e->speed;
        if (e->t > 0x10000)
            func_0602a810(e);
        break;
    }
}
