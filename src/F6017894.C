#include "ENT.H"
#include "PAD.H"

/* copy four points, raising z to at least 'near' */
void func_06017894(vec_t *a, vec_t *b, int near)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (a[i].z < near) {
            b[i].z = near;
            b[i].x = a[i].x;
            b[i].y = a[i].y;
        } else {
            b[i].x = a[i].x;
            b[i].y = a[i].y;
            b[i].z = a[i].z;
        }
    }
}
MORE_FOLLOWS
