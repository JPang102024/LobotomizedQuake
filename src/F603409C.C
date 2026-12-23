extern int D_060648b8;
extern int D_06032454[8];
extern struct { short a, b; } D_06032478[8];
extern void func_0601d11c();

/* show the weapon in hand at rest, before it goes down */
void func_0603409c(void)
{
    switch (D_060648b8) {
    case 0: func_0601d11c(D_06032454[0], D_06032478[0].a, D_06032478[0].b); break;
    case 1: func_0601d11c(D_06032454[1], D_06032478[1].a, D_06032478[1].b); break;
    case 2: func_0601d11c(D_06032454[2], D_06032478[2].a, D_06032478[2].b); break;
    case 3: func_0601d11c(D_06032454[3], D_06032478[3].a, D_06032478[3].b); break;
    case 4: func_0601d11c(D_06032454[4], D_06032478[4].a, D_06032478[4].b); break;
    case 5: func_0601d11c(D_06032454[5], D_06032478[5].a, D_06032478[5].b); break;
    case 6: func_0601d11c(D_06032454[6], D_06032478[6].a, D_06032478[6].b); break;
    case 7: func_0601d11c(D_06032454[7], D_06032478[7].a, D_06032478[7].b); break;
    case 8: break;
    }
}
