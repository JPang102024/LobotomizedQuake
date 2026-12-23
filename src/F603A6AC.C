typedef struct { int pad[7]; int part[24]; int n, delay; } multi_t;
extern void func_0601358c(), func_0602a810();

/* bolt of lightning: stays for "delay" steps, then all its pieces go */
void func_0603a6ac(multi_t *e, int msg, multi_t *who)
{
    int i;

    switch (msg) {
    case 11:
        if (who == e)
            for (i = 0; i < e->n; i++)
                func_0601358c(e->part[i]);
        break;
    case 0:
        if (e->delay)
            e->delay--;
        else
            func_0602a810(e);
        break;
    }
}
