extern volatile int D_0606b7d0;
extern void func_06034704();

/* copy 32 bytes (16 colours) to colour table n */
void func_06034b14(int n, int b)
{
    int vram;

    func_06034704(b, D_0606b7d0 + ((n << 5) + (vram = 0x25c00000)), 32);
}
