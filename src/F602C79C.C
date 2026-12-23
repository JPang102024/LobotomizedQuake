typedef struct { char pad[8]; short sect; } edge_t;

/* the same, but returns the distance */
int func_0602c79c(int a, int b, int c, int *out)
{
    int r;
    edge_t *e = (edge_t *)func_0602c330(a, b, c, &r);

    if (e == 0)
        return 0;
    if (e->sect != -1)
        *out = e->sect;
    else
        *out = c;
    return r;
}
