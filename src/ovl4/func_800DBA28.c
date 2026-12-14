#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 and func_8000A888 */
s32 func_80007F94(s32, s32);
s32 func_8000A888(s16, s32);
#endif
s16 func_80013F8C(s16);
extern s32 D_800A8958[];

#ifdef TARGET_PC /* on PC, arg0 is the address that func_80007F94 copies the string to */
void func_800DBA28(u8 *arg0, s16 arg1) {
#else
void func_800DBA28(s32 arg0, s16 arg1) {
#endif
    func_80007F94(arg0, func_8000A888(func_80013F8C(arg1), D_800A8958[arg1]));
}

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80009F6C, func_8000A1BC and func_8000A830 */
s32 func_80009F6C(s32, s32);
void func_8000A1BC(s32, s16);
s32 func_8000A830(s16, s16, s16);
#endif
#ifndef TARGET_PC /* nothing in this file uses them; on PC they are fields of one record */
extern s16 D_80153194;
extern s32 D_8015319C;
#endif
extern s16 D_801531A0;
extern s16 D_801531A2;


#ifdef TARGET_PC /* on PC, port.h's SceneNode, whose addresses take 8 bytes each */
typedef SceneNode Ob;
#else
typedef struct { u32 flags; u8 pad[0x20]; f32 f24; } In;
typedef struct { u8 pad[0x14]; In *in; } Ob;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4 */
void func_800015B4(Ob *, s32, f32, f32, f32);
#endif
void func_80002268(Ob *);
void func_8000FA54(Ob *, s32, f32, f32);

