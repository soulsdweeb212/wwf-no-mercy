#include "common.h"

typedef struct { s32 a; s32 b; s32 pad[5]; } Ent;
#ifdef TARGET_PC
/* PC: the type of func_80009E88's definition (port_decls.h declares D_80091C84, func_8000A1BC and func_8000093C). */
TextSlot *func_80009E88(uptr, s32);
#else
extern Ent *D_80091C84;
extern char D_45830[], D_45860[];
s32 func_80009E88(s32, s32);
void func_8000A1BC(s32);
void func_8000093C(s32);
#endif

/* func_8000A358 - name: textFree(text, flags)
 *
 * Frees the drawn text (text, flags) if the text table has it (func_8000A1BC); returns -1, or 0 when it has not.
 */
#ifdef TARGET_PC
/* PC: arg0 is a text: its address, or a number with bit 30 set (port_decls.h, TEXT_IS_NUMBER), as wide as a
 * pointer. The slot that func_80009E88 finds is a pointer, an s32 on the N64. */
s32 func_8000A358(uptr arg0, u16 arg1) {
    TextSlot *slot = func_80009E88(arg0, arg1);

    if (slot == NULL) {
        return 0;
    }
    func_8000A1BC(slot);
    return -1;
}
#else
s32 func_8000A358(s32 arg0, u16 arg1) {
    s32 v = func_80009E88(arg0, arg1);
    if (v == 0) return 0;
    func_8000A1BC(v);
    return -1;
}



#endif
