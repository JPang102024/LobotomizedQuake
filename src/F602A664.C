typedef struct { int a; int b; } pair_t;
extern int D_0606a48c;
extern pair_t D_0606a0a4[];

/* ask to move a to the list after b; done at the end of the step (func_0602a6a4) */
void func_0602a664(int a, int b)
{
    D_0606a0a4[D_0606a48c].a = a;
    D_0606a0a4[D_0606a48c].b = b;
    D_0606a48c++;
}
