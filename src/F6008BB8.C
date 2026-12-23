typedef struct obj_s { char pad[28]; struct obj_s *next, *prev; } obj_t;
extern obj_t *D_06074a08, *D_06074c6c;
extern int D_06074bc0;

/* remove o from the circular list (D_06074c6c = first, D_06074a08 = last) */
void func_06008bb8(obj_t *o)
{
    if (o == 0)
        return;
    if (D_06074bc0 > 1) {
        if (o == D_06074a08) {
            if (o->next == D_06074c6c)
                D_06074a08 = o->prev;
            else
                D_06074a08 = o->next;
        }
        if (o == D_06074c6c)
            D_06074c6c = o->next;
        o->prev->next = o->next;
        o->next->prev = o->prev;
    } else {
        D_06074a08 = 0;
        D_06074c6c = 0;
    }
    D_06074bc0--;
}
