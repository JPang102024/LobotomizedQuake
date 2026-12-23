#include "ENT.H"
#include "FIXED.H"
extern int func_0604c5c4();
#define AT(p, k) (((int *)&(p))[k])

/* cut n four-sided shapes off at the plane where coordinate axis is limit; above: keep the high side.
   What is left goes to out (points) and lout (light), as shapes of four again */
void func_060179e8(int axis, int limit, int above, vec_t *in, int *lin, int n, vec_t *out, int *lout, int *count)
{
    vec_t t[10];
    int l[10];
    vec_t v;
    int i, j, k, m, q, f, o;

    *count = 0;
    o = 0;
    for (i = 0; i < n; i++) {
        m = 0;
        for (j = 0; j < 4; j++) {
            k = j + 1;
            if (k > 3)
                k -= 4;
            if (above)
                do {
                    q = AT(in[j], axis) > limit;
                } while (0);
            else
                q = AT(in[j], axis) < limit;
            if (q) {
                l[m] = lin[j];
                t[m] = in[j];
                m++;
            }
            if (q != (above ? AT(in[k], axis) > limit : AT(in[k], axis) < limit)) {
                {
                    int *a = (int *)&in[j], *b = (int *)&in[k];

                    AT(v, axis) = limit;
                    f = func_0604c5c4(b[axis] - limit, b[axis] - a[axis]);
                    for (q = 0; q < 3; q++) {
                        if (q != axis)
                            AT(v, q) = b[q] - FIXED_MUL(b[q] - a[q], f);
                    }
                }
                t[m] = v;
                l[m] = lin[k] - FIXED_MUL(lin[k] - lin[j], f);
                m++;
            }
        }
        switch (m) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            for (q = 0; q < m; q++) {
                lout[o] = l[q];
                out[o] = t[q];
                o++;
            }
            lout[o] = l[0];
            out[o] = t[0];
            o++;
            (*count)++;
            break;
        case 4:
            for (q = 0; q < m; q++) {
                lout[o] = l[q];
                out[o] = t[q];
                o++;
            }
            (*count)++;
            break;
        case 5:
            for (q = 0; q < 4; q++) {
                lout[o] = l[q];
                out[o] = t[q];
                o++;
            }
            (*count)++;
            lout[o] = l[3];
            out[o] = t[3];
            o++;
            lout[o] = l[4];
            out[o] = t[4];
            o++;
            lout[o] = l[0];
            out[o] = t[0];
            o++;
            lout[o] = l[0];
            out[o] = t[0];
            o++;
            (*count)++;
            break;
        }
        in += 4;
        lin += 4;
    }
}
