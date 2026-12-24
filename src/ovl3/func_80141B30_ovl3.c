#include "common.h"

typedef struct Obj {
    char pad0[2];
    s8 unk2;
} Obj;

#ifdef TARGET_PC
/* PC: D_8015B898 holds the address of a heap block (func_80140A90_ovl3 takes it: a costume's parts, 3 bytes each), an
 * s32 on the N64; func_80141A78_ovl3's definition takes it and returns the address of one part, both as s8 *. */
extern s8 *D_8015B898;

s8 *func_80141A78_ovl3(s32 arg0, s8 *arg1);
#else
extern s32 D_8015B898;

Obj *func_80141A78_ovl3(s32, s32);
#endif

/* func_80141B30_ovl3 - name: costumeExtraColour()
 *
 * Returns byte 2 of part 0xD of the looks D_8015B898 (func_80141A78_ovl3: 3 bytes a part).
 */
s8 func_80141B30_ovl3(void) {
#ifdef TARGET_PC
    /* PC: byte 2 of the part (this file's Obj.unk2), through the s8 * that func_80141A78_ovl3 returns. */
    s8 *part = func_80141A78_ovl3(0xD, D_8015B898);
    return part[2];
#else
    return func_80141A78_ovl3(0xD, D_8015B898)->unk2;
#endif
}
