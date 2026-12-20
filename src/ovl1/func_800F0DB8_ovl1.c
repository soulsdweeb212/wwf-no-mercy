#include "common.h"

typedef struct {
    u8 *unk0;
    void *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Unk800F0BA4;

void bzero(void *, s32);
void *func_800007D4(s32);
void func_800096D0(u8 *, s32, s32);
Unk800F0BA4 *func_80009E88(s32, s32);
s32 func_800DF3BC_ovl1(s32, s32);
s32 func_800DF4F0_ovl1(Unk800F0BA4 *);
void func_800F0BA4_ovl1(Unk800F0BA4 *);
void func_800F0D58_ovl1(Unk800F0BA4 *);
extern s32 D_80104C48;

/* func_800F0DB8_ovl1 - name: makeFontText(text)
 *
 * The cache entry of text drawn in overlay 1's font: finds or claims its text slot (func_80009E88); a new one gets the
 * font (resource 0x1DA, D_80104C48), the text (a number with bit 30 set is first written in digits), its size
 * (measureFontText), an image from the heap, cleared and drawn (drawFontText). Returns the slot as menuCacheAddText
 * (func_800DF4F0_ovl1) gives it back (NULL when the cache is full), or 0.
 *
 * Worth knowing:
 *   - func_800DF4F0_ovl1 takes and returns the slot's address in an s32, and so does this function.
 */
s32 func_800F0DB8_ovl1(s32 arg0) {
    u8 buf[0x20];
    Unk800F0BA4 *p = func_80009E88(arg0, 0);

    if (p == NULL) {
        return 0;
    }
    if (p->unk0 == NULL) {
        D_80104C48 = func_800DF3BC_ovl1(0x1DA, 0);
        if (D_80104C48 == 0) {
            return 0;
        }
        if (arg0 & 0x40000000) {
            p->unk0 = buf;
            func_800096D0(buf, arg0 & 0x3FFFFF, 0);
        } else {
            p->unk0 = (u8 *) arg0;
        }
        p->unk12 = 0;
        func_800F0BA4_ovl1(p);
        p->unk4 = func_800007D4(p->unk8);
        if (p->unk4 == NULL) {
            p->unk0 = NULL;
            return 0;
        }
        bzero(p->unk4, p->unk8);
        func_800F0D58_ovl1(p);
        if (arg0 & 0x40000000) {
            p->unk0 = (u8 *) arg0;
        }
    }
    return func_800DF4F0_ovl1(p);
}
