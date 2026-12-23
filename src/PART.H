/* effect/particle record, 44 bytes, at D_060c3270; count in D_0606b4b4 */
typedef struct {
    int type;           /* +0x00 */
    int x, y;           /* +0x04 +0x08  (16.16) */
    int f12, f16, f20;
    int f24, f28, f32, f36, f40;
} part_t;
extern part_t D_060c3270[];
extern int D_0606b4b4;
