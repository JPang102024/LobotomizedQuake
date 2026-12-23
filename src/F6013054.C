#include "ENT.H"
#include "PAD.H"
extern int func_0604b710(), func_0604b75c();    /* sine, cosine */

static __inline__ int FMUL(int a, int b)
{
    int r;

    __asm__ volatile ("dmuls.l %1,%2\n\tsts mach,r11\n\tsts macl,%0\n\txtrct r11,%0" : "=r" (r) : "r" (a), "r" (b) : "r11", "mach", "macl");
    return r;
}

/* unit vector from yaw and pitch */
void func_06013054(int yaw, int pitch, vec_t *v)
{
    int c;

    v->x = -func_0604b710(yaw);
    v->z = func_0604b75c(yaw);
    c = func_0604b75c(pitch);
    v->x = FMUL(v->x, c);
    v->z = FMUL(v->z, c);
    v->y = func_0604b710(pitch);
}
MORE_FOLLOWS
