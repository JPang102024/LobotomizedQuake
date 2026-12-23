typedef struct { char pad[60]; int flags; char pad2[4]; short sect; } info_t;
typedef struct { char pad[16]; info_t *info; char pad2[16]; short path[9]; short state; } mon_t;
typedef struct qnode { struct qnode *next; short sect; } qnode_t;
typedef struct { char pad[12]; short first, last; char pad2[12]; } obj_t;      /* 28 bytes */
typedef struct { char pad[8]; short sect, flags; char pad2[28]; } edge_t;      /* 40 bytes */
extern int D_06074578;
extern short D_0606a494[], D_0606ac64[], D_060c2630[];
extern qnode_t *D_060c3120;
extern obj_t *D_060745b8;
extern edge_t *D_0607459c;

/* breadth-first route from self's sector to target's; fills self->path (up to 8 steps) */
int func_0602c994(mon_t *self, mon_t *target, int flag)
{
    int i, n, j, e, f, s, k;
    qnode_t *q, *tail, *t, *r;

    for (i = 0; i < D_06074578; i++)
        D_0606a494[i] = -1;
    q = D_060c3120;
    D_060c3120 = q->next;
    q->sect = self->info->sect;
    D_0606a494[self->info->sect] = -2;
    q->next = 0;
    tail = q;
    if (q == 0)
        goto fail;
    do {
        if (q->sect == target->info->sect) {
            n = 0;
            k = target->info->sect;
            if (k != self->info->sect) {
                do {
                    D_060c2630[n++] = D_0606a494[k];
                    k = D_0606ac64[k];
                } while (k != self->info->sect);
            }
            for (j = 0; j <= 7; j++) {
                if (n <= 0)
                    break;
                self->path[j] = D_060c2630[--n];
            }
            self->path[j] = -1;
            self->state = 0;
            while (q) {
                t = q;
                q = q->next;
                t->next = D_060c3120;
                D_060c3120 = t;
            }
            return 1;
        }
        for (e = D_060745b8[q->sect].first; e <= D_060745b8[q->sect].last; e++) {
            if (D_0607459c[e].sect == -1)
                break;
            f = D_0607459c[e].flags;
            if (self->info->flags & f & 0x1f00)
                continue;
            if (!flag && (f & 16))
                continue;
            if (f & 32)
                continue;
            s = D_0607459c[e].sect;
            if (D_0606a494[s] == -1) {
                D_0606a494[s] = e;
                D_0606ac64[s] = q->sect;
                t = D_060c3120;
                D_060c3120 = t->next;
                t->sect = s;
                t->next = 0;
                tail->next = t;
                tail = t;
            }
        }
        r = q;
        q = q->next;
        r->next = D_060c3120;
        D_060c3120 = r;
    } while (q);
fail:
    self->state = -1;
    return 0;
}
