#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800266D0 and func_800266E4 */
s32 func_800266D0(s32 *, s32, s32);
s32 func_800266E4(s32 *, s8, s32);
#endif
#ifdef TARGET_PC
void bzero(void *, s32);
#else
s32 bzero(s32, s32);
#endif

#ifdef TARGET_PC
/* PC: b is an address, an s32 on the N64. buf is the bit cursor that func_800266D0 sets up, with the layout of that
 * file's Bits: 8 bytes on the N64, 16 here. */
void func_8001A9A0(s8 *a, u8 *b) {
    struct {
        u8 *buf;
        u8 size;
        u8 bit;
        u16 pos;
    } buf;
#else
void func_8001A9A0(s8 *a, s32 b) {
    s32 buf;
#endif
    func_800266D0(&buf, b, 0x17);
    bzero(b, 0x17);
    func_800266E4(&buf, a[0], 5);
    func_800266E4(&buf, a[1], 3);
    func_800266E4(&buf, a[3], 7);
    func_800266E4(&buf, a[4], 5);
    func_800266E4(&buf, a[5], 5);
    func_800266E4(&buf, a[6], 7);
    func_800266E4(&buf, a[7], 5);
    func_800266E4(&buf, a[8], 5);
    func_800266E4(&buf, a[9], 5);
    func_800266E4(&buf, a[0xA], 5);
    func_800266E4(&buf, a[0xB], 5);
    func_800266E4(&buf, a[0xC], 4);
    func_800266E4(&buf, a[0xF], 7);
    func_800266E4(&buf, a[0x12], 5);
    func_800266E4(&buf, a[0x13], 3);
    func_800266E4(&buf, a[0x15], 6);
    func_800266E4(&buf, a[0x18], 5);
    func_800266E4(&buf, a[0x1B], 5);
    func_800266E4(&buf, a[0x1E], 3);
    func_800266E4(&buf, a[0x1F], 5);
    func_800266E4(&buf, a[0x21], 3);
    func_800266E4(&buf, a[0x22], 5);
    func_800266E4(&buf, a[0x24], 3);
    func_800266E4(&buf, a[0x25], 5);
    func_800266E4(&buf, a[0x27], 3);
    func_800266E4(&buf, a[0x28], 5);
    func_800266E4(&buf, a[0x2A], 4);
    func_800266E4(&buf, a[0x2B], 5);
    func_800266E4(&buf, a[0x2D], 4);
    func_800266E4(&buf, a[0x2E], 5);
    func_800266E4(&buf, a[0x30], 6);
    func_800266E4(&buf, a[0x31], 5);
    func_800266E4(&buf, a[0x32], 5);
    func_800266E4(&buf, a[0x33], 5);
    func_800266E4(&buf, a[0x36], 3);
    func_800266E4(&buf, a[0x37], 5);
    func_800266E4(&buf, a[0x39], 5);
    func_800266E4(&buf, a[0x3C], 7);
}
