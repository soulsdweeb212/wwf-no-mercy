#include "common.h"

extern char D_80145D9C, D_80145DBC, D_80145DCC, D_80145DEC, D_80145E10, D_80145E20, D_80145E28, D_80145E30, D_80145E38;
#ifdef TARGET_PC /* on PC, the field holds a 4-byte handle, and the type it stands for needs a name */
typedef struct { char p[0x34]; s32 f; } X2E4;
extern struct { char pad[0x78]; s32 flags; char pad2[0x2E4-0x7C]; u32 x; } *D_8016B8E8;
#else
extern struct { char pad[0x78]; s32 flags; char pad2[0x2E4-0x7C]; struct { char p[0x34]; s32 f; } *x; } *D_8016B8E8;
#endif

s32 func_80101774(char **arg0) {
    s32 r;
    char *a;
    s32 f = D_8016B8E8->flags;
    if (f & 0x100) {
        if (f & 0x80) {
            a = &D_80145E30;
            if (f & 4) a = &D_80145E38;
        } else {
            a = &D_80145E20;
            if (f & 4) a = &D_80145E28;
        }
        r = 2;
    } else if (f & 0x80) {
        a = &D_80145DBC;
        if (f & 4) a = &D_80145E10;
        r = 4;
    } else if (f & 4) {
        if (SLOT_PTR(X2E4, D_8016B8E8->x)->f & 2) {
            a = &D_80145DEC;
            r = 9;
        } else {
            a = &D_80145DCC;
            r = 8;
        }
    } else {
        a = &D_80145D9C;
        r = 8;
    }
    *arg0 = a;
    return r;
}
