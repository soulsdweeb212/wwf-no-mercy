#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
s32 *func_800007D4(s32);
#endif
s32 func_8000B004();
s32 func_8000B1FC();
s32 func_8000B250();
s32 bzero(s32 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80047E90 and D_80047E94 */
extern s32 *D_80047E90;
extern s32 *D_80047E94;
#endif
extern s32 D_80069670;
extern s32 D_800696C0;

void func_8000B280(void) {
    s32 *buf;
    s32 *buf2;

    bzero(&D_80069670, 0x4E);
    bzero(&D_800696C0, 0xD8);
    if (D_80047E90 == NULL) {
        buf = func_800007D4(0x46E0);
#ifdef TARGET_PC
        /* PC: port_decls.h declares D_80047E94 as a byte pointer. */
        D_80047E94 = (u8 *)buf;
#else
        D_80047E94 = buf;
#endif
        bzero(buf, 0xD8);
        buf2 = func_800007D4(0x6660);
#ifdef TARGET_PC
        /* PC: port_decls.h declares D_80047E90 as a byte pointer. */
        D_80047E90 = (u8 *)buf2;
#else
        D_80047E90 = buf2;
#endif
        bzero(buf2, 0x4E);
    }
    func_8000B1FC();
    func_8000B004();
    func_8000B250();
}
