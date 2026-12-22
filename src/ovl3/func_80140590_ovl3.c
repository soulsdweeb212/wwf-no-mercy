#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif
#ifdef TARGET_PC
/* PC: D_8015A932 is no variable of its own: it is +0xA of screen 31 of the menus' screens D_80158360 (port_decls.h),
 * which overlay 1's files name D_8015A932_ovl3. */
#define D_8015A932 (D_80158360[31].unkA)
#endif

typedef struct {
    s16 unk0;
    u8 pad2[0xC - 2];
} Slot;

typedef struct {
    u8 pad0[0x128];
    Slot unk128[0x32];
} Game;

extern Game D_800A9478;
#ifndef TARGET_PC /* on PC, a macro above */
extern u16 D_8015A932;
#endif
#ifdef TARGET_PC
/* PC: returns func_8013702C_ovl3's answer. The N64 version is declared void, and its last call leaves that answer in
 * v0, which its callers read (port_decls.h declares this function). */
s32 func_8013702C_ovl3(s32 arg0);

s32 func_80140590_ovl3(void) {
    s32 answer = func_8013702C_ovl3(D_800A9478.unk128[D_8015A932].unk0);
    return answer;
}
#else
void func_8013702C_ovl3(s32);

void func_80140590_ovl3(void) {
    func_8013702C_ovl3(D_800A9478.unk128[D_8015A932].unk0);
}
#endif
