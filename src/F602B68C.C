#include "PAD.H"

/* add val to the entry for key, using the first free (-1) slot if there is none; returns the index */
int func_0602b68c(int key, int val, int *keys, int *vals, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        if (keys[i] == key || keys[i] == -1) {
            if (keys[i] == -1)
                keys[i] = key;
            vals[i] += val;
            return i;
        }
    }
    return -1;
}
MORE_FOLLOWS
