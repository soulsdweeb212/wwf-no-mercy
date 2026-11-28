#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
extern s32 func_800EC698(void *, s32, s32);
extern s32 func_80130878(void *, s32);
extern s32 func_8012F848(void *, s32, s32);
extern s32 func_8012F660(void *, s32);
extern s32 func_800EE1E4(void *);
extern s32 func_8012CA7C(void *, void *, s32, s32);
extern s32 func_80134420(void *, void *, s32);
extern s32 func_801356A4(void *, s32);

void func_800E93D8(void *arg0) {
    switch (F(F(arg0, void *, 0x2C), s32, 0x18)) {
    case 0:
        func_800EC698(F(arg0, void *, 0x2C), F(arg0, s32, 0), F(F(arg0, void *, 0x2C), s16, 0x308) + 1);
        func_8012F848(F(arg0, void *, 0x2C), func_80130878(F(arg0, void *, 0x2C), 0), 3);
        F(F(arg0, void *, 0x2C), s32, 0x18) = F(F(arg0, void *, 0x2C), s32, 0x18) + 1;
        break;
    case 1:
        func_800EE1E4(F(arg0, void *, 0x2C));
        func_8012F660(arg0, 0x2480);
        break;
    }
    func_8012CA7C(F(arg0, void *, 0x2C), F(arg0, void *, 0x30), 0, 0);
}

void func_800E9480(void *arg0) {
    switch (F(F(arg0, void *, 0x2C), s32, 0x18)) {
    case 0:
        func_8012F848(F(arg0, void *, 0x2C), func_80130878(F(arg0, void *, 0x30), 1), 2);
        func_80134420(F(arg0, void *, 0x2C), F(arg0, void *, 0x30), 0);
        F(F(arg0, void *, 0x2C), s32, 0x18) = F(F(arg0, void *, 0x2C), s32, 0x18) + 1;
    case 1:
        func_801356A4(F(arg0, void *, 0x2C), 0);
        func_800EE1E4(F(arg0, void *, 0x2C));
        func_8012F660(arg0, 0x1A00);
        break;
    }
    func_8012CA7C(F(arg0, void *, 0x2C), F(arg0, void *, 0x30), 0, 0);
}
