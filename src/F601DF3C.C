extern char D_06074cb1;
extern char D_06063da8[];
extern void func_060161c4();

/* play the music of level n */
void func_0601df3c(int n)
{
    if (D_06074cb1)
        func_060161c4(D_06063da8[n], 1);
}
