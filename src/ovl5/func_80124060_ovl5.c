#include "common.h"

#ifdef TARGET_PC
/* PC: bcopy's definition (port.h renames it port_bcopy); the record's readers and the two fillers take addresses
 * (port_decls.h declares func_80005EFC, func_8000B530 and func_8000B5E8; the fillers take their own views). */
void *bcopy(const void *src, void *dst, s32 len);
void func_8012422C_ovl5(void *work);
void func_801244B0_ovl5(void *work);
#else
s32 bcopy(s32, s32, s32);
s32 func_80005EFC(s32, s32, s32, s32);
s32 func_8000B530(s32, s32);
s32 func_8000B5E8(s32);
s32 func_8012422C_ovl5(s32);
s32 func_801244B0_ovl5(s32);
#endif

#ifdef TARGET_PC
/* PC: the N64 version takes the record's address in an s32 and adds byte offsets to it; the record is a CreateWork. */
void func_80124060_ovl5(void *work, s32 wrestler, s32 costume) {
    CreateWork *edit = work;
    u8 *record = func_8000B530(wrestler, costume);
    u8 *data;

    bcopy(record, edit->profile, sizeof(edit->profile));
    data = func_8000B5E8(wrestler);
    func_80005EFC(data, edit->moves, data + 0xB8, edit->settings);
    func_8012422C_ovl5(edit);
    func_801244B0_ovl5(edit);
}
#else
void func_80124060_ovl5(s32 arg0, s32 arg1, s32 arg2) {
    s32 data;

    bcopy(func_8000B530(arg1, arg2), arg0 + 0x268, 0x4E);
    data = func_8000B5E8(arg1);
    func_80005EFC(data, arg0 + 0x580, data + 0xB8, arg0 + 0xC58);
    func_8012422C_ovl5(arg0);
    func_801244B0_ovl5(arg0);
}
#endif
