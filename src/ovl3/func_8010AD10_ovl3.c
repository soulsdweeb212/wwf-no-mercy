#include "common.h"

#ifdef TARGET_PC
/* PC: the byte is +0x3 of row arg0 of the table at +0x128 of D_800A9478, reached through port_decls.h's MatchRules:
 * the N64 text reads it through an s32 declaration, past whose end a sanitizer does not let a read go. */
extern MatchRules D_800A9478;

u8 func_8010AD10_ovl3(s32 index) {
    return D_800A9478.unk128[index].unk3;
}
#else
extern s32 D_800A9478;

u8 func_8010AD10_ovl3(s32 arg0) {
    return *(((s8 *)&D_800A9478 + 0x12B) + (arg0 * 0xC));
}
#endif
