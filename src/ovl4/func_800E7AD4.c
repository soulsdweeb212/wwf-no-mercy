#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 state;
    u8 pad1C[0x80 - 0x1C];
    u16 unk80;
    u8 pad82[8];
    u16 unk8A;
    u16 unk8C;
    u8 pad8E[4];
    u16 unk92;
    u16 unk94;
    u8 pad96[0xA2 - 0x96];
    s16 unkA2;
    s16 unkA4;
    u8 padA6[0xE2 - 0xA6];
    s8 unkE2;
    u8 padE3[0xF3 - 0xE3];
    u8 unkF3;
    u8 padF4[0x2EC - 0xF4];
    u8 unk2EC;
} Man;

typedef struct {
#ifdef TARGET_PC
    s32 unk0; /* PC: the other files' 32-bit number, whose low half the N64 reads as unk2 */
#else
    u8 pad0[2];
    s16 unk2;
#endif
    u8 pad4[0x28];
    SLOT_OF(Man) man;
} Task;

#ifdef TARGET_PC
/* PC: D_8014DA98 names an address before the object at D_8014DAC0, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_8014DAC0[];
#define D_8014DA98 ((s16 *)((uptr)D_8014DAC0 - 0x28))
#else
extern s16 D_8014DA98[];
#endif
extern s32 D_80097EC0;
extern s32 D_800A9950;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s32);
#endif
void func_8001A6AC(s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
void func_8012C928(Man *, f32, s32, s32);
#endif
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif

void func_800E7AD4(Task *arg0) {
    s32 id;

    func_8012C928(SLOT_PTR(Man, arg0->man), 2.0f, 0, 0xFFFFE);
    switch (SLOT_PTR(Man, arg0->man)->state) {
    case 0:
        SLOT_PTR(Man, arg0->man)->unk80 |= 1;
        SLOT_PTR(Man, arg0->man)->unkF3 |= 2;
#ifdef TARGET_PC
        /* PC: the N64 reads the low half of the 32-bit number at +0x0 through a field at +0x2. */
        func_8001A6AC((s16)arg0->unk0);
#else
        func_8001A6AC(arg0->unk2);
#endif
        if (SLOT_PTR(Man, arg0->man)->unk92 & 4) {
            id = 0x314E;
        } else if (SLOT_PTR(Man, arg0->man)->unk92 & 8) {
            func_8012F848(SLOT_PTR(Man, arg0->man), D_8014DA98[SLOT_PTR(Man, arg0->man)->unkE2], 1);
            SLOT_PTR(Man, arg0->man)->state++;
            break;
        } else {
            id = (SLOT_PTR(Man, arg0->man)->unk8A & 2) ? 0x314E : 0x314D;
        }
        func_8012F848(SLOT_PTR(Man, arg0->man), id, 3);
        SLOT_PTR(Man, arg0->man)->state = 2;
        break;
    case 1:
        func_8012F848(SLOT_PTR(Man, arg0->man), (SLOT_PTR(Man, arg0->man)->unk8A & 1) ? 0x3150 : 0x314F, 6);
        SLOT_PTR(Man, arg0->man)->state++;
        break;
    case 2:
        if (SLOT_PTR(Man, arg0->man)->unk92 & 0x80) {
            if (SLOT_PTR(Man, arg0->man)->unkA4 == SLOT_PTR(Man, arg0->man)->unk2EC - 2) {
                func_800173C0(1);
            }
            if (SLOT_PTR(Man, arg0->man)->unkA2 == 1) {
                SLOT_PTR(Man, arg0->man)->unk94 |= 0xC0;
            }
        }
        if (func_8012F660(arg0, 0x200) && (D_80097EC0 & 0x80000) && (D_800A9950 & 0x1000)) {
            SLOT_PTR(Man, arg0->man)->unk8C |= 0x800;
        }
        break;
    }
}
