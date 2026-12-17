#include "common.h"

extern short func_80003EB0(short, short);
extern short func_80003F84();
#ifdef TARGET_PC
/* PC: func_80004054 with the type of its definition, which takes an s16 (docs/port.md, "Prototypes on PC"). */
s32 func_80004054(s16);
#else
extern int func_80004054(int);
#endif
extern int func_800044D8(short);
#ifdef TARGET_PC
/* PC: bcopy with the types of its definition (src/main/bcopy.c; port.h renames it port_bcopy). port_decls.h declares
 * D_80062C20, the address of the flash save image (an int on the N64). */
void *bcopy(const void *, void *, s32);
#else
extern int bcopy(int, void *, int);
extern int D_80062C20;
#endif
extern short D_80062EA8;
extern short D_80062EAA;
extern char D_80062EB0[];

short func_8000461C(short arg0, short arg1, short arg2) {
    short s1;

    bcopy(D_80062C20 + arg0 * 0x78, D_80062EB0, 0x78);
    D_80062EA8 = arg1;
    D_80062EAA = arg0;
    for (;;) {
        s1 = func_80003F84();
        if (s1 == -1) break;
        if (!(s1 & 0x7F)) {
            if (func_80003EB0(arg2, s1) >= 4) {
                s1 = -1;
                break;
            }
            if (func_800044D8(s1) == -1) {
                s1 = -1;
                break;
            }
        }
        if (func_80004054(s1) != -1) break;
    }
    return s1;
}
