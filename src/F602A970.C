extern unsigned char *D_06074594;
extern int D_0606a490;

/* read the next 4-byte number, high byte first, from the level data */
int func_0602a970(void)
{
    int v = (D_06074594[D_0606a490] << 24) | (D_06074594[D_0606a490 + 1] << 16) | (D_06074594[D_0606a490 + 2] << 8) | D_06074594[D_0606a490 + 3];

    D_0606a490 += 4;
    return v;
}
