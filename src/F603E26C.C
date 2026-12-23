typedef struct node_s { char pad[32]; struct node_s *next; } node_t;   /* next at +0x20 */
extern node_t *D_0607347c[];
extern node_t *D_0607441c;
extern int D_06074420;

/* remove n from list "list" and push it on the free list */
void func_0603e26c(node_t *n, int list)
{
    node_t *p = D_0607347c[list];

    if (p == n)
        D_0607347c[list] = n->next;
    else {
        while (p->next != n)
            p = p->next;
        p->next = n->next;
    }
    n->next = D_0607441c;
    D_0607441c = n;
    D_06074420--;
}
