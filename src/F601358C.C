typedef struct ent_s {
    char pad[44];
    struct ent_s *next;   /* +0x2c */
    char pad2[20];
    short list;           /* +0x44 */
} ent_t;
extern ent_t *D_0607e120[];
extern ent_t *D_0607e100;

/* remove e from its list and push it on the free list */
void func_0601358c(ent_t *e)
{
    ent_t *p = D_0607e120[e->list];

    if (p == e)
        D_0607e120[e->list] = e->next;
    else {
        while (p->next != e)
            p = p->next;
        p->next = e->next;
    }
    e->next = D_0607e100;
    D_0607e100 = e;
}
