#include "common.h"

#ifdef TARGET_PC
/* PC: the types of the definitions: bcopy (src/main/bcopy.c; port.h renames it port_bcopy) and func_8013DC74_ovl3
 * (the text's address); port_decls.h declares func_8000A388 (the text as a uptr) and func_8013DDB8_ovl3. D_8010555A
 * is the text being typed, a byte array: the second of the text entry's two buffers of 0x22 bytes at D_80105538
 * (func_8013DEE4_ovl3). D_801582A8 is the text id, +0x8 of the menus' cursor D_801582A0 (four s32), and D_801581FC
 * the s32 [3] of the four at D_801581F0. None is a variable of its own. */
void *bcopy(const void *, void *, s32);
u8 *func_8013DC74_ovl3(s32 arg0);
extern u8 D_80105538[2][0x22];
#define D_8010555A D_80105538[1]
extern s32 D_801582A0[4];
#define D_801582A8 D_801582A0[2]
extern s32 D_801581F0[4];
#define D_801581FC D_801581F0[3]
#else
s32 bcopy(s32 *, s32, s32);
s32 func_8000A388(s32, s32);
s32 func_8013DC74_ovl3(s32);
s32 func_8013DDB8_ovl3(s32);
extern s32 D_8010555A;
extern s32 D_801581FC;
extern s32 D_801582A8;
#endif

/* func_8013ED40_ovl3 - name: storeEditedText(textId)
 *
 * Copies the edited text D_8010555A (the text's length plus its end, func_8013DDB8_ovl3) back to where the text lives
 * (func_8013DC74_ovl3), after letting the text cache free its old drawing (func_8000A388, flags 0x30). Sets
 * D_801581FC (inferred: something changed).
 *
 * Terms:
 *   text cache  the main program's 40 entries of 0x58 bytes (func_80008184): a text kept under a pair of numbers; a new
 *               entry starts with the byte 0xFF, so its caller fills it once.
 */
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
