#include "ENT.H"
#include "READ16.H"
typedef struct { int n; int x, y, z, ang; char a, b; } parm_t;
typedef struct { short kind, at; } item_t;
typedef struct { ent_t e; int pad[11]; } slot_t;       /* 144 bytes */
extern item_t *D_06074574;
extern slot_t D_060b1550[];
extern ent_t *D_060b1540, *D_060c2620, *D_06074a2c, *func_0601e514();
extern info_t *D_06074b74;
extern int D_060745a4;
extern void func_06013478();
extern int func_06028f2c(int, int, short, short);
extern int func_0602911c(int, int, short, short);

/* the next 4 bytes of the list, as one number */
static __inline__ int read32(void)
{
    int v;

    v = (D_06074594[D_0606a490] << 24) | ((unsigned char)D_06074594[D_0606a490 + 1] << 16) | ((unsigned char)D_06074594[D_0606a490 + 2] << 8) | (unsigned char)D_06074594[D_0606a490 + 3];
    D_0606a490 += 4;
    return v;
}

/* stand the things in a list on the floor, unless they are more than 3 units above it */
static __inline__ void settle(ent_t *list)
{
    ent_t *e;
    info_t *o;
    int d;

    for (e = list->next; e; e = e->next) {
        if (e->type == 1 || e->type == 5) {
            o = e->info;
            if (o) {
                d = o->radius - func_0601261c(o->sect, o);
                if (d > (-3 << 16)) {
                    o->pos.y += d;
                    o->s72 = o->sect;
                    o->flags |= 0x800000;
                }
            }
        }
    }
}

/* Make everything that the level's list asks for: monsters, items, doors, lifts, triggers.
   D_06074574 says what kind each thing is, and where in the data its settings start. Each kind has
   its own maker function, which reads as many settings as it needs. */
void func_0602abd8(void)
{
    parm_t p;
    int i, j, a, b, c, d;
    info_t *o;

    /* the player first (kind 13), because other things look for the player */
    for (i = 0; i < D_060745a4; i++) {
        if (D_06074574[i].kind == 13) {
            D_0606a490 = D_06074574[i].at;
            D_06074a2c = func_0601e514(read16(), 1);
            D_06074b74 = D_06074a2c->info;
            break;
        }
    }
    D_0606a490 = 0;
    for (i = 0; i < D_060745a4; i++) {
        if (D_06074574[i].at == -1)
            continue;
        D_0606a490 = D_06074574[i].at;
        switch (D_06074574[i].kind) {
        /* a sound that plays now and then */
        case 155:
            func_0603bdcc();
            break;
        /* lifts and platforms, wall buttons, counters, triggers and switches */
        case 146:
            func_0603b3a8(read16());
            break;
        case 148 ... 154:
            func_0603bae8(D_06074574[i].kind);
            break;
        case 147:
            func_0603b780();
            break;
        case 92:
            func_06038b30();
            break;
        case 169 ... 172:
            func_060387ec(D_06074574[i].kind);
            break;
        /* fixed guns */
        case 166 ... 168:
            func_0602a508(D_06074574[i].kind);
            break;
        /* teleporters */
        case 164:
            func_06029cc0();
            break;
        /* a secret place that keeps an item */
        case 165:
            func_0602a07c();
            break;
        /* the player again: skip the settings */
        case 13:
            {
                int j;

                for (j = 0; j < 5; j++)
                    read16();
            }
            break;
        /* a small monster that waits, and bursts when the player comes near */
        case 81:
            func_06028180(read16());
            break;
        /* the talking head */
        case 67:
            a = read16();
            b = read16();
            func_06038588(a, b);
            break;
        /* the way out of the level, then a wall that opens for the player with the rune */
        case 68:
            func_060298f0(read16());
            break;
        case 66:
            func_060294b8(read16());
            break;
        case 60:
            func_060292e4(read16());
            break;
        /* platforms between two heights */
        case 50:
        case 62:
        case 63:
            a = read16();
            b = read16();
            c = read16();
            func_06028f2c(a, D_06074574[i].kind, b, c);
            break;
        case 64:
            a = read16();
            b = read16();
            c = read16();
            func_0602911c(a, D_06074574[i].kind, b, c);
            break;
        /* doors; 54 to 57 need a key */
        case 49:
        case 54 ... 58:
            func_060287bc(D_06074574[i].kind, read16());
            break;
        case 59:
            func_060288f4(read16());
            break;
        case 61:
            func_06037b78(read16());
            break;
        case 53:
            func_0603902c(read16());
            break;
        /* a floor that drops */
        case 52:
            func_06028c3c(read16());
            break;
        case 51:
            func_060289c0(read16());
            break;
        /* monsters: rotfish, scrag, vore, grunt, fiend, Shub-Niggurath, Chthon, spawn, zombie,
           death knight, knight, ogre, enforcer, dog, shambler */
        case 23:
            func_0602aa50(&p);
            func_0601fd00(&p);
            break;
        case 37:
            func_0602aa50(&p);
            func_06020e00(&p);
            break;
        case 16:
            func_0602aa50(&p);
            func_0602214c(&p);
            break;
        case 243:
            func_0602aa50(&p);
            func_06022824(&p);
            break;
        case 253:
            func_0602aa50(&p);
            func_06022f38(&p);
            break;
        case 252:
            func_0602aa50(&p);
            func_06023340(&p);
            break;
        case 251:
            func_0602aa50(&p);
            func_06023938(&p);
            break;
        case 250:
            func_0602aa50(&p);
            func_06023fd0(&p);
            break;
        case 249:
            func_0602aa50(&p);
            func_06024508(&p);
            break;
        case 248:
            func_0602aa50(&p);
            func_06024cc0(&p);
            break;
        case 247:
            func_0602aa50(&p);
            func_06025394(&p);
            break;
        case 246:
            func_0602aa50(&p);
            func_06025adc(&p);
            break;
        case 245:
            func_0602aa50(&p);
            func_060261f8(&p);
            break;
        case 244:
            func_0602aa50(&p);
            func_060268fc(&p);
            break;
        case 242:
            func_0602aa50(&p);
            func_06027060(&p);
            break;
        /* torches and flames */
        case 109 ... 124:
            func_0602aa50(&p);
            func_06027eb0(&p, D_06074574[i].kind);
            break;
        /* boxes that break open when they are shot */
        case 89:
        case 90:
            func_06038eb8(read16(), D_06074574[i].kind);
            break;
        /* something from an earlier game? skipped */
        case 100:
            D_0606a490 += 10;
            break;
        /* a camera for the title screen and the end of a level */
        case 254:
            func_0602aa50(&p);
            func_0603794c(&p);
            break;
        /* items to pick up */
        case 0 ... 12:
        case 24 ... 29:
        case 44 ... 48:
        case 69:
        case 70:
        case 74:
        case 88:
        case 93:
        case 94:
        case 98:
        case 99:
        case 101 ... 108:
        case 125 ... 145:
        case 205 ... 226:
            func_0602aa50(&p);
            func_060277a4(&p, D_06074574[i].kind);
            break;
        case 231:
            a = read16();
            b = read16();
            c = read16();
            d = read16();
            func_06027c00(a, b << 16, c << 16, d << 16, D_06074574[i].kind);
            D_0606a490 += 2;
            break;
        /* things that can be pushed, then doors and buttons that want a key */
        case 255:
        case 257:
        case 259:
        case 261:
        case 263:
            func_0602aa50(&p);
            func_0603a490(&p, D_06074574[i].kind);
            break;
        case 256:
        case 258:
        case 260:
        case 262:
        case 264:
            func_0602aa50(&p);
            func_0603a03c(&p, D_06074574[i].kind);
            break;
        /* a pad that throws the player */
        case 97:
            func_0602aa50(&p);
            func_06039e30(&p);
            break;
        case 230:
            func_0601e630(read16());
            break;
        /* scenery and marked places; these have more settings of their own */
        case 38:
        case 232 ... 240:
            func_0602aa50(&p);
            a = read32();
            b = read32();
            c = read32();
            func_0603d278(D_06074574[i].kind, &p, a, b, c, D_06074594 + D_0606a490);
            if (D_06074574[i].kind == 232 || D_06074574[i].kind == 233)
                j = 0;
            break;
        /* master of the arena */
        case 71:
            func_0602aa50(&p);
            func_0603c880(&p);
            break;
        }
    }
    func_06013478();
    /* put these on the floor whatever their height */
    for (j = 0; j < 485; j++) {
        if (D_060b1550[j].e.kind != 0x2004 && (D_060b1550[j].e.kind == 251 || D_060b1550[j].e.kind == 68 || D_060b1550[j].e.kind == 46 || D_060b1550[j].e.kind == 28 || D_060b1550[j].e.kind == 29 || D_060b1550[j].e.kind == 47 || D_060b1550[j].e.kind == 2 || D_060b1550[j].e.kind == 11 || D_060b1550[j].e.kind == 48 || D_060b1550[j].e.kind == 12 || D_060b1550[j].e.kind == 7 || D_060b1550[j].e.kind == 9 || D_060b1550[j].e.kind == 44)) {
            o = D_060b1550[j].e.info;
            o->pos.y += o->radius - func_0601261c(o->sect, o);
        }
    }
    settle(D_060b1540);
    settle(D_060c2620);
}
