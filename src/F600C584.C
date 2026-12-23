extern void func_0601601c(), func_060348a8(), func_0603de80(), func_06012f80();
extern unsigned char *func_06012f6c();

/* load a 320x240 picture and show it in both frame buffers */
void func_0600c584(int f)
{
    int h, w;
    unsigned short pal[256];
    unsigned char *buf;
    int x, y;

    func_0601601c(f, pal, 512);
    func_0601601c(f, &w, 4);
    func_0601601c(f, &h, 4);
    buf = func_06012f6c(1, 0x12c00);
    func_0601601c(f, buf, 0x12c00);
    func_060348a8(0, 0);
    for (y = 0; y < 240; y++)
        for (x = 0; x < 320; x++)
            *(short *)(0x25c80000 + (y * 1024 + x * 2)) = pal[buf[y * 320 + x]];
    func_0603de80();
    for (y = 0; y < 240; y++)
        for (x = 0; x < 320; x++)
            *(short *)(0x25c80000 + (y * 1024 + x * 2)) = pal[buf[y * 320 + x]];
    func_0603de80();
    func_06012f80(buf);
}
