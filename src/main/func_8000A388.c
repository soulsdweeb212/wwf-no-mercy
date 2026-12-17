#include "common.h"

/* identical to func_8000A358 (matched), with its names changed by decompdecomp */
typedef struct { s32 a; s32 b; s32 pad[5]; } Ent;
#ifdef TARGET_PC
/* PC: the types of the definitions of func_80009E88 and func_8000A220 (port_decls.h declares D_80091C84 and
 * func_8000093C). */
TextSlot *func_80009E88(uptr, s32);
void func_8000A220(uptr *);
#else
extern Ent *D_80091C84;
extern char D_45830[], D_45860[];
s32 func_80009E88(s32, s32);
void func_8000A220(s32);
void func_8000093C(s32);
#endif

/* func_8000A388 - name: textFreeLater(text, flags)
 *
 * As func_8000A358, but only marks the slot for func_8000A280 to free (func_8000A220).
 */
#ifdef TARGET_PC
/* PC: as func_8000A358: arg0 is a text, as wide as a pointer, and the slot is a pointer. func_8000A220 takes the
 * slot's first word, its text (TextSlot's text). */
s32 func_8000A388(uptr arg0, u16 arg1) {
    TextSlot *slot = func_80009E88(arg0, arg1);

    if (slot == NULL) {
        return 0;
    }
    func_8000A220(&slot->text);
    return -1;
}
#else
s32 func_8000A388(s32 arg0, u16 arg1) {
    s32 v = func_80009E88(arg0, arg1);
    if (v == 0) return 0;
    func_8000A220(v);
    return -1;
}



#endif
