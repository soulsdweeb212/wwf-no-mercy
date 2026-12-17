#include "common.h"

#ifdef TARGET_PC
/* PC: the record is a TextSlot (port_decls.h), whose image address (unk4) is a pointer; with it this view follows
 * TextSlot's layout. */
typedef struct {
    u8 *unk0;  /* N64 +0x00: TextSlot's text */
    u8 *unk4;  /* N64 +0x04: TextSlot's image */
    s32 unk8;  /* N64 +0x08: TextSlot's size */
    s16 unkC;  /* N64 +0x0C: TextSlot's pitch */
    s16 unkE;  /* N64 +0x0E: TextSlot's height */
    s16 unk10; /* N64 +0x10: TextSlot's width */
} Unk800F0BA4;
_Static_assert(offsetof(Unk800F0BA4, unk8) == offsetof(TextSlot, size) &&
                   offsetof(Unk800F0BA4, unk10) == offsetof(TextSlot, width),
               "Unk800F0BA4 follows TextSlot");
#else
typedef struct {
    u8 *unk0;
    s32 unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk800F0BA4;
#endif

#ifdef TARGET_PC
/* PC: func_800F0B84_ovl1 takes an s32 and returns a u8, as its definition does. */
u8 func_800F0B84_ovl1(s32);
#else
s32 func_800F0B84_ovl1(u8);
#endif

/* func_800F0BA4_ovl1 - name: measureFontText(slot)
 *
 * Measures the text of slot in overlay 1's font: width (+0x10, the widest), height 25 (+0xE), pitch rounded up to 16
 * (+0xC) and the size of its image at 4 bits a pixel (+8).
 */
void func_800F0BA4_ovl1(Unk800F0BA4 *arg0) {
    s32 w;
    u8 *s;
    s32 max;
    s32 pad[2];
    s16 t;

    s = arg0->unk0;
    max = 0;
    w = 0;
    while (*s != 0) {
        w += func_800F0B84_ovl1(*s++);
        if (max < w) {
            max = w;
        }
    }
    arg0->unkE = 0x19;
    t = (max + 0x12) & ~0xF;
    arg0->unk10 = max + 1;
    arg0->unk8 = ((arg0->unkC = t) * arg0->unkE) >> 1;
}
