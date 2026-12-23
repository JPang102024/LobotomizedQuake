typedef struct node_s { char pad[32]; struct node_s *next; int pad2; } node_t;   /* 40 bytes */
extern node_t *D_0607441c;
extern node_t D_0607153c[200];
extern node_t *D_0607347c[1000];
extern int D_06074420, D_06064e48;

/* particles: none in the air, all 200 free */
void func_0603e210(void)
{
    int i;

    D_0607441c = D_0607153c;
    for (i = 0; i < 199; i++)
        D_0607153c[i].next = &D_0607153c[i + 1];
    D_0607153c[i].next = 0;
    for (i = 0; i < 1000; i++)
        D_0607347c[i] = 0;
    D_06074420 = 0;
    D_06064e48 = 0;
}
