#include "common.h"

#ifdef TARGET_PC
/* PC: a and b are addresses; the layout is TextSlot's (port_decls.h). */
typedef struct { uptr a; void *b; s32 pad[6]; } Ent;
_Static_assert(sizeof(Ent) == sizeof(TextSlot) && offsetof(Ent, b) == offsetof(TextSlot, image), "Ent's layout");
#else
typedef struct { s32 a; s32 b; s32 pad[5]; } Ent;
extern Ent *D_80091C84;
#endif
extern char D_45830[], D_45860[];
s32 func_80009E88(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C and func_8000A1BC */
void func_8000A1BC(s32);
void func_8000093C(s32);
#endif

s32 func_8000A358(s32 arg0, u16 arg1);

void func_8000A2F8(void);

void func_8000A280(void) {
#ifdef TARGET_PC
    Ent *e = (Ent *)D_80091C84;
#else
    Ent *e = D_80091C84;
#endif
    s32 i = 0;
    do {
        i++;
#ifdef TARGET_PC
        if (e->a == (uptr)-1) {
#else
        if (e->a == -1) {
#endif
            func_8000093C(e->b);
            e->b = 0;
            e->a = 0;
        }
        e++;
    } while (i < 0x80);
}

