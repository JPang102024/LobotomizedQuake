#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
typedef struct { char pad[18]; short state; int timer, f24, h, step; } lift_t;
extern void func_06037694(), func_060376c0();

/* floor that shakes while the view shakes (after an explosion) */
void func_06038f90(lift_t *l, int msg)
{
    if (msg == 0) {
        switch (l->state) {
        case 0:
            if (func_0600e3cc() > 0)
                if (--l->timer <= 0) {
                    l->state = 1;
                    l->step = (short)func_0601312c() << 2;
                    l->timer = func_0601312c() & 31;
                }
            break;
        case 1:
            func_06037694(l, l->step);
            if (l->h < 0)
                func_060376c0(l, 0);
            if (l->h > 0x100000)
                func_060376c0(l, 16);
            if (--l->timer <= 0)
                l->state = 0;
            break;
        }
    }
}
