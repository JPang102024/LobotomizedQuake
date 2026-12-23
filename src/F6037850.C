typedef struct { int x, y, z; } vec_t;
typedef struct { vec_t pos; char pad[20]; int f32; } obj_t;
typedef struct { int pad[4]; obj_t *obj; char pad2[6]; char c26, c27; } a_t;
typedef struct { int f0; vec_t pos; int f16; char c20, c21; } b_t;

/* put a new thing where the level's list says */
void func_06037850(a_t *a, b_t *b)
{
    a->obj->pos = b->pos;
    a->obj->f32 = b->f16;
    a->c26 = b->c20;
    a->c27 = b->c21;
}
