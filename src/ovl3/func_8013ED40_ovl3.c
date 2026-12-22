#include "common.h"

#ifdef TARGET_PC
/* PC: the types of the definitions: bcopy (src/main/bcopy.c; port.h renames it port_bcopy) and func_8013DC74_ovl3
 * (the text's address); port_decls.h declares func_8000A388 (the text as a uptr) and func_8013DDB8_ovl3. D_8010555A
 * is the text being typed, a byte array. */
void *bcopy(const void *, void *, s32);
u8 *func_8013DC74_ovl3(s32 arg0);
extern u8 D_8010555A[];
#else
s32 bcopy(s32 *, s32, s32);
s32 func_8000A388(s32, s32);
s32 func_8013DC74_ovl3(s32);
s32 func_8013DDB8_ovl3(s32);
extern s32 D_8010555A;
#endif
extern s32 D_801581FC;
extern s32 D_801582A8;

#ifdef TARGET_PC
/* PC: the text's address is a pointer, an s32 in the N64 version; func_8000A388 takes it as a uptr. */
void func_8013ED40_ovl3(s32 arg0) {
    s32 len;
    u8 *name;

    D_801581FC = 1;
    len = func_8013DDB8_ovl3(D_801582A8);
    name = func_8013DC74_ovl3(arg0);
    func_8000A388((uptr)name, 0x30);
    bcopy(D_8010555A, name, len + 1);
}
#else
void func_8013ED40_ovl3(s32 arg0) {
    s32 len;
    s32 name;

    D_801581FC = 1;
    len = func_8013DDB8_ovl3(D_801582A8);
    name = func_8013DC74_ovl3(arg0);
    func_8000A388(name, 0x30);
    bcopy(&D_8010555A, name, len + 1);
}
#endif
