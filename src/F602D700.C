typedef struct { int x, y, z; } vec_t;
typedef struct { int pad[3]; vec_t *v; } outer_t;   /* v at +0x0c */
extern outer_t D_060647a8;

/* the stereo setting */
int func_0602d700(void)
{
    return D_060647a8.v[4].y;
}
