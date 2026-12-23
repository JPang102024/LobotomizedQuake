#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "FIXED.H"

/* pull the corners of a quad that lie nearer than z back to the plane z */
void func_060178d0(vec_t *in, vec_t *out, int z)
{
    int i, n, p, f;

    for (i = 0; i < 4; i++) {
        n = i + 1;
        if (n > 3)
            n = i - 3;
        p = i - 1;
        if (p < 0)
            p = i + 3;
        if (in[i].z < z) {
            out[i].z = z;
            if (in[n].z > z && in[p].z <= z) {
                f = func_0604c5c4(in[n].z - z, in[n].z - in[i].z);
                out[i].x = in[n].x - FIXED_MUL(in[n].x - in[i].x, f);
                out[i].y = in[n].y - FIXED_MUL(in[n].y - in[i].y, f);
            } else if (in[p].z > z && in[n].z <= z) {
                f = func_0604c5c4(in[p].z - z, in[p].z - in[i].z);
                out[i].x = in[p].x - FIXED_MUL(in[p].x - in[i].x, f);
                out[i].y = in[p].y - FIXED_MUL(in[p].y - in[i].y, f);
            } else {
                out[i].x = in[i].x;
                out[i].y = in[i].y;
            }
        } else {
            out[i].x = in[i].x;
            out[i].y = in[i].y;
            out[i].z = in[i].z;
        }
    }
}
