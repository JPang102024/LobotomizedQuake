extern int D_06065834, D_06065830, D_06074b60;

/* give or take away the player's control; never while dead or at the end of a level */
void func_0600acf8(int v)
{
    D_06065834 = (D_06065830 == 0 && D_06074b60 == 0) ? v : 0;
}
