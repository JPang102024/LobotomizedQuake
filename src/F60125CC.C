extern char D_06065f74[][256];

/* how wide letter "cell" is in font "page" */
int func_060125cc(int page, unsigned char cell)
{
    return D_06065f74[page][cell];
}
