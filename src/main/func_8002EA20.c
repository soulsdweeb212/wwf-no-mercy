#include "common.h"

typedef struct {s32 flag; void *f4,*f8,*fC,*f10,*f14,*f18;} DmaState420;
extern DmaState420 D_80053420;
s32 __osDisableInt(void);
void __osRestoreInt(s32);
void func_8002F380(void);
void func_80036B60(void *, void *, s32);
void func_80036F30(s32, void *, s32);
void func_80037520(void *, s32, void *, DmaState420 *, void *, s32);
s32 func_800375F0(s32);
void func_80037610(s32, s32);
s32 func_800376E0(void *);
extern s32 D_80053460;
extern u8 D_80063A50[];
extern u8 D_8008D510[];
extern u8 D_8008E6C0[];
extern u8 D_8008E6D8[];
extern u8 D_800A4020[];
void __osEPiRawStartDma(void);
void func_8002EFC0(void);
void func_8003D160(void);

void func_8002EA20(s32 arg0, void *arg1, void *arg2, s32 arg3) {
    s32 savedPriority;
    if (D_80053420.flag == 0) {
        func_80036B60(arg1, arg2, arg3);
        func_80036B60(D_8008E6C0, D_8008E6D8, 1);
        if (D_80053460 == 0) {
            func_8002F380();
        }
        func_80036F30(8, D_8008E6C0, 0x22222222);
        savedPriority = -1;
        {
            s32 r = func_800375F0(0);
            if (r < arg0) {
                savedPriority = r;
                func_80037610(0, arg0);
            }
        }
        {
            s32 mask = __osDisableInt();
            D_80053420.flag = 1;
            D_80053420.f10 = D_800A4020;
            D_80053420.f14 = func_8003D160;
            D_80053420.f18 = __osEPiRawStartDma;
            D_80053420.f4 = D_8008D510;
            D_80053420.f8 = arg1;
            D_80053420.fC = D_8008E6C0;
            func_80037520(D_8008D510, 0, func_8002EFC0, &D_80053420, D_80063A50 + 0x2AC70, arg0);
            func_800376E0(D_8008D510);
            __osRestoreInt(mask);
        }
        if (savedPriority != -1) {
            func_80037610(0, savedPriority);
        }
    }
}
