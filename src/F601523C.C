typedef struct { char pad[12]; short a, b, c; } rec18_t;   /* 18 bytes */
extern int D_06063bfc;
extern rec18_t *D_060745b4;

/* ask for part i of the level to move; func_06014f00 carries it out */
void func_0601523c(int i, int da, int db, int dc)
{
    D_06063bfc = 1;
    D_060745b4[i].a += da;
    D_060745b4[i].b += db;
    D_060745b4[i].c += dc;
}
