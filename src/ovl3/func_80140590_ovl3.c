#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_8015A932_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
#define D_8015A932 D_8015A932_ovl3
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
extern u16 D_8015A932;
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
