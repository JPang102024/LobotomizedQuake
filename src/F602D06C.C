typedef struct { int a; char c; char pad[3]; } rec8_t;
extern rec8_t D_06064070[];

/* which names the keys of level i have: 0 key, 1 runekey, 2 keycard */
int func_0602d06c(int i)
{
    return D_06064070[i].c;
}
