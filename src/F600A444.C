extern int D_0605be8c, D_0605be90[8];
extern short D_060b0a40;
extern void func_0601df28();

/* a cry of pain that fits the cause: drowning, burning or anything else */
void func_0600a444(void)
{
    int s;

    switch (D_0605be8c) {
    case 102:
        s = (func_0601312c() & 1) ? 7 : 8;
        break;
    case 103:
    case 104:
        s = (func_0601312c() & 1) ? 16 : 17;
        break;
    default:
        s = D_0605be90[func_0601312c() & 7];
    }
    func_0601df28(0, D_060b0a40 + s);
}
