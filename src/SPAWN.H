/* entity spawn parameters (func_0602aa50) and by-offset access to the monsters' private fields */
typedef struct { int sect; vec_t pos; int ang; char flags, link; } parm_t;
#define S8(e, o)  (*(char *)((char *)(e) + (o)))
#define S16(e, o) (*(short *)((char *)(e) + (o)))
#define S32(e, o) (*(int *)((char *)(e) + (o)))
extern int D_06064950;                  /* next entity number */
extern void func_06037850();            /* copy position, angle and links from the parameters */
