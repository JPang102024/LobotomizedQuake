typedef struct { char pad[56]; int a, b, c; } hdr_t;
extern void func_0601601c(), func_0603ce1c();

/* read the head of the level file, then load what it says */
void func_0603d3e0(int f)
{
    hdr_t h;

    func_0601601c(f, &h, sizeof h);
    func_0603ce1c(h.a, h.b, h.c);
}
