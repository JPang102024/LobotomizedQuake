extern int D_06074cb4;

static __inline__ int skill_file(void)
{
    switch (D_06074cb4 & 15) {
    case 0: return 0;
    case 3: return 1;
    case 2: return 2;
    case 1: return 3;
    }
    return 0;
}

int func_060347b8(void)
{
    int r;

    r = 0;
    r = skill_file();
    return r;
}
