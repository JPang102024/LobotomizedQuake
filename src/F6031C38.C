typedef struct { int a, b, pad[2], health, f20, f24, f28, items[8]; short date[5]; char c74, arr[35], c110, c111; } save_t;
extern void func_06013158();

/* fresh saved-game slot */
void func_06031c38(save_t *s)
{
    int y, wd, d, h, m, i;

    s->a = 768;
    s->health = 100;
    s->f20 = 0;
    s->f24 = 0;
    s->b = 0;
    for (i = 0; i < 8; i++)
        s->items[i] = 0;
    s->items[1] = 25;
    s->c74 = 0;
    s->c111 = 1;
    func_06013158(&y, &wd, &d, &h, &m);
    s->date[0] = y;
    s->date[1] = wd;
    s->date[2] = d;
    s->date[3] = h;
    s->date[4] = m;
}
