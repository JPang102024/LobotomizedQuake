/* Shared shapes seen across the game code. Field names are offsets until their meaning is known. */
typedef struct { int x, y, z; } vec_t;

typedef struct {
    vec_t pos;                  /*  0 */
    vec_t vel;                  /* 12 */
    int radius, radius2;        /* 24 */
    int f32, f36, f40;          /* 32 */
    void *next;                 /* 44 */
    int f48, f52, f56;          /* 48 */
    int flags;                  /* 60 */
    short s64, s66, sect, s70, s72, s74;    /* 64 */
    int f76, f80, f84, f88;     /* 76 */
} info_t;

typedef struct ent {
    short kind, type;           /*  0 */
    struct ent *next, *prev;    /*  4 */
    void (*think)();            /* 12 */
    info_t *info;               /* 16 */
    int f20, f24, f28;          /* 20 */
    struct ent *f32;            /* 32 */
    short path[9];              /* 36 */
    short state;                /* 54 */
    int f56, f60, f64, f68, f72, f76, f80, f84, f88, f92, f96;
} ent_t;

typedef struct { short a, b, x, y, z, pad, first, last, pad2[6]; } sector_t;   /* 28 bytes */
typedef struct { short obj, first, last; short pad[6]; } area_t;        /* 18 bytes */
typedef struct { int rect, f4; short s8; char c10, c11, c12, c13, pad[2]; } pic_t;   /* 16 bytes */
typedef struct { short a, b, c, d; } v8_t;
