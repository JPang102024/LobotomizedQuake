typedef struct { char pad[60]; int flags; } info_t;
typedef struct ent { short a, type; struct ent *next; int pad[2]; info_t *info; } ent_t;
extern int D_06074b38, D_06074b5c;
extern ent_t *D_060b1540, *D_060c2620, *D_06074a2c;
extern int D_06074a40[];

/* count live monsters in both lists */
void func_0600ea2c(void)
{
    ent_t *e;

    D_06074b38 = 0;
    D_06074b5c = 0;
    for (e = D_060b1540->next; e; e = e->next)
        if (e->type == 5 && e != D_06074a2c)
            if ((e->info->flags & 0xa7) != 0xa7 || !(D_06074a40[7] & 4))
                D_06074b38++;
    for (e = D_060c2620->next; e; e = e->next)
        if (e->type == 5 && e != D_06074a2c)
            if ((e->info->flags & 0xa7) != 0xa7 || !(D_06074a40[7] & 4))
                D_06074b38++;
}
