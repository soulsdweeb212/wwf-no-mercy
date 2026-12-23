#include "common.h"

#ifdef TARGET_PC
/* PC: bcopy's and func_80005EC0's definitions (port.h renames bcopy port_bcopy); the record's readers take addresses
 * (port_decls.h declares func_8000B530 and func_8000B5E8), and the two readers of the record their own views. */
void *bcopy(const void *src, void *dst, s32 len);
void func_80005EC0(void *a, u8 *b, u16 *c, u8 *d);
void func_8012460C_ovl5(void *work);
void func_801247B4_ovl5(void *work);
#else
s32 bcopy(s32, s32, s32);
s32 func_80005EC0(s32, s32, s32, s32);
s32 func_8000B530(s32, s32);
s32 func_8000B5E8(s32);
s32 func_8012460C_ovl5(s32);
s32 func_801247B4_ovl5(s32);
#endif

#ifdef TARGET_PC
/* PC: the N64 version takes the record's address in an s32 and adds byte offsets to it; the record is a CreateWork. */
void func_801240D4_ovl5(void *work, s32 wrestler, s32 costume) {
    CreateWork *edit = work;
    u8 *record = func_8000B530(wrestler, costume);
    u8 *data;

    bcopy(edit->profile, record, sizeof(edit->profile));
    func_8012460C_ovl5(edit);
    func_801247B4_ovl5(edit);
    data = func_8000B5E8(wrestler);
    func_80005EC0(edit->moves, data, (u16 *)edit->settings, data + 0xB8);
}
#else
void func_801240D4_ovl5(s32 arg0, s32 arg1, s32 arg2) {
    s32 data;

    bcopy(arg0 + 0x268, func_8000B530(arg1, arg2), 0x4E);
    func_8012460C_ovl5(arg0);
    func_801247B4_ovl5(arg0);
    data = func_8000B5E8(arg1);
    func_80005EC0(arg0 + 0x580, data, arg0 + 0xC58, data + 0xB8);
}
#endif
