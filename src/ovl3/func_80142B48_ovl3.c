#include "common.h"

typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
    u8 pad4D[0x27];
    s16 unk74;
    s16 unk76;
    u8 pad78[0x10];
} Part;

void func_80141EA4_ovl3(s32);
void func_801425B8_ovl3(Part *);
#ifdef TARGET_PC
/* PC: the type of func_800E6E58_ovl1's definition, which returns an s32. */
s32 func_800E6E58_ovl1(s32 arg0);
#else
void func_800E6E58_ovl1(s32);
#endif
extern Part *D_8015ABAC;
extern u8 D_80106268[];

#ifdef TARGET_PC
/* PC: returns func_800E6E58_ovl1(0)'s answer. The N64 version is declared void, and its last call leaves that answer
 * in v0, which func_8010DAF8_ovl3 tests (port_decls.h declares this function). */
s32 func_80142B48_ovl3(void) {
    Part **list = &D_8015ABAC;

    func_80141EA4_ovl3(D_80106268[(*list)[9].unk4C + (*list)[9].unk74]);
    func_801425B8_ovl3(&(*list)[10]);
    s32 answer = func_800E6E58_ovl1(0);
    return answer;
}
#else
void func_80142B48_ovl3(void) {
    Part **list = &D_8015ABAC;

    func_80141EA4_ovl3(D_80106268[(*list)[9].unk4C + (*list)[9].unk74]);
    func_801425B8_ovl3(&(*list)[10]);
    func_800E6E58_ovl1(0);
}
#endif
