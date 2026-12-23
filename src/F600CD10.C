typedef struct { int a, b, c; } item_t;
extern item_t *D_060647a8[];
extern unsigned char D_06074a8a;
extern int D_06063d64, D_060c314c, D_06074b30, D_06074a34, D_06074b38, D_06074b5c, D_06074a04, D_06074bcc;
extern unsigned char *D_06074c68;
extern struct { short x, y; } D_0605befa;
extern char D_0600c694[];
extern void func_0603d618(), func_060121a4(), func_06043fd4();
extern void func_0600c698(), func_0600cac4(), func_0600c9d0(), func_0600c8bc(), func_0600c74c(), func_0600cbb0();

/* draw the status bar, or the level's totals in its place */
void func_0600cd3c(void)
{
    char s[2];
    char t[8];
    int a, b, c, d;

    if (D_06074a8a)
        return;
    s[1] = 0;
    if (D_060647a8[3][5].b) {
        D_06063d64 = 62;
        s[0] = 78;
        func_0603d618(D_0605befa.x, D_0605befa.y, s, 0, 64);
        func_0600c698();
    } else
        D_06063d64 = 70;
    if (D_060c314c) {
        s[0] = 80;
        func_0603d618(D_0605befa.x, D_0605befa.y + 8, s, 0, 64);
        a = D_06074b30;
        b = D_06074a34;
        c = D_06074b38;
        d = D_06074b5c;
        func_060121a4(-152, 92, 1, "Monsters");
        func_060121a4(-85, 92, 1, ":");
        func_06043fd4(t, D_0600c694, d);
        func_060121a4(-58 - func_0601259c(1, t), 92, 1, t);
        func_060121a4(-48, 92, 1, "/");
        func_06043fd4(t, D_0600c694, c);
        func_060121a4(-18 - func_0601259c(1, t), 92, 1, t);
        func_060121a4(-152, 100, 1, "Secrets");
        func_060121a4(-85, 100, 1, ":");
        func_06043fd4(t, D_0600c694, b);
        func_060121a4(-58 - func_0601259c(1, t), 100, 1, t);
        func_060121a4(-48, 100, 1, "/");
        func_06043fd4(t, D_0600c694, a);
        func_060121a4(-18 - func_0601259c(1, t), 100, 1, t);
        func_060121a4(22, 92, 1, "Time");
        func_060121a4(67, 92, 1, ":");
        func_06043fd4(t, D_0600c694, D_06074a04);
        func_060121a4(95 - func_0601259c(1, t), 92, 1, t);
        func_060121a4(99, 92, 1, ":");
        func_06043fd4(t, "%02d", D_06074bcc);
        func_0601259c(1, t);
        func_060121a4(105, 92, 1, t);
        a = func_0601259c(1, D_06074c68) / 2;
        func_060121a4(71 - a, 100, 1, D_06074c68);
    } else {
        s[0] = 79;
        func_0603d618(D_0605befa.x, D_0605befa.y + 8, s, 0, 64);
        func_0600cac4();
        func_0600c9d0();
        func_0600c8bc();
    }
    func_0600c74c();
    func_0600cbb0();
}
