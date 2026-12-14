#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
s32 func_8012C928(void *, s32, s32, s32);
#endif
s32 func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
s32 func_8012F848(void *, s32, s32);
#endif
void func_80140000(s32);
typedef struct { u8 f0; u8 pad[0x8B]; } A;
typedef struct { s32 a, b, c, d; u8 pad[0x10]; s16 e; u8 pad2[0x92]; } B;
extern A D_800A9C70[];
extern B D_8016AE10[];

#ifdef TARGET_PC
/* PC: the task's address fields hold handles. This gives the address behind the one at +off. */
static u8 *addr_at(u8 *rec, s32 off) {
    return SLOT_TO_PTR(*(u32 *)(rec + off));
}

#endif
void func_801439C0(u8 *a) {
    s32 id;

#ifdef TARGET_PC
    /* PC: 0x40800000 is the bits of 4.0f, which the N64 passes in a1. The PC must pass the float itself. */
    func_8012C928(addr_at(a, 0x2C), 4.0f, 0, 0xFFFFE);
#else
    func_8012C928(*(void **)(a + 0x2C), 0x40800000, 0, 0xFFFFE);
#endif
#ifdef TARGET_PC
    switch (*(s8 *)(addr_at(a, 0x2C) + 0x331)) {
#else
    switch (*(s8 *)(*(u8 **)(a + 0x2C) + 0x331)) {
#endif
    case 0:
        id = 0x30AA;
        break;
    case 2:
        id = 0x30AB;
        break;
    default:
        id = 0x30AC;
        break;
    }
#ifdef TARGET_PC
    func_8012F848(addr_at(a, 0x2C), id, 3);
#else
    func_8012F848(*(void **)(a + 0x2C), id, 3);
#endif
    func_8012F660(a, 0);
}

