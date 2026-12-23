extern unsigned char D_06074a8a;
extern char D_06074aae;
extern int D_06074a40[];

/* which picture to show while the next level loads? D_06074a8a is that level, D_06074aae the last one */
static __inline__ int track(void)
{
    if (!((unsigned)D_06074a8a > 34)) {
        switch (D_06074a8a) {
        case 0:
            if (D_06074aae == 55 || D_06074aae == 33)
                return 13;
            return 0;
        case 1:
            switch (D_06074aae) {
            case 0:
            default:
                return 15;
            case 8:
                return 6;
            case 14:
                return 7;
            case 20:
                return 8;
            case 27:
                return 9;
            }
        case 2:
        case 9:
        case 15:
        case 21:
            if (D_06074a40[7] & 0x400)
                return 1;
            else
                return 15;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            return 2;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            return 3;
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
            return 4;
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
            return 5;
        case 28:
        case 29:
        case 30:
        case 31:
            return 14;
        case 32:
        case 33:
        case 34:
            return 12;
        }
    } else
        return 12;
}

/* which picture to show while the next level loads */
int func_0602d090(void)
{
    return track();
}
