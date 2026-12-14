#include "common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct {
    u8 p0[0x3C]; s32 unk3C; s32 unk40; s32 unk44;
    u8 p48[0x82 - 0x48]; u16 unk82;
    u8 p84[0x120 - 0x84]; V3 pos;
} Obj;
typedef struct { u8 p0[0x22]; u16 unk22; u8 p24[8]; SLOT_OF(Obj) unk2C; } Arg;
#ifdef TARGET_PC
/* PC: these names are inside the records at D_8016AE10. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_8016AE10[];
#define D_8016AE14 ((u8 *)(D_8016AE10 + 0x4))
#define D_8016AE24 ((u8 *)(D_8016AE10 + 0x14))
#define D_8016AE28 ((u8 *)(D_8016AE10 + 0x18))
#define D_8016AE30 ((u8 *)(D_8016AE10 + 0x20))
#define D_8016AE54 ((u8 *)(D_8016AE10 + 0x44))
#else
extern u8 D_8016AE14[];
extern u8 D_8016AE24[];
extern u8 D_8016AE28[];
extern u8 D_8016AE30[];
extern u8 D_8016AE54[];
#endif
extern void func_80141880(Obj *, s32);
extern f32 func_80034EF0(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_8012ECA0 */
extern void func_800EB6D4(Obj *, s32);
extern void func_8012ECA0(V3 *, void *, V3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EF14 */
extern f32 func_8012EF14(void *, void *);
#endif
extern void func_80143B94(s32, void *);

s32 func_8013F60C(Arg *arg0) {
#ifdef TARGET_PC
    /* PC: func_80143B94 fills all three as one block of 0x60 bytes, as they lie on the N64's stack. A PC compiler may
     * place three arrays anywhere, so here they are parts of one. */
    f32 sp10[6 + 12 + 6];
    f32 *sp28 = sp10 + 6;
    f32 *sp58 = sp28 + 12;
#else
    f32 sp10[6];
    f32 sp28[12];
    f32 sp58[6];
#endif
    V3 sp70;
    s32 sp74;
    f32 fs0;
    s32 s2;
    s32 s3;

    if (!(arg0->unk22 & 8)) {
        return 0;
    }
    if (!(SLOT_PTR(Obj, arg0->unk2C)->unk82 & 5)) {
        return 0;
    }
    s2 = SLOT_PTR(Obj, arg0->unk2C)->unk44 - 100;
#ifdef TARGET_PC
    /* PC: without an item in reach unk44 is below 100, and the row below would lie before the first record. On the N64
     * it lies in D_80162A90, where no such row holds 0x19, so the function ends here too. */
    if (s2 < 0) {
        return 0;
    }
#endif
    s3 = s2 * 0xB4;
    if (*(s32 *)(D_8016AE14 + s3) != 0x19) {
        return 0;
    }
    if (*(u16 *)(D_8016AE30 + s3) & 0x4000) {
        return 0;
    }
    func_80143B94(s2, sp10);
    func_8012ECA0(&SLOT_PTR(Obj, arg0->unk2C)->pos, D_8016AE54 + s3, &sp70);
    sp70.y = 0;
    fs0 = func_8012EF14(sp28, &sp70);
    if (fs0 < func_80034EF0(2.443461f)) {
        if (*(s32 *)(D_8016AE24 + s3) == -1) {
            func_80141880(SLOT_PTR(Obj, arg0->unk2C), 0);
            SLOT_PTR(Obj, arg0->unk2C)->unk3C = s2;
            SLOT_PTR(Obj, arg0->unk2C)->unk40 = 0;
            func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0xAA);
            return 1;
        }
    }
    fs0 = func_8012EF14(sp58, &sp70);
    if (fs0 < func_80034EF0(2.443461f)) {
        if (*(s32 *)(D_8016AE28 + s2 * 0xB4) == -1) {
            func_80141880(SLOT_PTR(Obj, arg0->unk2C), 0);
            SLOT_PTR(Obj, arg0->unk2C)->unk3C = s2;
            SLOT_PTR(Obj, arg0->unk2C)->unk40 = 1;
            func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0xAA);
            return 1;
        }
    }
    return 0;
}
