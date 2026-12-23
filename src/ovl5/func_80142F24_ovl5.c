#include "common.h"

#ifdef TARGET_PC
/* PC: the pictures are port.h's SpritePairs, and port_decls.h declares func_8000093C. */
typedef SpritePair Image;
#else
typedef struct {
    s32 unk0;
    s32 unk4;
} Image;

void func_8000093C(s32);
#endif
void func_80010120(Image *);
#ifdef TARGET_PC
/* PC: the fonts' buffers are pointers (func_80142C60_ovl5 fills them). */
extern u8 *D_8016D7C0[7];
extern u16 *D_8016D7DC;
extern u8 *D_8016D7E0[0x16];
extern u16 *D_8016D838;
#else
extern s32 D_8016D7C0[7];
extern s32 D_8016D7DC;
extern s32 D_8016D7E0[0x16];
extern s32 D_8016D838;
#endif
extern Image D_8016D83C, D_8016D844, D_8016D84C, D_8016D854, D_8016D85C, D_8016D864;
extern Image D_8016D86C, D_8016D874, D_8016D87C, D_8016D884, D_8016D88C, D_8016D894;

void func_80142F24_ovl5(void) {
    s32 i;

    if (D_8016D7DC != 0) {
        func_8000093C(D_8016D7DC);
        D_8016D7DC = 0;
    }
    for (i = 0; i < 7; i++) {
        if (D_8016D7C0[i] != 0) {
            func_8000093C(D_8016D7C0[i]);
            D_8016D7C0[i] = 0;
        }
    }
    if (D_8016D838 != 0) {
        func_8000093C(D_8016D838);
        D_8016D838 = 0;
    }
    for (i = 0; i < 0x16; i++) {
        if (D_8016D7E0[i] != 0) {
            func_8000093C(D_8016D7E0[i]);
            D_8016D7E0[i] = 0;
        }
    }
    func_80010120(&D_8016D83C);
    func_80010120(&D_8016D844);
    func_80010120(&D_8016D84C);
    func_80010120(&D_8016D854);
    func_80010120(&D_8016D85C);
    func_80010120(&D_8016D864);
    func_80010120(&D_8016D86C);
    func_80010120(&D_8016D874);
    func_80010120(&D_8016D87C);
    func_80010120(&D_8016D884);
    func_80010120(&D_8016D88C);
    func_80010120(&D_8016D894);
}
