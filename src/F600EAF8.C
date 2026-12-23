typedef struct { char pad[16]; short flags; char pad2[9]; char group; } obj_t;   /* 28 bytes */
extern int D_06074b30, D_06074a34, D_06074578;
extern obj_t *D_060745b8;
typedef struct { char pad[75]; char arr[35]; char idx; } game_t;
extern game_t D_06074a40;
extern char D_06074b33;

/* count triggered objects and fire every object of the same group */
void func_0600eaf8(void)
{
    int i, j;

    D_06074b30 = 0;
    D_06074a34 = 0;
    for (i = 0; i < D_06074578; i++) {
        if (!(D_060745b8[i].flags & 0x200))
            continue;
        if (!(D_060745b8[i].flags & 0x400)) {
            D_06074b30++;
            D_060745b8[i].flags |= 0x400;
            if (D_060745b8[i].group)
                for (j = i; j < D_06074578; j++)
                    if (D_060745b8[j].group == D_060745b8[i].group)
                        D_060745b8[j].flags |= 0x400;
        }
    }
    D_06074a40.arr[D_06074a40.idx] = D_06074b33;
}
