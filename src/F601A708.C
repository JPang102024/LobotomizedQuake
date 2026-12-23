#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
typedef struct { char pad[60]; } vis_t;
typedef struct { char pad[16]; short sect; char pad2[6]; short s24, s26; } out_t;   /* 28 bytes */
extern int D_06085770, D_060a178c, D_060a1134;
extern vis_t *D_060a0190[], D_060a1f90[];
extern out_t *D_06063d80;
extern void func_06019a48();

/* slave CPU: transform the visible sectors, back to front */
void func_0601a708(void)
{
    int i;

    *(volatile char *)0xfffffe92 = 16;
    *(volatile char *)0xfffffe92 = 1;
    D_06085770 = 0;
    for (i = D_060a178c; i >= 0; i--) {
        func_06019a48(D_060a0190[i] - D_060a1f90, D_060a1134, 1);
        D_06063d80[D_06085770].s24 = -1;
        D_06063d80[D_06085770].sect = D_060a0190[i] - D_060a1f90;
        D_06085770++;
    }
}
