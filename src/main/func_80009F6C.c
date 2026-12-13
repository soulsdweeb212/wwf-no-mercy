#include "common.h"

typedef struct Slot { void *src; void *buf; s32 size; u8 pad[6]; u16 flags; } Slot;
extern s32 D_80045978;
extern s32 D_80069664;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 and func_8000093C */
s32 func_800007D4(s32);
void func_8000093C(s32);
#endif
void func_80008E9C(Slot *, s32);
void func_800090CC(Slot *, s32);
void func_800096D0(void *, s32, s32);
void func_80009B30(Slot *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80009DD0 */
void func_80009DD0(Slot *, s32, s32);
#endif
#ifdef TARGET_PC
TextSlot *func_80009E88(uptr, s32);
#else
Slot *func_80009E88(u32, s32);
#endif
void bzero(void *, s32);

#ifdef TARGET_PC
/* PC: arg0 is the address of a text, or a number with bit 30 set (port_decls.h, TEXT_IS_NUMBER). tmpbuf is a heap
 * block's address, an s32 on the N64. */
_Static_assert(sizeof(Slot) == offsetof(TextSlot, length) + 4 && offsetof(Slot, flags) == offsetof(TextSlot, flags),
               "Slot's layout");

TextSlot *func_80009F6C(uptr arg0, u16 arg1) {
    u8 tmp[32];
    Slot *s;
    void *tmpbuf;
    s32 size, mode, sz;
#else
Slot *func_80009F6C(u32 arg0, u16 arg1) {
    u8 tmp[32];
    Slot *s;
    s32 size, tmpbuf, mode, sz;
#endif
    s32 id = arg1;

#ifdef TARGET_PC
    s = (Slot *)func_80009E88(arg0, id);
#else
    s = func_80009E88(arg0, id);
#endif
    if (s == NULL) return NULL;
    if (s->src == NULL) {
#ifdef TARGET_PC
    if (TEXT_IS_NUMBER(arg0)) {
#else
    if (arg0 & 0x40000000) {
#endif
        s->src = tmp;
        func_800096D0(tmp, arg0 & 0x3FFFFF, id);
    } else {
        s->src = (void *)arg0;
    }
    switch (arg1 & 0x30) {
    case 0x10: D_80069664 = 8; break;
    case 0x20: D_80069664 = 2; break;
    case 0x30: D_80069664 = 1; break;
    default: D_80069664 = 0; break;
    }
    s->flags = arg1;
    func_80008E9C(s, arg1);
    size = s->size;
    if (arg1 & 0x30) {
        size += size * D_80069664 / 4;
    }
    if ((D_80045978 != 0 && (u32)(D_80045978 + size) > 0x7FFF) || s->buf != NULL) {
        s->src = NULL;
        return NULL;
    }
    s->buf = (void *)func_800007D4(s->size);
    if (s->buf == NULL) {
        s->src = NULL;
        return NULL;
    }
    sz = s->size;
    mode = arg1 & 0x30;
#ifdef TARGET_PC
    tmpbuf = NULL;
#else
    tmpbuf = 0;
#endif
    if (mode) tmpbuf = func_800007D4(sz);
    bzero(s->buf, s->size);
    func_800090CC(s, arg1);
#ifdef TARGET_PC
    if (TEXT_IS_NUMBER(arg0)) s->src = (void *)arg0;
#else
    if (arg0 & 0x40000000) s->src = (void *)arg0;
#endif
    if (arg1 & 8) func_80009B30(s, arg1);
    if (tmpbuf) {
        if (mode) func_80009DD0(s, tmpbuf, mode);
        func_8000093C(tmpbuf);
    }
    D_80045978 += size;
    }
#ifdef TARGET_PC
    return (TextSlot *)s;
#else
    return s;
#endif
}
