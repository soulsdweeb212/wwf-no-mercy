#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
void func_800FCEB4(s32, ...);
s32 func_800EC698(void *, s32, s32);
s32 func_80130878(void *, s32);
s32 func_8012F848(void *, s32, s32);
s32 func_8012C928(void *, f32, s32, s32);
s32 func_8012F660(void *, s32);
s32 func_800EB6D4(void *, s32);
s32 func_800EB970(void *, void *, s32, s32 *, s32);
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);

void func_8010FCDC(void *arg0) {
    switch (F(F(arg0, void *, 0x2C), s32, 0x18)) {
    case 0:
        func_800EC698(F(arg0, void *, 0x2C), F(arg0, s32, 0), 0xD0);
        func_8012F848(F(arg0, void *, 0x2C), func_80130878(F(arg0, void *, 0x2C), 0), 1);
        F(F(arg0, void *, 0x2C), s32, 0x18) = F(F(arg0, void *, 0x2C), s32, 0x18) + 1;
        return;
    case 1:
        func_8012C928(F(arg0, void *, 0x2C), 1.0f, 0, 0xFFFFE);
        func_8012F660(arg0, 0);
        return;
    }
}

