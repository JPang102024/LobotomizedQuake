typedef struct node_s {
    int data;
    struct node_s *next;   /* +4 */
    struct node_s *prev;   /* +8 */
} node_t;
typedef struct { node_t *n; node_t *head; } move_t;
extern int D_0606a48c;
extern move_t D_0606a0a4[];

/* apply all queued list moves (see func_0602a684), then clear the queue */
void func_0602a6a4(void)
{
    int i;

    for (i = 0; i < D_0606a48c; i++) {
        node_t *n = D_0606a0a4[i].n;
        node_t *head = D_0606a0a4[i].head;

        n->prev->next = n->next;
        if (n->next)
            n->next->prev = n->prev;
        if ((n->next = head->next) != 0)
            n->next->prev = n;
        head->next = n;
        n->prev = head;
    }
    D_0606a48c = 0;
}
