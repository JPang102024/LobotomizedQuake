extern int D_0605bc4c, D_06064254, D_06064258, D_0606425c, D_06064260;
extern volatile int D_0605bc2c;
extern volatile unsigned short D_06074856;
extern int D_06064264[25][10];

/* cheat-code entry: three button presses choose a cheat (result in D_06064260) */
void func_0602d1bc(void)
{
    int i, ok, v, mask, p;

    if (D_0605bc4c == 0) {
        D_06064254 = 0;
        D_06064258 = -1;
        D_0606425c = -1;
        D_06064260 = 0;
    }
    p = D_0605bc2c;
    ok = ~p & 0xf8;
    if (D_06064260)
        return;
    if (!(D_06074856 & ok))
        return;
    if (ok & p)
        return;
    if (D_06064258 == -1) {
        for (i = 0; i <= 4; i++) {
            ok = 0;
            if ((D_06074856 & D_06064264[i * 5][0]) && !(D_0605bc2c & D_06064264[i * 5][0]))
                ok = 1;
            if (ok) {
                D_06064258 = i;
                D_0605bc4c = 15;
                D_06064254++;
                return;
            }
        }
        return;
    }
    if (D_0606425c == -1) {
        for (i = 0; i <= 4; i++) {
            ok = 0;
            if ((D_06074856 & D_06064264[D_06064258 * 5 + i][D_06064254]) &&
                !(D_0605bc2c & D_06064264[D_06064258 * 5 + i][D_06064254]))
                ok = 1;
            if (ok) {
                D_0606425c = i;
                D_0605bc4c = 15;
                D_06064254++;
                return;
            }
        }
        return;
    }
    ok = 0;
    if ((D_06074856 & D_06064264[D_06064258 * 5 + D_0606425c][D_06064254]) &&
        !(p & D_06064264[D_06064258 * 5 + D_0606425c][D_06064254]))
        ok = 1;
    if (ok) {
        D_0605bc4c = 15;
        if (++D_06064254 == 10) {
            D_0605bc4c = 0;
            D_06064260 = D_06064258 * 5 + D_0606425c + 1;
        }
    } else
        D_0605bc4c = 0;
}
