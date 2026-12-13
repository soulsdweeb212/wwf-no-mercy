#include "common.h"

typedef struct { s32 pad0; s32 pad4; char *buf; u16 max; u16 cur; } Pool;
extern char D_80069F38[];
extern char D_80069F78[];
extern s32 D_80069F30[];
extern s32 D_80069F34[];
f32 func_80013F00(s16);
void func_80038A00(void *, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003BD0 */
void func_80003BD0(s32 *, s32);
#endif
void func_80011340(s16, s32);
void func_80036CD0(void *, s32, s32);
void func_80012B24(s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
s32 func_800007D4(s32);
#endif

typedef struct {
    char pad[0x22];
    u8 f22;
    u8 f23;
    char pad2[0x10];
    s16 f24;
} Dummy;

void func_800120DC(s16 a) {
    f32 f = func_80013F00(a);
#ifdef TARGET_PC
    /* PC: the record is port_decls.h's AnimChannel, whose addresses take 8 bytes each. D_80069F38 are names for
     * fields of D_80069F20's records on the N64; the PC names the fields. */
    func_80038A00(D_80069F20[a].mtx, f, f, f);
#else
    func_80038A00(D_80069F38 + a * 192, f, f, f);
#endif
}

extern char D_80069F00[];
#define B(a) (D_80069F00 + (a) * 192)



