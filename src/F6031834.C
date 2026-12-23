typedef struct {
    char data[112];
    short active, sum;
} slot_t;
extern slot_t D_060c35f0[];

static __inline__ int checksum(slot_t *s)
{
    char *p = s->data;
    int n = 112;
    short sum = 0;

    for (n--; n + 1; n--)
        sum += p[n];
    return sum;
}

/* is the checksum of save slot i valid? */
int func_06031834(int i)
{
    int ok = 0;

    if (D_060c35f0[i].sum == checksum(&D_060c35f0[i]))
        ok = 1;
    return ok;
}
