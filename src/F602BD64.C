typedef struct s { int pad[4]; int *info; int pad2[2]; struct s *to, *from; int nx, ny, nz, mx, my, mz; } link_t;

/* join two stops of a line: the direction from one to the other, and back */
void func_0602bd64(link_t *a, link_t *b)
{
    int dx = b->info[0] - a->info[0];
    int dy = b->info[1] - a->info[1];
    int dz = b->info[2] - a->info[2];
    int len = func_0601287c(dx, dy, dz) << 16;

    if (len) {
        dx = func_0604c5c4(dx, len);
        dy = func_0604c5c4(dy, len);
        dz = func_0604c5c4(dz, len);
        a->to = b;
        a->nx = dx;
        a->ny = dy;
        a->nz = dz;
        b->from = a;
        b->mx = -dx;
        b->my = -dy;
        b->mz = -dz;
    }
}
