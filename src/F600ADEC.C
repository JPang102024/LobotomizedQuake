typedef struct { short type; char pad[142]; } dmg_t;
extern short D_060b0a40;
extern void func_0600a4b4(), func_0601df28();

/* landing: hurt sound, and damage when falling fast */
void func_0600adec(int v)
{
    dmg_t d;

    if (v > 0x70000) {
        if (v > 0xf0000) {
            d.type = 101;
            func_0600a4b4(5, &d);
            func_0601df28(0, D_060b0a40 + 1);
        } else
            func_0601df28(0, D_060b0a40);
    }
}

/* does nothing */
void func_0600ae44(void)
{
}
