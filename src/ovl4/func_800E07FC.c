#include "common.h"

#ifdef TARGET_PC /* on PC, port.h's SpritePair: the two addresses take 8 bytes each */
typedef SpritePair Image;
#else
typedef struct {
    s32 unk0;
    s32 unk4;
} Image;
#endif

typedef struct {
    u8 pad0[0x14];
    u32 *flags;
} Sprite;

extern s16 D_80144C28[4];
extern Image D_80157CD0[];
extern u8 D_80157E10[];
extern u32 *D_80157D44;
extern u32 *D_80157E5C;
extern s8 D_80157F5C;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s32);
#endif
void func_800DC818(void *, Image *);

void func_800E07FC(s16 arg0) {
    if (arg0 != D_80157F5C && arg0 < 12) {
        D_80157F5C = arg0;
        if (arg0 < 4) {
            func_800173C0(D_80144C28[arg0]);
            if (arg0 == 0) {
                func_800173C0(0x46);
            }
        }
        func_800DC818(D_80157E10, &D_80157CD0[D_80157F5C]);
        *D_80157D44 &= ~0x80;
        *D_80157E5C &= ~0x80;
    }
}
