/* 0x0601312c -- next value from a 4096-entry table, wrapping the index */
extern int D_06063bf8;               /* table index */
extern unsigned short D_06061bf8[];  /* table */

/* the next random number, from a table of 4096 */
int func_0601312c(void)
{
    if (D_06063bf8 > 4095)
        D_06063bf8 = 0;
    return D_06061bf8[D_06063bf8++];
}
