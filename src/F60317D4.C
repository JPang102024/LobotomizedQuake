typedef struct { char data[112]; short active, sum; } slot_t;   /* 116 bytes */
extern int D_0606b724;
extern slot_t D_060c35f0[];

/* saved game i, or 0 if that slot is empty */
slot_t *func_060317d4(int i)
{
    if (D_0606b724 == -1)
        return 0;
    if (D_060c35f0[i].active)
        return &D_060c35f0[i];
    return 0;
}

static __inline__ short checksum(char *p, unsigned n)
{
    short sum;

    n--;
    sum = 0;
    for (; n + 1; n--)
        sum += p[n];
    return sum;
}

/* a check number over saved game i. The word POWERCHEAT! is not used */
int func_06031810(int i)
{
    char *magic = "POWERCHEAT!";

    return checksum(D_060c35f0[i].data, 112);
}
