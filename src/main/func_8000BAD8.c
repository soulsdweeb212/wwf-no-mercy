#include "common.h"

s32 func_8000A958(s32, s32);
#ifdef TARGET_PC
/* PC: the type of the definition (src/main/func_8000A9A8.c). port_decls.h declares the other functions, and
 * src/main/bcopy.c defines bcopy so (port.h renames it port_bcopy). */
s32 func_8000A9A8(u32);
void *bcopy(const void *, void *, s32);
#else
s8 func_8000A9A8(s32);
s16 func_8000AA80(s32, s32);
s8 func_8000AAF4(s32, s32);
s32 func_8000AE78(s32);
s32 func_8000B530(s32, s32);
s32 func_8000B5E8(s32);
void bcopy(s32, void *, s32);
#endif

#ifdef TARGET_PC
/* PC: func_8000B5E8 and func_8000B530 return nothing on the N64; each leaves an address in v0, which the N64 keeps in
 * an s32 and hands to bcopy (asm: s1 and s0 take v0 after the two jals). Their PC versions return those addresses,
 * kept here as pointers. func_8000AA80 and func_8000AAF4 take no parameters on the N64, where they receive arg0 and
 * arg1 in a0 and a1; their PC versions take arg0 and arg1 as arguments. */
void func_8000BAD8(s32 arg0, s32 arg1, u8 *arg2) {
    u8 *entry;
    u8 *data;

    if (func_8000AE78(arg0) != 0) {
        data = func_8000B5E8(arg0);
        entry = func_8000B530(arg0, arg1);
        *(s8 *)(arg2 + 1) = func_8000A9A8(func_8000A958(arg0, arg1));
        *(s16 *)(arg2 + 2) = func_8000AA80(arg0, arg1);
        *(s8 *)(arg2 + 0) = func_8000AAF4(arg0, arg1);
        bcopy(data, arg2 + 4, 0xB8);
        bcopy(data + 0xB8, arg2 + 0xBC, 0x20);
        bcopy(entry, arg2 + 0xDC, 0x15);
        bcopy(entry + 0x15, arg2 + 0xF1, 0xB);
        bcopy(entry + 0x31, arg2 + 0xFC, 0x17);
    }
}
#else
void func_8000BAD8(s32 arg0, s32 arg1, u8 *arg2) {
    s32 entry;
    s32 data;

    if (func_8000AE78(arg0) != 0) {
        data = func_8000B5E8(arg0);
        entry = func_8000B530(arg0, arg1);
        *(s8 *)(arg2 + 1) = func_8000A9A8(func_8000A958(arg0, arg1));
        *(s16 *)(arg2 + 2) = func_8000AA80(arg0, arg1);
        *(s8 *)(arg2 + 0) = func_8000AAF4(arg0, arg1);
        bcopy(data, arg2 + 4, 0xB8);
        bcopy(data + 0xB8, arg2 + 0xBC, 0x20);
        bcopy(entry, arg2 + 0xDC, 0x15);
        bcopy(entry + 0x15, arg2 + 0xF1, 0xB);
        bcopy(entry + 0x31, arg2 + 0xFC, 0x17);
    }
}
#endif
