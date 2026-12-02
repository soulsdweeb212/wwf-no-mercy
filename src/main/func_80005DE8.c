#include "common.h"

s32 func_8002F470(s32, s32, s32);
s32 osPfsAllocateFile(s32, s32, s32, s32, s32, s32, s32);
s32 func_8003A050(s32, s32, s32, s32, s32);
s32 osPfsReadWriteFile(s32, s32, s32, s32, s32, s32);
s32 func_8003A6B0(s32, s32, s32);
s32 func_8003A850(s32, s32, s32, s32, s32, s32);
s32 func_8003ACF0(s32, s32);
s32 func_8003AE00(s32, s32, s32);
s32 osPfsInitPak(s32, s32, s32);
s32 func_8003B1D0(s32);

void func_80005DE8(void) {
    osPfsAllocateFile(0, 0, 0, 0, 0, 0, 0);
    func_8003A050(0, 0, 0, 0, 0);
    func_8003A6B0(0, 0, 0);
    func_8003A850(0, 0, 0, 0, 0, 0);
    func_8003ACF0(0, 0);
    osPfsInitPak(0, 0, 0);
    func_8003AE00(0, 0, 0);
    func_8003B1D0(0);
    osPfsReadWriteFile(0, 0, 0, 0, 0, 0);
    func_8002F470(0, 0, 0);
}
