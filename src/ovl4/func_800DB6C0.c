#include "common.h"

extern s16 D_80144818;
extern s16 D_80153194;
extern s16 D_8015319A;
extern s16 D_801531A0;
extern s16 D_801531A2;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DB560 */
void func_800DB560(s32 *, s16, s16, s16, s32);
#endif
#ifdef TARGET_PC /* on PC, the display list's address takes 8 bytes: an s32 would keep half of it */
void func_800DBE60(Gfx **, void *);

void func_800DB6C0(Gfx **arg0) {
    Gfx *sp18;
#else
void func_800DBE60(s32 *, s16 *);

void func_800DB6C0(s32 *arg0) {
    s32 sp18;
#endif
    s16 *p;

    if (D_801531A0 >= 0) {
        if (D_801531A0 != 0x2000) {
            if (D_801531A2 == 0) {
                D_80144818 = 0;
            }
            if (D_80144818 < 0xEF) {
                D_80144818 = D_80144818 + 0x18;
                if (D_80144818 >= 0xF0) {
                    D_80144818 = 0xEF;
                    D_80153194 = 0;
                    func_800173C0(0x89);
                }
            }
            D_8015319A = 0xB4;
        } else {
            if (D_801531A2 > 0) {
                D_80153194 = 0;
            }
            D_8015319A = 0x10;
        }
        sp18 = *arg0;
        if (D_801531A0 != 0x2000) {
            func_800DB560(&sp18, 0xEF - D_80144818, 0xB2, D_80144818 + 0xF0, 0xC6);
        }
        p = &D_80153194;
        if (*p != -1) {
            func_800DBE60(&sp18, p);
        }
        *arg0 = sp18;
        if (D_801531A2 < 3) {
            D_801531A2 += 1;
            return;
        }
        D_801531A0 = -1;
        return;
    }
    if (D_80144818 > 0) {
        sp18 = *arg0;
        func_800DB560(&sp18, 0xEF - D_80144818, 0xB2, D_80144818 + 0xF0, 0xCE);
        *arg0 = sp18;
        D_80144818 = D_80144818 - 0x18;
        if (D_80144818 < 0) {
            D_80144818 = 0;
        }
    }
}
