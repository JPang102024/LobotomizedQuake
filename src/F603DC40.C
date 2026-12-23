typedef struct { int id; short idx; volatile short busy; } req_t;   /* 8 bytes */
typedef struct { char d[12]; } blk_t;
extern volatile unsigned int D_06057388;
extern int D_06071228, D_06071220;
extern req_t D_060c7200[64];
extern blk_t D_060c7400[];

/* wait until the DSP has finished model "key"; returns the result, 0 if it was never asked for */
blk_t *func_0603dc40(int key)
{
    int i;
    int t1;
    volatile short *t2;
    int end;
    volatile short *t3;
    int t4;
    do {
        D_06057388;
        i = D_06071228;
        end = D_06071220;
        if ((int)(i != D_06071220)) {
            t1 = end;
            do {
                if (D_060c7200[i].id == key) {
                    t2 = &D_060c7200[i].busy;
                    t3 = t2;
                    while ((*t3) <= 1) {
                    }
                    return &D_060c7400[D_060c7200[i].idx];
                    do {
                    } while (0);
                }
                i = i + 1;
                i = i & (end = 63);
            } while (i != t1);
        }
    } while (0);
    t4 = 0;
    return t4;
}
