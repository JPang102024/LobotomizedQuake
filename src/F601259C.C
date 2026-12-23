extern char D_06065f74[][256];

/* pixel width of a string in font page "page" (glyph widths + 1 px spacing) */
int func_0601259c(int page, unsigned char *s)
{
    int w = 0;

    while (*s) {
        w += D_06065f74[page][*s] + 1;
        s++;
    }
    return w - 1;
}
