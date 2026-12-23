typedef struct { unsigned char b0, b1, b2, b3; int b, c; } st_t;

/* ask the disc drive what it is doing */
int func_06016258(void)
{
    st_t st;

    func_0604e1b4(&st);
    return st.b0;
}
