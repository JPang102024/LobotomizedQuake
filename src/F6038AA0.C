#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
typedef struct { char pad[16]; short sect, busy; int f20; ent_t *f24, *f28; } trig_t;
extern info_t *D_06074b74;
extern void func_060375b0();

/* the player comes into a sector: send a signal, once */
void func_06038aa0(trig_t *t, int msg, ent_t *who)
{
    ent_t *old;

    switch (msg) {
    case 12:
        if (t->f28 && who == t->f28)
            t->busy = 0;
        break;
    case 1:
        if (t->busy == 0) {
            t->busy = 1;
            old = t->f28;
            t->f28 = 0;
            func_060375b0(12, t->f24, 0);
            t->f28 = old;
        }
        break;
    case 13:
        if (who == t->f24) {
            if (D_06074b74->sect == t->sect)
                func_060375b0(12, who, 0);
            else
                t->busy = 0;
        }
        break;
    }
}
