extern int D_0606b7b8;
extern int D_0606b7c0[];

/* let the drawing list go on after the last command (skip) */
void func_06035dfc(void)
{
    short *cmd = (short *)(0x25c00000 + D_0606b7c0[D_0606b7b8]);

    cmd[0] |= 0x5000;
    cmd[1] = 4;
}
