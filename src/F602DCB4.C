/* ENDS: 0602dce0 */
extern int D_06074a40[];

/* toggle a cheat flag; returns its new state */
int func_0602dcb4(int bit)
{
    if (bit == 0)
        return -1;
    if (D_06074a40[7] & bit)
        D_06074a40[7] &= ~bit;
    else
        D_06074a40[7] |= bit;
    return D_06074a40[7] & bit;
}
