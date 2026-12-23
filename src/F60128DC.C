typedef struct { int x, y, z; } vec_t;
extern int func_0604c584();
extern void func_06013248(), func_0603495c(), func_0603ddc8(), func_0604bef4(), func_06040054(), func_06034b44(), func_06035680();
extern void func_06035514(), func_060121a4(), func_06035cb8(), func_0603de80();

/* something went wrong: bounce the file name and line number around the screen for ever */
void func_060128f8(char *file, int line)
{
    vec_t pos[5], vel[5];
    char *s[5] = { 0, 0, "Write", "This", "Down" };
    char buf[160];
    unsigned short i;

    s[1] = file;
    func_06013248(1);
    func_0603495c(1000, 8, 1000, 240, 0x8000);
    func_06011e20(0, 7);
    func_0603ddc8(1);
    func_0604bef4(0x8000, 0, 0, 319, 239);
    for (i = 0; i < 5; i++) {
        pos[i].x = (func_0604c584() & 0xfffff) + 0x8c0000;
        pos[i].y = (func_0604c584() & 0xfffff) + 0x640000;
        vel[i].x = (func_0604c584() & 0x7ffff) - 0x3ffff;
        vel[i].y = (func_0604c584() & 0x7ffff) - 0x3ffff;
    }
    while (1) {
        func_06040054(0, 260, 0, 0, 0);
        func_06034b44();
        func_06035680();
        func_06035514(0, 0);
        for (i = 0; i < 5; i++) {
            if (pos[i].x < 0 && vel[i].x < 0)
                vel[i].x = -vel[i].x;
            if (pos[i].y < 0 && vel[i].y < 0)
                vel[i].y = -vel[i].y;
            if (pos[i].x > 0x12c0000 && vel[i].x > 0)
                vel[i].x = -vel[i].x + (vel[i].x >> 3);
            if (pos[i].y > 0xc80000 && vel[i].y > 0)
                vel[i].y = -vel[i].y + (vel[i].y >> 3);
            pos[i].x += vel[i].x;
            pos[i].y += vel[i].y;
            vel[i].y += 0x1000;
            if (i)
                func_060121a4(pos[i].x >> 16, pos[i].y >> 16, 1, s[i]);
            else {
                func_06043fd4(buf, "%d", line);
                func_060121a4(pos[0].x >> 16, pos[0].y >> 16, 1, buf);
            }
        }
        func_06035cb8();
        func_0603de80();
    }
}
