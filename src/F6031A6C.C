typedef struct { char pad[112]; short active; short pad2; } slot_t;   /* 116 bytes */
extern int D_0606b724;
extern slot_t D_060c35f0[];

/* is there any saved game? */
int func_06031a6c(void)
{
    int i;

    if (D_0606b724 < 0)
        return 0;
    for (i = 0; i < 12; i++)
        if (D_060c35f0[i].active)
            return 1;
    return 0;
}
