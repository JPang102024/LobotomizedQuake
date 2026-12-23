typedef struct { int a, b, c; } st_t;

/* ask the disc drive for its state: the track, probably */
int func_06016240(void)
{
    st_t st;

    func_0604e1b4(&st);
    return st.c;
}
