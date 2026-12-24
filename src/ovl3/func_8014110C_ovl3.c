#include "common.h"

typedef struct {
    u8 unk0[0x15];
    u8 unk15[0xB];
    u8 unk20[0x2E];
} Info; /* 0x4E */

typedef struct {
    s16 unk0;
    u8 pad2[0xA];
} Slot;

extern Info *D_80106618;
extern u8 *D_80106148;
extern void *D_8015B924;
extern void *D_80158334;

Slot *func_8014056C_ovl3(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000B530 */
Info *func_8000B530(s32, s32);
#endif
u8 *func_8000B5E8(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E78BC_ovl1 and func_800E7A5C_ovl1 */
void func_800E78BC_ovl1(void *, u8 *);
void func_800E7A5C_ovl1(void *, u8 *);
#endif
void func_800E31C4_ovl1(s32);
void bcopy(void *, void *, s32);

/* func_8014110C_ovl3 - name: saveEditedWrestler()
 *
 * Writes the editor's buffers back to the wrestler of the current slot (func_8014056C_ovl3): packs the move values
 * (func_800E78BC_ovl1, func_800E7A5C_ovl1), copies the four costumes and the record, and refreshes him
 * (func_800E31C4_ovl1). Returns 1 when his name (the first costume's +0x00 or +0x15) changed, else 0.
 */
s32 func_8014110C_ovl3(void) {
    s32 changed = 0;
    Slot *slot = func_8014056C_ovl3();
    Info *a = D_80106618;
#ifdef TARGET_PC
    /* PC: func_8000B530 returns the record's address as bytes (u8 *); Info is this file's view of the record. */
    Info *b = (Info *)func_8000B530(slot->unk0, 0);
#else
    Info *b = func_8000B530(slot->unk0, 0);
#endif
    s32 i;

    for (i = 0; i < 0x14; i++) {
        if (b->unk0[i] == 0 && a->unk0[i] == 0) {
            break;
        }
        if (b->unk0[i] != a->unk0[i]) {
            changed = 1;
            break;
        }
    }
    for (i = 0; i < 0xA; i++) {
        if (b->unk15[i] == 0 && a->unk15[i] == 0) {
            break;
        }
        if (b->unk15[i] != a->unk15[i]) {
            changed = 1;
            break;
        }
    }
    func_800E78BC_ovl1(D_8015B924, D_80106148);
    func_800E7A5C_ovl1(D_80158334, D_80106148 + 0xB8);
    for (i = 0; i < 4; i++) {
        bcopy(&D_80106618[i], func_8000B530(slot->unk0, i), 0x4E);
    }
    bcopy(D_80106148, func_8000B5E8(slot->unk0), 0xD8);
    func_800E31C4_ovl1(slot->unk0);
    return changed;
}
