#include "common.h"

/* identical to func_8002184C in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern u8 D_800A10E4;
extern u8 D_800A8758;
typedef struct { u8 b0,b1,b2,b3,b4,b5,b6,b7; } Cmd8;
extern u8 D_800A10E4; extern u8 D_800A8758; extern Cmd8 D_800A9C30[]; extern s32 D_800A9C6C;
static inline void pack(u8 cmd) {
    u8 *ptr;
    Cmd8 req;
    s32 i;
    ptr = (u8 *)D_800A9C30;
    D_800A9C6C = 1;
    req.b0 = 0xFF; req.b1 = 1; req.b2 = 3; req.b3 = cmd;
    req.b4 = 0xFF; req.b5 = 0xFF; req.b6 = 0xFF; req.b7 = 0xFF;
    for (i = 0; i < D_800A10E4; i++) {
        *(Cmd8 *)ptr = req;
        ptr += sizeof(Cmd8);
    }
    *ptr = 0xFE;
}
void func_8003AB8C(u8 arg0) {
    D_800A8758 = arg0;
    pack(arg0);
}
