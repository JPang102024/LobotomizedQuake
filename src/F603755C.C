extern struct { int f0, pad[6], items; char pad2[78], level; } D_06074a40;
extern int D_060b1540, D_060c2620;
extern void func_0602a7d4();

/* broadcast a message; the start map's switches choose the difficulty */
void func_060375b0(int msg, int tag, int arg)
{
    switch (D_06074a40.level) {
    case 1:
        if (msg == 23 && !(D_06074a40.f0 & 0xf0000))
            switch (tag) {
            case 6:
                D_06074a40.items = (D_06074a40.items & ~12) | 8;
                func_060091c0("Nightmare game mode enabled!");
                break;
            case 7:
                D_06074a40.items = (D_06074a40.items & ~12) | 4;
                func_060091c0("Easy game mode enabled!");
                break;
            case 2:
                D_06074a40.items &= ~12;
                func_060091c0("Normal game mode enabled!");
                break;
            }
        break;
    case 23:
        if (msg == 12 && tag == 0x1393)
            D_06074a40.items |= 1;
        break;
    }
    func_0602a7d4(D_060b1540, msg, tag, arg);
    func_0602a7d4(D_060c2620, msg, tag, arg);
}
