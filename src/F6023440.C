#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
extern ent_t *D_06074a2c;
extern int D_060b14dc, D_060b1490;
extern vec_t D_060b14a0, D_060b14b0, D_060b14c0, D_060b14d0, D_060b14e0, D_060b1530;
extern int func_06013018(), func_0604b75c(), func_0604b710(), func_06014e10(), func_06036868(), func_06036734(), func_0603a714(), func_06039520();
extern void func_06036b00(), func_06036c94(), func_0603695c(), func_060375b0(), func_06013054(), func_0600ead8();

/* Chthon, the monster in the lava at the end of the first episode. Nothing the player fires hurts it:
   only the bolts between the two pillars do, and it takes three of them.
   What e + 24 says it is doing: 1 rising, 2 throwing fire, 3 to 5 being hit by the bolts, 6 dying.
   e + 50 and e + 51 say where the two pillars are (0 on the way, 1 and 2 the two ends),
   e + 52 that the bolts may hurt it again. */
void func_06023440(ent_t *me, int msg, int a)
{
    ent_t *e = me;
    int r = 0;

    switch (msg) {
    case 11:
        func_06036b00(e, a);
        break;
    /* signals from the level: the pillars, the button for the bolts, and the start */
    case 12:
        /* the player took the rune: rise */
        if (a == 0xfeeb) {
            func_06036d28(e, 1);
            e->info->flags &= ~128;
            e->f32 = D_06074a2c;
            func_0603683c(e, D_06074a2c);
            func_06036c94(e, 0);
        } else if (a == 5008)
            S8(e, 50) = 0;
        else if (a == 5003) {
            S8(e, 50) = 2;
            S8(e, 52) = 1;
        } else if (a == 5009)
            S8(e, 50) = 0;
        else if (a == 5002)
            S8(e, 50) = 1;
        else if (a == 5006)
            S8(e, 51) = 0;
        else if (a == 5005) {
            S8(e, 51) = 2;
            S8(e, 52) = 1;
        } else if (a == 5007)
            S8(e, 51) = 0;
        else if (a == 5004)
            S8(e, 51) = 1;
        /* the button (5001): bolts, if both pillars are at the same end; it only hurts at end 2 */
        else if (a == 5001) {
            if (*(unsigned short *)&S8(e, 50) == 0x101) {
                S16(e, 48) = 60;
                S32(e, 36) = (int)&D_060b14c0;
                S32(e, 40) = (int)&D_060b14d0;
                S32(e, 44) = (int)&D_060b1530;
            } else if (*(unsigned short *)&S8(e, 50) == 0x202) {
                if (!S8(e, 52))
                    /* already used, and the pillars have not moved since */
                    break;
                S8(e, 52) = 0;
                if (S16(e, 24) == 2) {
                    func_06036d28(e, 3);
                    func_06036c94(e, 2);
                }
                S16(e, 48) = 60;
                S32(e, 36) = (int)&D_060b14a0;
                S32(e, 40) = (int)&D_060b14e0;
                S32(e, 44) = (int)&D_060b14b0;
            }
        }
        break;
    case 5:
        func_0603695c(e);
        e->info->f76 = func_06013018(0x5a0000 - e->info->f32);
        break;
    case 0:
        /* draw the two bolts anew in every step, for 60 steps */
        if (D_060b14dc) {
            func_0602a810(D_060b14dc);
            D_060b14dc = 0;
        }
        if (D_060b1490) {
            func_0602a810(D_060b1490);
            D_060b1490 = 0;
        }
        if (S16(e, 48)) {
            S16(e, 48)--;
            D_060b14dc = func_0603a714(e->info->sect, S32(e, 44), S32(e, 36));
            D_060b1490 = func_0603a714(e->info->sect, S32(e, 44), S32(e, 40));
        }
        if (S16(e, 24) == 6)
            r = func_06014e10(e->info);
        else if (S16(e, 24)) {
            func_06015310(e->info);
            r = func_06014e10(e->info);
        }
        switch (S16(e, 24)) {
        case 0:
            break;
        case 1:
            if (r & 0x4000)
                func_06036d28(e, 2);
            break;
        /* hit by the bolts */
        case 3:
            if (r & 0x4000)
                func_06036d28(e, 4);
            break;
        case 4:
            if (r & 0x4000)
                func_06036d28(e, 5);
            break;
        /* one of its three lives less; after the last one tell the level (5011) */
        case 5:
            if (r & 0x4000) {
                S16(e, 28)--;
                func_06036d28(e, 2);
                S8(e, 53) = 1;
                if (!S16(e, 28)) {
                    func_060375b0(12, 5011, 0);
                    func_06036d28(e, 6);
                    func_06036c94(e, 3);
                }
            }
            break;
        /* throw fire with the left and the right hand in turn */
        case 2:
            if (r & 0x4000) {
                func_06036d28(e, 2);
                S8(e, 53) = 1;
            }
            if (r & 128) {
                vec_t v, d;
                int yaw, pitch;

                /* aim: from above its head to one side, and 9 degrees back to the middle */
                yaw = func_06013018(func_06036868(e, e->f32) + (-90 << 16));
                v = e->info->pos;
                v.y += 0x640000;
                if (S8(e, 53)) {
                    v.x += func_0604b75c(func_06013018(0xb40000 - e->info->f76)) * 128;
                    v.z += func_0604b710(func_06013018(0xb40000 - e->info->f76)) * 128;
                    yaw = func_06013018(yaw + (-9 << 16));
                    S8(e, 53) = 0;
                } else {
                    v.x += func_0604b75c(-e->info->f76) << 7;
                    v.z += func_0604b710(-e->info->f76) << 7;
                    yaw = func_06013018(yaw + (9 << 16));
                }
                pitch = func_06036734(&v, e->f32->info);
                func_06013054(yaw, pitch, &d);
                func_06039520(0, e->info->sect, &v, &d, 8, yaw, pitch, e);
                func_06036c94(e, 1);
            }
            func_0603683c(e, e->f32);
            break;
        /* sink and disappear */
        case 6:
            if (r & 0x4000) {
                func_0600ead8();
                func_06036d28(e, 7);
                e->info->flags |= 135;
                func_0602a810(me);
            }
            break;
        }
        break;
    }
}
