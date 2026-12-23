typedef struct { int x, y, z; } vec_t;
typedef struct ent_s {
    vec_t pos;
    char pad[32];
    struct ent_s *next;   /* +0x2c */
    char pad2[20];
    short list;           /* +0x44 */
} ent_t;
extern ent_t *D_0607e120[];

/* move e to list "list" (if needed) and set its position */
void func_060153a8(ent_t *e, int list, vec_t *pos)
{
    ent_t *p, *prev = 0;

    if (e->list != list) {
        for (p = D_0607e120[e->list]; e != p; p = p->next)
            prev = p;
        if (prev == 0)
            D_0607e120[e->list] = e->next;
        else
            prev->next = e->next;
        e->next = D_0607e120[list];
        D_0607e120[list] = e;
        e->list = list;
    }
    e->pos = *pos;
}
