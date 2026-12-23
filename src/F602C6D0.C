typedef struct { char pad[8]; short sect, flags; } edge_t;

/* can a straight walk from sector 'from' reach sector 'to' (at most 50 steps)? */
int func_0602c6d0(int a, int b, int from, int to)
{
    int i = 0, t;
    edge_t *e;

    for (;;) {
        if (i++ > 50)
            return 0;
        if (from == to)
            return 1;
        e = (edge_t *)func_0602c330(a, b, from, &t);
        if (e->sect == -1)
            return 0;
        if (e->flags & 8)
            return 0;
        from = e->sect;
    }
}
