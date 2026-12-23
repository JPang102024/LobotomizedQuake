extern int D_06063da0;

/* volume of the sounds, 0 to 7 */
void func_0601d58c(int v)
{
    D_06063da0 = (v < 0) ? 0 : v;
    D_06063da0 = (v > 7) ? 7 : v;
}
