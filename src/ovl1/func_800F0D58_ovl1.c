#include "common.h"

#ifdef TARGET_PC
/* PC: the record is a TextSlot (port_decls.h), whose image address (unk4) is a pointer; with it this view follows
 * TextSlot's layout. func_800F0C50_ovl1 takes the image's address, as its definition does. */
typedef struct Unk800F0BA4 {
    void *unk0;   /* N64 +0x00: TextSlot's text */
    u8 *unk4;     /* N64 +0x04: TextSlot's image */
    char pad8[4]; /* N64 +0x08: TextSlot's size, not read here */
    s16 unkC;     /* N64 +0x0C: TextSlot's pitch */
} Unk800F0BA4;
_Static_assert(offsetof(Unk800F0BA4, unk4) == offsetof(TextSlot, image) &&
                   offsetof(Unk800F0BA4, unkC) == offsetof(TextSlot, pitch),
               "Unk800F0BA4 follows TextSlot");
u8 func_800F0C50_ovl1(s32, u8 *, s32, s32);
#else
typedef struct Unk800F0BA4 {
    void *unk0;
    s32 unk4;
    char pad8[4];
    s16 unkC;
} Unk800F0BA4;

s32 func_800F0C50_ovl1(u8, s32, s32, s16);
#endif

/* func_800F0D58_ovl1 - name: drawFontText(slot)
 *
 * Draws each character of slot's text into its image (+4) with func_800F0C50_ovl1, moving right by each glyph's width.
 */
void func_800F0D58_ovl1(Unk800F0BA4 *data) {
    s32 w;
    s32 x;
    u8 *p;
    u8 c;

    p = data->unk0;
    c = *p;
    x = 0;
    while (c != 0) {
        p++;
        w = func_800F0C50_ovl1(c, data->unk4, x, data->unkC);
        c = *p;
        x += w;
    }
}
