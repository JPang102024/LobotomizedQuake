#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
typedef struct { char pad[16]; short n, need, in, undo, out, out2, msg; } trig_t;
extern void func_060375b0(), func_0600a3d4(), func_060091c0();
extern char *D_06064c78[];

/* counter trigger */
void func_0603b6a4(ent_t *me, int msg, int tag)
{
    trig_t *t = (trig_t *)me;
    int n;

    switch (msg) {
    case 12:
        if (t->in && tag == t->in) {
            if (++t->n == t->need) {
                if (t->out)
                    func_060375b0(12, t->out, 0);
                if (t->msg) {
                    func_0600a3d4(t->msg);
                    return;
                }
            }
            if (t->need > 1) {
                n = t->need - t->n;
                if (n > 4)
                    n = 4;
                if (n >= 0)
                    func_060091c0(D_06064c78[n]);
            }
        }
        if (t->undo && tag == t->undo) {
            if (--t->n == t->need)
                if (t->out2)
                    func_060375b0(12, t->out2, 0);
        }
        break;
    }
}
