#include "common.h"

extern s16 D_80144818;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80153194, the record that has all its fields */
extern s16 D_80153194;
extern s16 D_8015319A;
#endif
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
#ifdef TARGET_PC
    TextSprite *p;
#else
    s16 *p;
#endif

    if (D_801531A0 >= 0) {
        if (D_801531A0 != 0x2000) {
            if (D_801531A2 == 0) {
                D_80144818 = 0;
            }
            if (D_80144818 < 0xEF) {
                D_80144818 = D_80144818 + 0x18;
                if (D_80144818 >= 0xF0) {
                    D_80144818 = 0xEF;
#ifdef TARGET_PC
                    D_80153194.id = 0;
#else
                    D_80153194 = 0;
#endif
                    func_800173C0(0x89);
                }
            }
#ifdef TARGET_PC
            D_80153194.y = 0xB4;
#else
            D_8015319A = 0xB4;
#endif
        } else {
            if (D_801531A2 > 0) {
#ifdef TARGET_PC
                D_80153194.id = 0;
#else
                D_80153194 = 0;
#endif
            }
#ifdef TARGET_PC
            D_80153194.y = 0x10;
#else
            D_8015319A = 0x10;
#endif
        }
        sp18 = *arg0;
        if (D_801531A0 != 0x2000) {
            func_800DB560(&sp18, 0xEF - D_80144818, 0xB2, D_80144818 + 0xF0, 0xC6);
        }
        p = &D_80153194;
#ifdef TARGET_PC
        if (p->id != -1) {
#else
        if (*p != -1) {
#endif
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
