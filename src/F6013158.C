typedef struct { unsigned char hi : 4, lo : 4; } bcd_t;
extern unsigned char *D_060ceca4;
#define BCD(x) (((x) >> 4) * 10 + ((x) & 15))

/* decode the SMPC real-time clock */
void func_06013158(int *year, int *wday, int *day, int *hour, int *min)
{
    unsigned char *p = D_060ceca4;
    bcd_t c;
    int y;

    c = *(bcd_t *)&p[6];
    y = c.hi * 1000 + c.lo * 100;
    c = *(bcd_t *)&p[5];
    *year = (unsigned char)(y + c.hi * 10 + c.lo + 68);
    *wday = p[4] & 15;
    *day = BCD(p[3]);
    *hour = BCD(p[2]);
    *min = BCD(p[1]);
}
