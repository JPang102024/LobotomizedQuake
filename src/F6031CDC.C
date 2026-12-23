typedef struct { char pad[8]; short s8, s10, s12, s14; char pad2[12]; int f28; char pad3[43]; char arr[35]; } save_t;
extern void func_06031c38();

/* a new game: nothing done yet in any level */
void func_06031cdc(save_t *s)
{
    int i;

    func_06031c38(s);
    s->f28 = 0;
    s->s8 = 0;
    s->s10 = 0;
    s->s12 = 0;
    s->s14 = 0;
    for (i = 0; i < 35; i++)
        s->arr[i] = 16;
}
