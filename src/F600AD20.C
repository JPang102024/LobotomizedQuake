typedef struct {
    int pad[3];
    int a, b, c;
} obj_t;
extern obj_t *D_06074b74;
extern int D_06065830;
extern int D_06065834;

/* stop the player and take away control */
void func_0600ad20(void)
{
    int i, *p;

    D_06074b74->a = 0;
    D_06074b74->b = 0;
    D_06074b74->c = 0;
    p = &D_06065834;
    i = D_06065830;
    if (i)
        i = 0;
    *p = 0;
}
