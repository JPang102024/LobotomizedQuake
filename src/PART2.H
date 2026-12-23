/* effect/particle record seen as screen data (44 bytes) */
typedef struct {
    int type, x, y;
    short s12, s14, s16, s18, s20, s22;
    char pad[20];
} spart_t;
extern int D_0606b4b4;
extern spart_t D_060c3270[];
