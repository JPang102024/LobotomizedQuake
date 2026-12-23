#include "FIXED.H"
#include "PAD.H"
extern int func_0604c5c4();

/* clip the edge a-b against the plane p[i] = p[j] (or -p[j]); 1 if it is wholly outside */
int func_0601b584(int *a, int *b, int i, int j, int k, int neg)
{
    int di = b[i] - a[i];
    int dj = b[j] - a[j];
    int *out = 0;
    int t, dk;

    if (!neg) {
        if (b[i] > b[j])
            out = b;
        if (a[i] > a[j]) {
            if (out)
                return 1;
            out = a;
        }
        if (!out)
            return 0;
        dj = di - dj;
        if (abs(dj) < 10)
            return 0;
        t = func_0604c5c4(a[j] - a[i], dj);
    } else {
        if (b[i] < -b[j])
            out = b;
        if (a[i] < -a[j]) {
            if (out)
                return 1;
            out = a;
        }
        if (!out)
            return 0;
        dj = di + dj;
        if (abs(dj) < 10)
            return 0;
        t = func_0604c5c4(-a[j] - a[i], dj);
    }
    dk = b[k] - a[k];
    out[i] = a[i] + FIXED_MUL(t, di);
    if (neg)
        out[j] = -out[i];
    else
        out[j] = out[i];
    out[k] = a[k] + FIXED_MUL(t, dk);
    return 0;
}
MORE_FOLLOWS
