#include "common.h"

typedef struct { s32 a; s32 b; s32 pad[5]; } Ent;
extern Ent *D_80091C84;
extern char D_45830[], D_45860[];
s32 func_80009E88(s32, s32);
void func_8000A1BC(s32);
void func_8000093C(s32);

/* func_8000A358 - name: textFree(text, flags)
 *
 * Frees the drawn text (text, flags) if the text table has it (func_8000A1BC); returns -1, or 0 when it has not.
 */
s32 func_8000A358(s32 arg0, u16 arg1) {
    s32 v = func_80009E88(arg0, arg1);
    if (v == 0) return 0;
    func_8000A1BC(v);
    return -1;
}



