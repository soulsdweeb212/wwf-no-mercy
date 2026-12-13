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
Slot *func_80009E88(u32, s32);
void bzero(void *, s32);

Slot *func_80009F6C(u32 arg0, u16 arg1) {
    u8 tmp[32];
    Slot *s;
    s32 size, tmpbuf, mode, sz;
    s32 id = arg1;

    s = func_80009E88(arg0, id);
    if (s == NULL) return NULL;
    if (s->src == NULL) {
    if (arg0 & 0x40000000) {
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
    tmpbuf = 0;
    if (mode) tmpbuf = func_800007D4(sz);
    bzero(s->buf, s->size);
    func_800090CC(s, arg1);
    if (arg0 & 0x40000000) s->src = (void *)arg0;
    if (arg1 & 8) func_80009B30(s, arg1);
    if (tmpbuf) {
        if (mode) func_80009DD0(s, tmpbuf, mode);
        func_8000093C(tmpbuf);
    }
    D_80045978 += size;
    }
    return s;
}
