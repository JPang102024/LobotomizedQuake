extern int D_06064804[8];

/* one of the eight questions for a player who wants to quit */
int func_0602da74(void)
{
    return D_06064804[func_0601312c() & 7];
}
