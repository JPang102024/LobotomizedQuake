#include "PAD.H"
extern char *D_06064b58[];
typedef struct { int f0; int pad[6]; int f28; char pad2[78]; char c110; } pl_t;
extern pl_t D_06074a40;
extern char D_06074a98[];

/* name of the spoken line for the current game state */
void func_06037c68(char *dst)
{
    int n = 1;
    char *lang = D_06064b58[func_060347b8()];

    switch (func_060130ec(D_06074a40.f28 & 63, 7)) {
    case -1: break;
    case 0: n = 3; break;
    case 1: n = 4; break;
    case 2: n = 6; break;
    case 3: break;
    case 4: n = 10; break;
    case 5: n = D_06074a98[0] & 4 ? 12 : 11; break;
    }
    if (D_06074a40.c110 != 3) {
        if ((D_06074a40.f0 & 0xff0000) == 0xff0000)
            n = 14;
        else
            n = 13;
    }
    func_06043fd4(dst, "SP_%s%02d.LIP", lang, n);
}
