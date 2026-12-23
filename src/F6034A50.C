/* allocate VDP1 texture memory for sprite i: w x h, size bytes (32-byte aligned) */
typedef struct { unsigned short addr; unsigned short size; } tex_t;
extern tex_t D_0606b7e0[];
extern int D_060c3df0;

/* give picture place i a piece of video memory, for w by h dots */
void func_06034a50(int i, int w, int h, int size)
{
    D_0606b7e0[i].addr = D_060c3df0 >> 3;
    D_060c3df0 = (D_060c3df0 + size + 31) & ~31;
    D_0606b7e0[i].size = ((w >> 3) << 8) | h;
}
