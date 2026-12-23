/* 0x06013478 -- for each of 1000 lists, add vel (+0x18) to pos (+0x04) */
typedef struct ent_s {
    int pad0;
    int pos;            /* +0x04 */
    int pad8[4];
    int vel;            /* +0x18 */
    int pad1c[4];
    struct ent_s *next; /* +0x2c */
} ent_t;

extern ent_t *D_0607e120[1000];

/* move everything in the level by its speed, once */
void func_06013478(void)
{
    int i;
    ent_t *e;

    for (i = 0; i < 1000; i++)
        for (e = D_0607e120[i]; e; e = e->next)
            e->pos += e->vel;
}
