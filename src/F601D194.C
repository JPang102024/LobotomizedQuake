extern int D_06069e9c, D_06069e94;

/* weapon pictures: 1 when nothing is going on, so the weapon can fire */
int func_0601d194(void)
{
    return D_06069e9c;
}

/* weapon pictures: which step of the current one is showing */
int func_0601d1a0(void)
{
    return D_06069e94;
}

/* weapon pictures: go to step v of the current one */
void func_0601d1ac(int v)
{
    D_06069e94 = v;
}
