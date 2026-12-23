typedef struct {
    char c[112];
    short pad, sum;
} save_t;
typedef struct {
    int pad[5];
    int (*read)(), (*erase)();
} bup_t;
extern save_t D_060c35f0[12];
extern bup_t *D_06000354;
extern void (*D_0600026c)();

static __inline__ int checksum(char *p, int n)
{
    short sum;

    n--;
    sum = 0;
    for (; n + 1; n--)
        sum += p[n];
    return sum;
}

static __inline__ int good(int i)
{
    int ok = 0;
    save_t *s = &D_060c35f0[i];
    int want = s->sum;

    if (want == checksum(s->c, 112))
        ok = 1;
    return ok;
}

/* find the backup device holding a valid save */
int func_06031874(void)
{
    int found = -1, dev, r, i;

    for (dev = 0; dev < 2; dev++) {
        r = D_06000354->read(dev, "LOBOQUAKE__", D_060c35f0);
        if (r == 0) {
            for (i = 0; i < 12; i++)
                if (!good(i)) {
                    r = 8;
                    break;
                }
        }
        if (r == 8) {
            if (func_06031244(func_0603488c(1, 12), 200))
                D_06000354->erase(dev, "LOBOQUAKE__");
            else
                D_0600026c();
        }
        if (r == 0) {
            found = dev;
            break;
        }
    }
    return found;
}
