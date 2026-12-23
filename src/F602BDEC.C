#include "ENT.H"
typedef struct { short kind; short pad[7]; info_t *info; int pad2[16]; int line, order; int pad3[2], flags; int pad4[10]; } node_t;   /* 144 bytes */
#define S32(e, o) (*(int *)((char *)(e) + (o)))
extern node_t D_060b1550[485];
extern int func_0601287c(), func_0604c5c4();
extern void func_060156a4();

/* join two stops: each points at the other, with the direction between them */
static __inline__ void join(node_t *a, node_t *b)
{
    int x = b->info->pos.x - a->info->pos.x;
    int y = b->info->pos.y - a->info->pos.y;
    int z = b->info->pos.z - a->info->pos.z;
    int d = func_0601287c(x, y, z) << 16;

    if (d) {
        x = func_0604c5c4(x, d);
        y = func_0604c5c4(y, d);
        z = func_0604c5c4(z, d);
        S32(a, 28) = (int)b;
        S32(a, 36) = x;
        S32(a, 40) = y;
        S32(a, 44) = z;
        S32(b, 32) = (int)a;
        S32(b, 48) = -x;
        S32(b, 52) = -y;
        S32(b, 56) = -z;
    }
}

/* string the numbered stops of each line together */
void func_0602bdec(void)
{
    int order = 0, line = 0;
    node_t *back = 0, *prev = 0, *cur = 0, *e;
    int i;

    while (1) {
        for (i = 0, e = D_060b1550; i < 485; e++, i++) {
            if ((D_060b1550[i].kind == 256 || D_060b1550[i].kind == 258 || D_060b1550[i].kind == 260 || D_060b1550[i].kind == 262 || D_060b1550[i].kind == 264)
                && e->line == line && e->order == order) {
                if (order == 0)
                    back = e;
                cur = e;
                if (cur->flags & 4)
                    back = cur;
                func_060156a4(cur);
                break;
            }
        }
        if (i == 485) {
            if (prev)
                join(prev, back);
            cur = 0;
            prev = 0;
            line++;
            order = 0;
            back = 0;
            if (line > 4)
                break;
        } else {
            if (prev)
                join(prev, cur);
            prev = cur;
            order++;
            cur = 0;
        }
    }
}
