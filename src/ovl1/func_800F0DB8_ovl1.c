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
#ifdef TARGET_PC
/* PC: Unk800F0BA4 is this file's view of a TextSlot (port_decls.h), and its fields lie where TextSlot's do. */
_Static_assert(offsetof(Unk800F0BA4, unk4) == offsetof(TextSlot, image) &&
                   offsetof(Unk800F0BA4, unk12) == offsetof(TextSlot, flags),
               "Unk800F0BA4 follows TextSlot");
#endif

void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
void *func_800007D4(s32);
#endif
void func_800096D0(u8 *, s32, s32);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_800DF3BC_ovl1 and D_80104C48. func_80009E88 takes the text as uptr (an address,
 * or a number with bit 30 set) and returns the TextSlot, as its PC definition does. */
TextSlot *func_80009E88(uptr, s32);
#else
Unk800F0BA4 *func_80009E88(s32, s32);
s32 func_800DF3BC_ovl1(s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF4F0_ovl1 (it takes and returns a TextSlot *) */
s32 func_800DF4F0_ovl1(Unk800F0BA4 *);
#endif
void func_800F0BA4_ovl1(Unk800F0BA4 *);
void func_800F0D58_ovl1(Unk800F0BA4 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80104C48 */
extern s32 D_80104C48;
#endif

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
#ifdef TARGET_PC
/* PC: text is a MenuKey, an s32 on the N64: the text's address, or a number with bit 30 set (port_decls.h,
 * TEXT_IS_NUMBER: a PC address may have bit 30 set, so it looks at the bits above it too). The result is the TextSlot
 * that func_800DF4F0_ovl1 returns, an address in an s32 on the N64. The slot is read through this file's view
 * Unk800F0BA4, which the _Static_assert above checks against TextSlot. */
TextSlot *func_800F0DB8_ovl1(MenuKey text) {
    u8 buf[0x20];
    Unk800F0BA4 *p = (Unk800F0BA4 *)func_80009E88(text, 0);

    if (p == NULL) {
        return NULL;
    }
    if (p->unk0 == NULL) {
        D_80104C48 = func_800DF3BC_ovl1(0x1DA, 0);
        if (D_80104C48 == NULL) {
            return NULL;
        }
        if (TEXT_IS_NUMBER(text)) {
            p->unk0 = buf;
            func_800096D0(buf, text & 0x3FFFFF, 0);
        } else {
            p->unk0 = (u8 *)text;
        }
        p->unk12 = 0;
        func_800F0BA4_ovl1(p);
        p->unk4 = func_800007D4(p->unk8);
        if (p->unk4 == NULL) {
            p->unk0 = NULL;
            return NULL;
        }
        bzero(p->unk4, p->unk8);
        func_800F0D58_ovl1(p);
        if (TEXT_IS_NUMBER(text)) {
            p->unk0 = (u8 *)text;
        }
    }
    return func_800DF4F0_ovl1((TextSlot *)p);
}
#else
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
#endif
