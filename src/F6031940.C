typedef struct { char data[112]; short active, sum; } slot_t;   /* 116 bytes */
typedef struct { char name[12], comment[11], lang; int date, size; short blocks; } dir_t;
typedef struct { char year, month, day, hour, min, week; } date_t;
typedef struct { int pad[4]; int (*write)(); int pad2[5]; int (*setdate)(); } bup_t;
typedef struct { int w[3]; } name_t;
extern slot_t D_060c35f0[12];
extern name_t D_06031868;               /* "LOBOQUAKE__" */
extern bup_t *D_06000354;
extern void func_06013158(), func_06012fb8(), func_06012fe8();

static __inline__ short checksum(char *p, int n)
{
    short sum;

    n--;
    sum = 0;
    for (; n + 1; n--)
        sum += p[n];
    return sum;
}

/* write the save games to backup device dev */
int func_0603194c(int dev)
{
    dir_t d;
    date_t t;
    int year, month, day, hour, min;
    int i, r;

    for (i = 0; i < 12; i++) {
        slot_t *p = &D_060c35f0[i];

        p->sum = checksum(p->data, 112);
    }
    *(name_t *)d.name = D_06031868;
    strcpy(d.comment, "save games");
    d.lang = 1;
    func_06013158(&year, &month, &day, &hour, &min);
    t.year = year;
    t.month = month;
    t.day = day;
    t.hour = hour;
    t.min = min;
    d.date = D_06000354->setdate(&t);
    d.size = 1408;
    d.blocks = 22;
    func_06012fb8();
    r = D_06000354->write(dev, &d, D_060c35f0, 0);
    func_06012fe8();
    return r;
}
