#include "common.h"

typedef struct {
    u8 pad0[0x2FE];
    s16 unk2FE;
    u8 pad300[0x18];
} Man;
typedef struct {
    u8 pad0[0x4BC];
    Man *unk4BC;
} Scene;
typedef struct { s32 ofs; u8 b[0x17]; } Out;
void func_80011BD8(Out *, s16);
extern s16 D_80150762[];

void func_8012CE80_ovl5(Scene *arg0, s32 arg1) {
    Out o;

    func_80011BD8(&o, arg0->unk4BC[arg1].unk2FE);
    D_80150762[arg1] = o.ofs;
}
