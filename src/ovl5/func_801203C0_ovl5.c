#include "common.h"

#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150648 for a variable of its own; overlay 5's is D_80150648_ovl5. Page is port_decls.h's
 * CreatePage (the page to go back to, at +4, is an address). */
#define D_80150648 D_80150648_ovl5
typedef CreatePage Page;
#else
typedef struct { s32 unk0; s32 unk4; } Page;
#endif
typedef struct {
    s8 pad0[0xE];
    u16 trig;
    s8 pad10[8];
    Page *page;
    s8 pad1C[0x54];
    s32 unk70;
    s8 pad74[0x1E4];
    s32 unk258;
    s32 unk25C;
    s8 pad260[0x264];
    s32 unk4C4;
    s8 pad4C8[0x7FE];
    s8 unkCC6;
} Work;

void func_80108548_ovl5(s16, u32);
void func_80121BD0_ovl5(u8);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80123074_ovl5 (u8 parameters) */
void func_80123074_ovl5(s32, u8, s32, s32);
#endif
void func_8012499C_ovl5(Work *);
#ifdef TARGET_PC
/* PC: the definitions' types. func_80136C7C_ovl5's group is a u8 (group C's section of port_decls.h declares the
 * same). func_801386E0_ovl5 reads a parameter, the screen's record (its buttons at +0x0E), that the N64 C does not
 * pass: at the jal a0 still holds arg0 (only s0 is set from it before), so the PC passes arg0; it returns the
 * window's state, 0 to 4, of which the N64 reads the low byte. */
void func_80136C7C_ovl5(s32 message, u8 group);
s32 func_801386E0_ovl5(void *work);
#else
void func_80136C7C_ovl5(s32, s32);
u8 func_801386E0_ovl5(void);
#endif
extern u8 D_80150610;
extern s32 D_80150620;
extern s8 D_80150624;
extern s32 D_80150640;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80150644 and D_80150648 (CreatePage *) */
extern s32 *D_80150644;
extern s32 D_80150648;
#endif
extern s32 D_8016DA2C;

s32 func_801203C0_ovl5(Work *arg0) {
#ifdef TARGET_PC
    /* PC: arg0, which the N64 leaves in a0 (above). */
    s32 r = func_801386E0_ovl5(arg0);
#else
    s32 r = func_801386E0_ovl5();
#endif

    if (r == 1) {
        return 0;
    }
    if (r == 3) {
        D_80150620 = 1;
    }
    if (r == 4) {
        D_80150620 = 0;
    }
    if (D_80150620 == 2) {
#ifdef TARGET_PC
        /* PC: the page that the next screen starts with lies in this screen's record at +0x70 (its PC layout is
         * the next wave's). */
        D_80150644 = (CreatePage *)&arg0->unk70;
#else
        D_80150644 = &arg0->unk70;
#endif
        D_80150648 = 0;
        D_80150640 = 3;
        func_8012499C_ovl5(arg0);
        arg0->unkCC6 = 2;
        return 0;
    }
    if (D_80150620 == 1) {
        func_80121BD0_ovl5(0);
        func_80123074_ovl5(arg0->page->unk0, D_80150610, 0, -1);
        D_8016DA2C = 0xF;
        D_80150624 = 1;
        func_80108548_ovl5(0x402, 0x80);
        D_80150620 = 2;
        return 0;
    }
    if (arg0->trig & 0x8000) {
        if (arg0->unk258 & 0x8000) {
            D_80150620 = 1;
        } else {
            func_80136C7C_ovl5(8, 2);
        }
        return 0;
    }
    if (arg0->trig & 0x4000) {
        func_80108548_ovl5(0x403, 0x80);
        D_80150644 = 0;
        D_80150640 = 3;
        D_80150648 = arg0->page->unk4;
        return 0;
    }
    return 1;
}
