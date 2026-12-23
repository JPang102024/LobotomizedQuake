#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern int D_060c314c, D_060647e4, D_060c3150, D_060c3144, D_060c35e0;
extern volatile int D_06057394;
extern int D_060c3130[5], D_06064794[5];
extern void func_0602dabc(), func_0600acf8(), func_0601df28(), func_0601664c(), func_0601e204();
extern void func_06016674(), func_0601e270();

/* enter / leave the pause menu */
void func_0602d630(int on)
{
    int i;

    if (on) {
        D_060c314c = 0;
        D_060647e4 = 0;
        D_060c3150 = 0;
        D_060c3144 = D_06057394 + 6;
        D_060c35e0 = D_06057394 + 15;
        for (i = 0; i < 5; i++) {
            if (D_060c3130[i] < 0)
                D_060c3130[i] = 0;
            if (D_060c3130[i] > D_06064794[i])
                D_060c3130[i] = D_06064794[i];
        }
        D_060c314c = 1;
        func_0602dabc(0);
        func_0600acf8(0);
        func_0601df28(0, D_060b0a40[4] + 1);
        func_0601664c();
        func_0601e204();
    } else {
        D_060c314c = 0;
        func_0600acf8(1);
        func_06016674();
        func_0601e270();
    }
}
