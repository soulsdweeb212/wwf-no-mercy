#include "common.h"

typedef struct {
    u8 pad0[2];
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 pad6[0x2E];
} Unk800A3EB0;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE78 */
s32 func_8000AE78(u16);
#endif
void func_800E37D4_ovl1();
#ifdef TARGET_PC
/* PC: D_800A3EB0 is +0x68 of the object at D_800A3E48, its seven rows of 0x34 bytes; only that object is a variable
 * (docs/port.md, "Names inside other objects"). */
typedef struct {
    u8 pad0[0x68];
    Unk800A3EB0 unk68[7];
} S800A3E48;
extern S800A3E48 D_800A3E48;
#define D_800A3EB0 D_800A3E48.unk68
#else
extern Unk800A3EB0 D_800A3EB0[];
#endif

/* func_800E665C_ovl1 - name: setPairPick(mode, id1, costume1, id2, costume2)
 *
 * Writes a pair of wrestlers into row mode of D_800A3EB0 (rows of 0x34 bytes): +2 the row of id1, +3 the row of id2
 * (func_8000AE78), +4 costume1, +5 costume2; then calls func_800E37D4_ovl1.
 *
 * Worth knowing:
 *   - That +4 and +5 are costumes is inferred (func_8000A830 takes them with the wrestler, func_800E66E4_ovl1).
 */
void func_800E665C_ovl1(s32 arg0, u16 arg1, s32 arg2, u16 arg3, u8 arg4) {
    Unk800A3EB0 *p = &D_800A3EB0[arg0];

    p->unk2 = func_8000AE78(arg1);
    p->unk3 = func_8000AE78(arg3);
    p->unk4 = arg2;
    p->unk5 = arg4;
    func_800E37D4_ovl1();
}
