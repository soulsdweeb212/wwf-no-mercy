#include "common.h"

#ifdef TARGET_PC
/* PC: a row of D_8013046C is port_decls.h's SceneRow, 0x30 bytes, and this file steps from row to row. */
typedef SceneRow Unk8013046C;
#else
typedef struct {
    u8 unk0;
    u8 pad1[0x1B];
} Unk8013046C;
#endif

void func_80015D2C(s32);
void func_800E1DA8_ovl1(s32, s32);
extern s32 D_8009ED1C;
extern s32 D_800A10B0;
#ifdef TARGET_PC
/* PC: overlay 5 writes four s32s from D_801056E0 (its scene's unk4C0, func_80107200_ovl5), so D_801056E0 is one
 * object of 0x10 bytes and D_801056EC is its fourth (pc_rules 3.8). */
extern s32 D_801056E0[4];
#define D_801056EC (D_801056E0[3])
#else
extern s32 D_801056EC;
#endif
extern s32 D_80106518;
extern Unk8013046C D_8013046C[];
extern s32 D_8014B6A0;
extern s32 D_8014B6A4;
extern s32 D_8014B6A8;
extern s32 D_8014B6AC;
extern s32 D_8014B6B0;
extern s16 D_8014B728;
extern s16 D_8014B72A;
extern s16 D_8014B72C;
extern s16 D_8014B72E;
extern s32 D_8015C8D8;
extern s16 D_8015C8E0;
extern s32 D_8015C8E4;
extern s32 D_8015C904;
extern s32 D_8015CCC8;
extern s16 D_8015CCD4;
extern s32 D_8015CCE0;
extern s32 D_8015CCE8;
extern s32 D_8015CCF0;
extern s32 D_8015CCF8;
extern s32 D_8015CD10;
extern s32 D_8015CD44;
extern s16 D_8015CD78;
extern s32 D_8015CD8C;
extern Unk8013046C *D_8016CDB8;

/* func_801178A0_ovl2 - name: startOpening()
 *
 * Starts the opening's scenes: clears overlay 2's scene state, and makes the first row of D_8013046C the current
 * scene (D_8016CDB8), or with bit 4 of D_800A10B0 the first row whose kind (+0x00) is 0x81. Then sets the camera
 * (func_800E1DA8_ovl1) and the rest of the state.
 *
 * Worth knowing:
 *   - What bit 4 of D_800A10B0 means for the main loop is not known (inferred: a start past the logos).
 */
void func_801178A0_ovl2(void) {
    D_8009ED1C = 0;
    D_8015C8E4 = 0;
    D_8015C8D8 = 0;
    D_8015CCC8 = 0;
    D_8015CD44 = 0;
    D_8014B6A0 = D_8014B6A8 = 0;
    D_8015CCE8 = 0;
    D_8015CD10 = 0;
    D_8015C904 = 0;
    D_8015CCE0 = 0;
    D_8014B6A4 = -1;
    if (D_800A10B0 & 4) {
        while (TRUE) {
            D_8016CDB8 = &D_8013046C[D_8014B6A0];
            if (D_8016CDB8->unk0 == 0x81) {
                break;
            }
            D_8014B6A0++;
        }
        D_8014B6A8 = D_8014B6A0;
        D_8014B6A4 = 0;
        D_8015CCF0 = 0;
    } else {
        D_8016CDB8 = D_8013046C;
        D_8015CCF0 = 0;
    }
    D_8015CCF8 = 0;
    D_80106518 = -1;
    func_800E1DA8_ovl1(0x101, 0x101);
    D_801056EC = 1;
    D_8015C8E0 = 0xFF;
    D_8014B72C = -1;
    D_8015CD8C = 0;
    D_8014B728 = 0;
    D_8015CD78 = 0;
    D_8015CCD4 = 0;
    D_8014B6B0 = 0;
    D_8014B6AC = 0;
    D_8014B72A = 0;
    D_8014B72E = 10;
    func_80015D2C(1);
}
