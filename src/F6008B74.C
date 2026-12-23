typedef struct obj_s { char pad[28]; struct obj_s *next, *prev; } obj_t;
extern obj_t *D_06074a08, *D_06074c6c;
extern int D_06074bc0;

/* append o to the circular list (D_06074c6c = first, D_06074a08 = last) */
void func_06008b74(obj_t *o)
{
    if (o == 0)
        return;
    if (D_06074a08) {
        D_06074a08->next = o;
        o->prev = D_06074a08;
        o->next = D_06074c6c;
        D_06074c6c->prev = o;
    } else {
        D_06074c6c = o;
        D_06074a08 = o;
        o->prev = o;
        o->next = o;
    }
    D_06074a08 = o;
    D_06074bc0++;
}
