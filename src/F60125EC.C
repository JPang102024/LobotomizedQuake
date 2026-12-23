typedef struct { short x, y, z, pad; } svec_t;
extern svec_t *D_060745a0;

/* corner point i of the level, in 16.16 */
int *func_060125ec(int i, int *out)
{
    int k = 0;

    out[k] = D_060745a0[i].x << 16;
    out[1] = D_060745a0[i].y << 16;
    out[2] = D_060745a0[i].z << 16;
    return out;
}
