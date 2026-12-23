typedef struct { int x, y, z; } vec_t;
typedef struct { char pad[16]; vec_t *pos; char pad2[4]; short state; } act_t;
extern act_t *D_06069f98[50];

/* move all fragments that still fly */
void func_060212f8(int dx, int dy, int dz)
{
    int i;

    for (i = 0; i < 50; i++)
        if (D_06069f98[i] && D_06069f98[i]->state <= 1) {
            D_06069f98[i]->pos->x += dx;
            D_06069f98[i]->pos->y += dy;
            D_06069f98[i]->pos->z += dz;
        }
}
