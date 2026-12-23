typedef struct { char pad[20]; int ang; char pad2[8]; short amp; } mover_t;
extern void func_06037694();

/* part of the level that floats up and down */
void func_0602896c(mover_t *m, int msg)
{
    if (msg == 0) {
        m->ang = func_06013018(m->ang + 0x30000);
        func_06037694(m, func_0604b710(m->ang) << (2 - m->amp));
    }
}
