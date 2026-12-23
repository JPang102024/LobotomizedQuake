typedef struct node_s {
    int data;
    struct node_s *next;   /* +4 */
    struct node_s *prev;   /* +8 */
} node_t;

/* move n from its current list to just after head */
void func_0602a684(node_t *n, node_t *head)
{
    n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
    if ((n->next = head->next) != 0)
        n->next->prev = n;
    head->next = n;
    n->prev = head;
}
