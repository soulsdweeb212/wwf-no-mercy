#include "common.h"

typedef struct {
    u8 unk0;
    s8 unk1;
    u16 unk2;
    u16 unk4;
} Evt;

s32 func_800E87E0_ovl1(s32, s32);
#ifndef TARGET_PC /* on PC, func_80118390_ovl2 takes no parameter (below) */
void func_80118390_ovl2(s32);
#else
void func_80118390_ovl2(void);
#endif
extern s32 D_800457A0;
extern s32 D_801056D0;
extern s32 D_801064C0;
#ifndef TARGET_PC /* on PC, the call below does not pass D_80130360's entry */
extern s32 D_80130360[];
#endif
extern s32 D_8014B6A0;
extern s32 D_8014B6A8;
extern s16 D_8014B72A;
extern s32 D_8015C904;
extern s32 D_8015CCE0;
extern s32 D_8015CCF0;
extern s32 D_8015CCF8;
extern s32 D_8015CD44;
extern s32 D_8015CD80;
extern Evt *D_8016CDB8;

/* func_8011A428_ovl2 - name: runSceneFrame()
 *
 * One frame of the opening's current scene: runs its events (updateSceneEvents, func_80118390_ovl2), moves the
 * scene fade D_8015CCF0 towards 0 by D_8015CD80 (when it gets there and no fade is asked, D_800457A0 = 0, the screen
 * fade D_801056D0 becomes 0), and, when the scene's row D_8016CDB8 has a length (+4), acts on it:
 *   - its fade kind (+2 & 0xF): 0xA sets the scene fade to 0xFF, to fall by 0x20; 1 to 8: over the last 8, 0x20,
 *     0x40 or 4 ticks before the scene's end D_8015C904 (kinds 1-2, 3-4, 5-6, 7-8), the scene fade is set each frame
 *     from how far the scene's clock D_8015CCE0 is into them, negative for odd kinds;
 *   - once the clock reaches the scene's end: with flag 0x40 of +2 sets D_800457A0 to -1, else counts
 *     D_8014B6A0 on; when it will reach it this frame, sets D_8014B6A8 to D_8014B6A0 + 1.
 * Then, when no fade is asked (D_800457A0 = 0), the screen fade follows the scene fade, or goes to 0 by D_8014B72A
 * (func_800E87E0_ovl1). Adds the frame's ticks D_801064C0 to the clock and counts D_8015CD44.
 *
 * Worth knowing:
 *   - The C passes D_80130360[D_8015CCF8] to func_80118390_ovl2, which reads no parameter (every path sets a0
 *     before it reads it).
 *   - That D_8014B6A0 is the next scene's number is inferred.
 */
void func_8011A428_ovl2(void) {
    s32 k;
    s32 n;
    s32 m;

#ifdef TARGET_PC
    /* PC: func_80118390_ovl2 reads no parameter (every path writes a0 before its first call, and nothing reads it
     * before), so the picture set's address that the N64 passes is not passed. */
    func_80118390_ovl2();
#else
    func_80118390_ovl2(D_80130360[D_8015CCF8]);
#endif
    if (D_8015CCF0 != 0) {
        if (D_8015CCF0 < 0) {
            D_8015CCF0 += D_8015CD80;
            if (D_8015CCF0 > 0) {
                D_8015CCF0 = 0;
            }
        } else {
            D_8015CCF0 -= D_8015CD80;
            if (D_8015CCF0 < 0) {
                D_8015CCF0 = 0;
            }
        }
        if (D_8015CCF0 == 0 && D_800457A0 == 0) {
            D_801056D0 = 0;
        }
    }
    if (D_8016CDB8->unk4 != 0) {
        k = D_8016CDB8->unk2 & 0xF;
        if (k == 0xA) {
            D_8015CCF0 = 0xFF;
            D_8015CD80 = 0x20;
        } else {
            switch (k) {
            case 7:
            case 8:
                n = 4;
                break;
            case 1:
            case 2:
                n = 8;
                break;
            case 3:
            case 4:
                n = 0x20;
                break;
            case 5:
            case 6:
                n = 0x40;
                break;
            default:
                n = 0;
                break;
            }
            if (n != 0) {
                m = D_8015C904 - n;
                if (m < D_8015CCE0) {
                    D_8015CD80 = 0x100 / n;
                    D_8015CCF0 = (D_8015CCE0 - m) * 256 / n;
                    if (D_8016CDB8->unk2 & 1) {
                        D_8015CCF0 = -D_8015CCF0;
                    }
                }
            }
        }
        if (D_8015CCE0 >= D_8015C904) {
            if (D_8016CDB8->unk2 & 0x40) {
                D_800457A0 = -1;
            } else {
                D_8014B6A0++;
            }
        }
        if (D_8015CCE0 + D_801064C0 >= D_8015C904) {
            D_8014B6A8 = D_8014B6A0 + 1;
        }
    }
    if (D_800457A0 == 0) {
        if (D_8015CCF0 != 0) {
            D_801056D0 = D_8015CCF0;
        } else {
            func_800E87E0_ovl1(0, D_8014B72A);
        }
    }
    D_8015CCE0 += D_801064C0;
    D_8015CD44++;
}
