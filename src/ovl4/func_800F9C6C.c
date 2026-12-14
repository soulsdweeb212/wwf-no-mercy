#include "common.h"

s32 func_800F9C9C();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
s32 func_800FCEB4(s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80142CB4 */
s32 func_80142CB4(void *, void *);
#endif

s32 func_800F9C6C(void) {
    if (func_800F9C9C() == 0) {
        func_800FCEB4(0x13);
        return 1;
    }
    return 0;
}

typedef struct { u8 pad0[0x38]; u32 f38; u16 f3C; } B2E4;
typedef struct { u8 pad[0xEE]; u8 fEE; u8 pad2[0x2E4-0xEF]; SLOT_OF(B2E4) f2E4; } B8E8;
typedef struct { u8 pad[0x48]; s32 f48; s16 f50; u8 pad2[0x82-0x52]; u16 f82; } A6F0;
extern A6F0 *D_8015A6F0;
extern B8E8 *D_8016B8E8;


typedef struct { s16 v; u8 flag; u8 pad; } E4;

extern f64 D_8014F840;
extern u8 *D_8016B8E8x;
