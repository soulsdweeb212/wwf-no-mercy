#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
#else
typedef struct Part {
    char pad0[0x62];
    s16 unk62;
    char pad64[0x24];
} Part;                                 /* 0x88 */
#endif

#ifdef TARGET_PC
/* PC: D_80159BD4 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80159BD4 (D_80158360[20].unk14)
#else
extern Part *D_80159BD4;
#endif

void func_80134314_ovl3(s32);

void func_8013437C_ovl3(void) {
    s32 i;
    Part *part;

    part = D_80159BD4;
    for (i = 0; i < 4; i++, part++) {
        part->unk62 = 1;
        func_80134314_ovl3(i);
    }
}
