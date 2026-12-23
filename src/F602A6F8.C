#include "ENT.H"
typedef struct { ent_t e; char pad[144 - sizeof(ent_t)]; } slot_t;    /* 144 bytes */
extern slot_t D_060b1550[], *D_060b1540, *D_060c2620, *D_060c2624;
extern int D_0606a48c;
extern void func_0602a650();

/* set up the two active entity lists and the free list */
void func_0602a6f8(void)
{
    int i;

    func_0602a650();
    D_060b1540 = &D_060b1550[0];
    D_060c2620 = &D_060b1550[1];
    D_060c2624 = &D_060b1550[2];
    D_060b1540->e.next = 0;
    D_060c2620->e.next = 0;
    D_060b1540->e.prev = 0;
    D_060c2620->e.prev = 0;
    for (i = 3; i < 484; i++) {
        D_060b1550[i].e.kind = 0x2004;
        D_060b1550[i].e.next = (ent_t *)&D_060b1550[i + 1];
        D_060b1550[i].e.prev = (ent_t *)&D_060b1550[i - 1];
    }
    D_060c2624->e.prev = 0;
    D_060c2624->e.next = (ent_t *)&D_060b1550[3];
    D_060b1550[i].e.prev = (ent_t *)&D_060b1550[i - 1];
    D_060b1550[i].e.next = 0;
    D_060b1550[i].e.kind = 0x2004;
    D_0606a48c = 0;
}
