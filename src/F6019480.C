typedef struct { char pad[16]; short idx; char pad2[6]; short flag; short pad3; } rec28_t;
typedef struct { char pad[40]; } obj40_t;
extern rec28_t *D_06063d80;
extern int D_06085770;
extern obj40_t *D_0607459c;

/* note that wall o must be drawn whole */
void func_06019480(obj40_t *o)
{
    D_06063d80[D_06085770].flag = -2;
    D_06063d80[D_06085770].idx = o - D_0607459c;
    D_06085770++;
}
