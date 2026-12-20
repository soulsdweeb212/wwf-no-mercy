#include "common.h"

#ifdef TARGET_PC
/* PC: the slots are port_decls.h's MatchSlot, the table at +0x128 of D_800A9478 (MatchRules), which the N64 names
 * D_800A95A0; D_800A957C is that record's rule flags at +0x104 (docs/port.md, "Names inside other objects"). */
typedef MatchSlot Slot;
extern MatchRules D_800A9478;
#define D_800A957C D_800A9478.unk104
#define D_800A95A0 D_800A9478.unk128
#else
typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
} Slot;
#endif

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} Packed;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE78 */
s32 func_8000AE78(s16);
#endif
#ifndef TARGET_PC /* on PC, see above */
extern s32 D_800A957C;
extern Slot D_800A95A0[];
#endif

/* func_800E3AD8_ovl1 - name: packSlots(packed)
 *
 * The other way of unpackSlots (func_800E39EC_ovl1); the wrestler numbers go through func_8000AE78.
 */
void func_800E3AD8_ovl1(Packed *arg0) {
    s32 flag = (D_800A957C & 2) > 0;
    Slot *p;
    s32 i;

    for (p = D_800A95A0, i = 0; i < 16; p += flag + 1, i++, arg0++) {
        arg0->unk0 = func_8000AE78(p[0].unk0);
        arg0->unk1 = func_8000AE78(p[flag].unk0);
        arg0->unk2 = (p[0].unk2 & 3) | ((p[flag].unk2 & 3) << 2) | ((p[0].unk3 & 3) << 4);
    }
}
