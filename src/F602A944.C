extern char *D_06074594;
extern int D_0606a490;

/* read a big-endian 16-bit value from the byte stream */
int func_0602a944(void)
{
    int i = D_0606a490;
    short v = ((unsigned char)D_06074594[i] << 8) | (unsigned char)D_06074594[i + 1];
    D_0606a490 = i + 2;
    return v;
}
