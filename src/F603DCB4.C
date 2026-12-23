typedef struct { int id; short snd, state; } req_t;
extern int D_06071228, D_06071220, D_06071224, D_06071230, D_06071234, D_06064e14;
extern req_t D_060c7200[64];
extern void func_0603d930();

/* cancel queued request id */
void func_0603dcb4(int id)
{
    int i, j;

    for (i = D_06071228; i != D_06071220; i = (i + 1) & 63) {
        if (D_060c7200[i].id == id) {
            D_060c7200[i].state = 3;
            if (i == D_06071228) {
                while (i != D_06071220 && D_060c7200[i].state == 3)
                    i = (i + 1) & 63;
                if (i == D_06071220) {
                    D_06071230 = 0;
                    D_06071234 = 0;
                    D_06071224 = D_06071220 = D_06071228 = 0;
                } else {
                    D_06071234 = D_060c7200[i].snd;
                    D_06071228 = i;
                }
                if (D_06064e14 == 0)
                    func_0603d930();
            }
            return;
        }
    }
}
