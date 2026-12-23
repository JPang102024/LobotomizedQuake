extern short D_0609fd60[][33];

/* build a 32-step fade ramp toward colour (r, g, b) */
void func_06017724(int n, int r, int g, int b)
{
    int i, cr, cg, cb;

    for (i = 0; i < 32; i++) {
        cr = r - (31 - i);
        if (cr < 0)
            cr = 0;
        if (cr > 31)
            cr = 31;
        cg = g - (31 - i);
        if (cg < 0)
            cg = 0;
        if (cg > 31)
            cg = 31;
        cb = b - (31 - i);
        if (cb < 0)
            cb = 0;
        if (cb > 31)
            cb = 31;
        D_0609fd60[n][i] = 0x8000 | (cb << 10) | (cg << 5) | cr;
    }
    D_0609fd60[n][32] = D_0609fd60[n][31];
}
