typedef struct { unsigned short a; short b; } hw_t;
extern hw_t D_0606b7e0[];

/* where picture place i is in video memory */
int func_06035ca8(int i)
{
    return D_0606b7e0[i].a;
}
