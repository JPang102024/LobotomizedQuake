/* 0x06015fc0 -- pass a global handle to two routines, then clear it */
extern int D_06068158;
extern int func_0604d17c(int);
extern void func_0604cad8(int);

/* close the open file */
void func_06015fc0(void)
{
    func_0604d17c(D_06068158);
    func_0604cad8(D_06068158);
    D_06068158 = 0;
}
