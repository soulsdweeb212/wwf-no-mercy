#include "common.h"

#ifdef TARGET_PC
/* PC: both words are addresses; the layout is TextSlot's (port_decls.h). */
typedef struct Obj {
    uptr unk0;
    u8 *unk4;
} Obj;
_Static_assert(offsetof(Obj, unk4) == offsetof(TextSlot, image), "Obj's layout");

extern u8 *D_8009EDD8;
#else
typedef struct Obj {
    u32 unk0;
    s32 unk4;
} Obj;

extern u32 D_8009EDD8;
#endif

void func_8000093C(void *);
void func_80008214(u8 *);

#ifdef TARGET_PC
/* PC: port_decls.h declares the entry void *, because the callers have views of their own. */
void func_8000A1BC(void *slot) {
    Obj *obj = slot;
#else
void func_8000A1BC(Obj *obj) {
#endif
    if (obj->unk0 != 0) {
#ifdef TARGET_PC
        if (obj->unk0 >= (uptr)D_8009EDD8 && obj->unk0 < (uptr)(D_8009EDD8 + 0xDC0)) {
            func_80008214((u8 *)obj->unk0);
#else
        if (obj->unk0 >= D_8009EDD8 && obj->unk0 < D_8009EDD8 + 0xDC0) {
            func_80008214(obj->unk0);
#endif
        }
        func_8000093C(obj->unk4);
        obj->unk4 = 0;
        obj->unk0 = 0;
    }
}
