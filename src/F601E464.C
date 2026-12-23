#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
typedef struct { int sect; vec_t pos; int f16; char c20, c21; } drop_t;
extern void func_0600a4b4();

/* leave the item carried by a dead monster */
int func_0601e464(ent_t *e)
{
    drop_t d;

    if (e) {
    d.pos = e->info->pos;
    d.sect = e->info->sect;
    d.f16 = 0;
    switch (e->kind) {
    case 243:
        d.c20 = 1;
        d.c21 = 5;
        break;
    case 246:
        d.c20 = 6;
        d.c21 = 2;
        break;
    case 245:
        d.c20 = 10;
        d.c21 = 5;
        break;
    default:
        return 0;
    }
    func_060277a4(&d, 265);
    return 1;
    }
    return 0;
}

/* the player's own "brain": it only listens to being hurt */
void func_0601e4f8(ent_t *e, int msg, int a, int b)
{
    if (msg == 10)
        func_0600a4b4(a, b);
}
