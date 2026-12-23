typedef struct { char pad[75]; char arr[35]; char idx; } game_t;
extern game_t D_06074a40;
extern char D_06074a37, D_06074b33;
extern void func_06031b08(), func_0602d470();

/* save the game, with the secrets found in this level */
void func_0602d50c(void)
{
    D_06074a40.arr[D_06074a40.idx] = ((D_06074a37 & 15) << 4) | (D_06074b33 & 15);
    func_06031b08();
    func_0602d470();
}
