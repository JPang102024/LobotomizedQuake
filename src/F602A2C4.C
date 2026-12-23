#include "ENT.H"
#include "SPAWN.H"
typedef struct { short a[8], flags, pad[5]; } sect_t;     /* 28 bytes */
extern sect_t *D_060745b8;
extern info_t *D_06074b74;
extern short D_060b1270[], *D_060b09fc;
extern v8_t *D_060b0a2c;
extern int func_0601282c(), func_06013018(), func_0602c500(), func_06036734(), func_0601ecf8();
extern void func_0601df28();
#define V(e, o) (*(vec_t *)((char *)(e) + (o)))

/* fixed gun: when the player is in the lit area, fire along its aim */
void func_0602a2c4(ent_t *e, int msg)
{
    vec_t a, b, c, d, at;
    int sect;

    if (msg)
        return;
    if (S16(e, 124)) {
        S16(e, 124)--;
        return;
    }
    if (S16(e, 18))
        return;
    switch (e->kind) {
    case 167:
    case 168:
        break;
    default:
        return;
    }
    if (!(D_060745b8[D_06074b74->sect].flags & 16))
        return;
    a.x = S32(e, 44) + S32(e, 32);
    a.y = S32(e, 48) + S32(e, 36);
    a.z = S32(e, 52) + S32(e, 40);
    b.x = S32(e, 32) * 40;
    b.y = S32(e, 36) * 40;
    b.z = S32(e, 40) * 40;
    c.x = 0;
    c.y = 0;
    c.z = 0;
    d.x = S32(e, 32);
    d.y = S32(e, 36);
    d.z = S32(e, 40);
    if (!(func_0602c500(0, &d, &a, S16(e, 22), &at, &sect) & 0x80000))
        return;
    if (e->kind == 167) {
        func_0601df28(0, D_060b1270[77]);
        func_0601ecf8(S16(e, 22), &a, &b, 0, func_06013018(func_0601282c(S32(e, 32), -S32(e, 40)) + 0x5a0000),
                      0x500000, 77, 9, 0, 0, 0, 0);
    } else {
        func_0601df28(0, D_060b0a2c[D_060b09fc[10]].c);
        func_0601ecf8(S16(e, 22), &a, &b, 0, func_06013018(func_0601282c(S32(e, 32), -S32(e, 40)) + 0x5a0000),
                      func_06013018(func_06036734(&c, &d) - 0xa0000), 18, 9, 0, 0, 0, 0);
    }
    S16(e, 124) = 16;
}
