#include "common.h"

extern u8 D_80144820[];

s32 func_800E161C(u8 c) {
    u8 *p = D_80144820;
    u8 i = 0;
    do {
        if (*p++ == c) return i;
        i++;
    } while (*p != 0);
    return 0;
}

#ifndef TARGET_PC /* nothing in this file uses them; on PC they are parts of port_decls.h's arrays */
typedef struct { s32 a; s32 b; } P8;
extern P8 D_80155B30[];
extern u8 D_801578C0[];
#endif
void bcopy(void *, s32, s32);
void func_800E1830(s16);


extern s8 D_800A9462;
extern s16 D_80154622;
extern s16 D_80154628[];
#ifndef TARGET_PC /* nothing in this file uses them; on PC they are parts of port_decls.h's arrays */
extern s32 *D_80153A9C[];
extern s32 *D_80153C54[];
#endif


void func_800030D8(void);
void func_8000FFE4(void *);
void func_80011EE0(void);
void func_80014678(s16);
void func_800182C0(void);
void func_8001B39C(void);
void func_80024AE4(void);
void func_80025B4C(void);
void func_800DBD10(void);
void func_800DE6EC(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80047EB0 */
extern s16 D_80047EB0;
#endif
extern u8 D_800A10CC[];
#ifndef TARGET_PC /* nothing in this file uses it; on PC it is port.h's SceneNode */
extern u8 D_80158F18[];
#endif
extern u16 D_8016B920[];

