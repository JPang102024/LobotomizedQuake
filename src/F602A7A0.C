typedef struct { short x, y; int pad; int f8; int v; } item_t;   /* v at +0x0c */
typedef struct { int pad; item_t *cur; } list_t;
extern list_t *D_060c2624;

item_t *func_0602a7a0(int v, int x, int y)
{
    if (D_060c2624->cur == 0)
        return 0;
    D_060c2624->cur->x = x;
    D_060c2624->cur->y = y;
    D_060c2624->cur->v = v;
    return D_060c2624->cur;
}
