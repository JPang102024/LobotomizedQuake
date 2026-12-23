typedef struct { char pad[112]; short s112, s114; } slot_t;
extern slot_t D_060c35f0[];
extern void func_06031cdc();

/* empty save slot n */
void func_06031ae0(int n)
{
    func_06031cdc(&D_060c35f0[n]);
    D_060c35f0[n].s112 = 0;
}
