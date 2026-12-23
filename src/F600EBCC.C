#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
typedef struct { char pad[16]; short flags; char pad2[9]; char group; } sec_t;
extern sec_t *D_060745b8;
extern int D_06074578, D_06074a34, D_06074b30, D_06074bd0;
extern struct { char pad[75]; char found[35]; char level; } D_06074a40;
extern char D_06074ab0[], D_0600a2b8[];
extern void func_0601df28();

static __inline__ void centre(char *s)
{
    if (s) {
        func_06043f2c(D_06074ab0, s);
        D_06074bd0 = 240;
    }
}

/* the player found secret sector n */
void func_0600ebcc(int n)
{
    int i;

    if (D_06074a34 < D_06074b30) {
        D_06074a34++;
        D_06074a40.found[D_06074a40.level] = (D_06074a34 << 4) | D_06074b30;
    }
    centre(D_0600a2b8);
    func_0601df28(0, D_060b0a40[1] + 20);
    D_060745b8[n].flags &= ~0x400;
    if (D_060745b8[n].group)
        for (i = 0; i < D_06074578; i++)
            if (D_060745b8[i].group == D_060745b8[n].group)
                D_060745b8[i].flags &= ~0x400;
}
