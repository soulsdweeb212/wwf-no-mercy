#include "common.h"

#ifdef TARGET_PC
/* PC: the entry's layout is TextSlot's (port_decls.h); id is the text's address. */
typedef struct Key {
    uptr id;
    u8 pad4[offsetof(TextSlot, flags) - 8];
#else
typedef struct Key {
    s32 id;
    u8 pad4[0xE];
#endif
    u16 unk12;
    u16 unk14;
    u16 unk16;
    s32 unk18;
} Key;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80091C84 */
extern Key *D_80091C84;
#endif
void func_80008694(Key *);

#ifdef TARGET_PC
/* PC: arg0 is an address, or a number with bit 30 set. */
_Static_assert(sizeof(Key) == sizeof(TextSlot) && offsetof(Key, unk18) == offsetof(TextSlot, sum), "Key's layout");

TextSlot *func_80009E88(uptr arg0, s32 arg1) {
#else
Key *func_80009E88(s32 arg0, s32 arg1) {
#endif
    Key k;
    Key *p;
    s32 i;

    k.id = arg0;
    k.unk12 = arg1;
    func_80008694(&k);
    i = 0;
#ifdef TARGET_PC
    p = (Key *)D_80091C84;
#else
    p = D_80091C84;
#endif
    for (; i < 0x80; i++, p++) {
        if (p->id == arg0 && p->unk12 == arg1 && p->unk18 == k.unk18 && p->unk14 == k.unk14) {
#ifdef TARGET_PC
            return (TextSlot *)p;
#else
            return p;
#endif
        }
    }
#ifdef TARGET_PC
    p = (Key *)D_80091C84;
#else
    p = D_80091C84;
#endif
    for (i = 0; i < 0x80; i++, p++) {
        if (p->id == 0) {
            p->unk14 = k.unk14;
            p->unk18 = k.unk18;
#ifdef TARGET_PC
            return (TextSlot *)p;
#else
            return p;
#endif
        }
    }
    return NULL;
}
