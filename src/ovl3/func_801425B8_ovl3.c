#include "common.h"

typedef struct {
    u8 unk0[6];
    s8 unk6;
    s8 unk7;
    u8 unk8[2];
} Row;

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x61];
    u8 unk61;
    u16 unk62;
    u8 pad64[0x10];
    u8 unk74[0x14];
} Part;
#endif

s32 func_801424FC_ovl3(u32);
u16 *func_801425B0_ovl3(s32);
extern Row D_8014F7AC[];
extern u8 D_801064E0[];
extern u8 D_80105B68[];
extern u16 D_801064C4[];

void func_801425B8_ovl3(Part *arg0) {
#ifdef TARGET_PC
    /* PC: the N64 reads the byte +0x61, the low byte of the u16 at +0x60; the text at +0x74 is MenuEntry's text74 */
    u8 kind = arg0->unk60 & 0xFF;
    s32 bits = func_801424FC_ovl3(kind);
    u16 *pal = func_801425B0_ovl3(kind);
#else
    s32 bits = func_801424FC_ovl3(arg0->unk61);
    u16 *pal = func_801425B0_ovl3(arg0->unk61);
#endif
    u8 *p;
    Row *row;
    s32 i;
    s32 j;
    u32 c;

    arg0->unk62 = (arg0->unk62 & 0x300) | bits;
#ifdef TARGET_PC
    /* PC: as above */
    row = &D_8014F7AC[kind];
    p = arg0->text74;
#else
    row = &D_8014F7AC[arg0->unk61];
    p = arg0->unk74;
#endif
    if (row->unk7 != 0) {
        bits &= 0x3F;
        for (i = 0, j = 0; i < 6; i++) {
            if ((bits >> i) & 1) {
                p[j] = D_801064E0[i + row->unk6];
                D_80105B68[j] = D_801064E0[i + row->unk6];
                if (pal != NULL) {
                    c = pal[i];
                    D_801064C4[j + 1] = (c >> 11) | ((c >> 1) & 0x3E0) | ((c << 9) & 0x7C00);
                } else {
                    D_801064C4[j + 1] = 0;
                }
                j++;
            }
        }
    }
}
