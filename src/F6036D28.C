typedef struct { char pad[40]; int f40; char pad2[26]; short pitch; } chan_t;
typedef struct { short id; short pad; int pad4[3]; chan_t *ch; short *tab; short cur; } voice_t;
extern short *D_060b0a20;

/* do something else: n is the new stage; start its first picture */
void func_06036d28(voice_t *v, int n)
{
    v->cur = n;
    v->ch->pitch = D_060b0a20[v->id] + (v->tab[n] & 0x7fff);
    v->ch->f40 = 0;
}
