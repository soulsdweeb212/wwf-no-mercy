#include "common.h"

#ifdef TARGET_PC
/* PC: the pages are port_decls.h's Ovl5Page, and D_80147108 holds the addresses of their functions
 * (Ovl5PageFunctions), which the N64 version copies as s32s. */
void func_801077D8_ovl5(Ovl5Page *page) {
    s32 i;

    for (i = 0; i < 0x1C; i++) {
        page->unk0 = 0;
        page->unk4 = NULL;
        page->unk8 = D_80147108[i].open;
        page->unkC = D_80147108[i].close;
        page->unk10 = D_80147108[i].frame;
        page++;
    }
}
#else
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Ent14;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Row80147108;

extern Row80147108 D_80147108[];

void func_801077D8_ovl5(Ent14 *arg0) {
    s32 i;

    for (i = 0; i < 0x1C; i++) {
        arg0->unk0 = 0;
        arg0->unk4 = 0;
        arg0->unk8 = D_80147108[i].unk0;
        arg0->unkC = D_80147108[i].unk4;
        arg0->unk10 = D_80147108[i].unk8;
        arg0++;
    }
}
#endif
