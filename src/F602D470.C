/* the save slot page of the menu: name each slot after the level saved in it */
typedef struct { int type, value; char *text; } item_t;
extern item_t *D_060647a8[];
extern char *D_060646a4;
extern char *func_0602d080();
extern char *func_060317d4();

/* the pages for loading and saving: name each line after the level saved there */
void func_0602d470(void)
{
    int i;
    char *s;

    for (i = 0; i < 12; i++) {
        s = func_060317d4(i);
        if (s) {
            D_060647a8[1][i].text = func_0602d080(s[110]);
            D_060647a8[1][i].value = (int)s;
        } else {
            D_060647a8[1][i].text = D_060646a4;
            D_060647a8[1][i].value = (int)s;
        }
        D_060647a8[1][i].type = 1;
    }
}
