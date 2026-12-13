#include "common.h"

typedef struct { u8 b[0x24]; } Ent;
typedef struct { u16 w; u16 pad; } Idx;
typedef struct { s32 ofs; u8 b[0x17]; } Out;
extern Idx *D_8006A220;
extern Ent *D_8006A224;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80011A54 and func_80011AC0 */
s8 func_80011A54(s16);
s8 func_80011AC0(s16);
#endif

void func_80011BD8(Out *o, s16 arg1) {
    u8 *s;
    if (arg1 >= 0x2DD9) {
        o->ofs = (D_8006A220[arg1 - 0x2DD9].w & 0x3FF) * 4;
        s = D_8006A224[arg1 - 0x2DD9].b;
        o->b[0] = func_80011A54(arg1);
        o->b[3] = func_80011AC0(arg1);
        o->b[1] = s[1] >> 7;
        o->b[2] = s[0] & 0xF;
        o->b[4] = s[3];
        o->b[5] = s[4];
        o->b[6] = s[0x12];
        o->b[7] = s[0x13];
        o->b[8] = s[5];
        o->b[9] = s[6];
        o->b[0xA] = s[7];
        o->b[0xB] = s[8];
        o->b[0xC] = s[9];
        o->b[0xD] = s[0xA];
        o->b[0xE] = s[0xB];
        o->b[0xF] = s[0xC];
        o->b[0x10] = s[0x11];
        o->b[0x11] = s[0x10];
        o->b[0x12] = s[2];
        o->b[0x13] = s[0] >> 4;
        o->b[0x14] = s[0xD];
        o->b[0x15] = s[0xE];
        o->b[0x16] = s[0xF];
    }
}
