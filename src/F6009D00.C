extern char D_06065890[3][64];
extern int D_06065950[3], D_06065960[3], D_0605be0c;

static __inline__ void scroll(void)
{
    func_06043f2c(D_06065890[0], D_06065890[1]);
    func_06043f2c(D_06065890[1], D_06065890[2]);
    D_06065890[2][0] = 0;
    D_06065950[0] = D_06065950[1];
    D_06065950[1] = D_06065950[2];
    D_06065960[0] = D_06065960[1];
    D_06065960[1] = D_06065960[2];
    D_0605be0c--;
}

/* add a message line (three at most) */
void func_06009d00(char *msg)
{
    if (msg) {
        if (D_0605be0c == 3)
            scroll();
        func_06043f2c(D_06065890[D_0605be0c], msg);
        D_06065950[D_0605be0c] = 0;
        D_06065960[D_0605be0c] = -func_0601259c(1, D_06065890[D_0605be0c]) / 2;
        D_0605be0c++;
    }
}
