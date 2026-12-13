#include "common.h"

extern u8 D_80063560[];
extern u8 D_80069660;
extern s32 D_8004597C;
extern s32 D_800A8958[];
extern u16 D_800BD900[];

u8 *func_80008D50(s32 i);

s32 func_80008A58(u8 c);

s32 func_80008824(u8 *p);

typedef struct {
#ifdef TARGET_PC
    /* PC: the entry's layout is TextSlot's (port_decls.h). */
    u8 *str;
    u8 pad[offsetof(TextSlot, flags) - 8];
#else
    u8 *str;
    u8 pad[0xE];
#endif
    u16 flags;
    u16 cnt;
    s32 sum;
} S8694;

void func_80008694(S8694 *s) {
    u8 *p = s->str;
    s->sum = 0;
    s->cnt = 0;
#ifdef TARGET_PC
    /* PC: an address can have bit 30 set here (port_decls.h). */
    if (!TEXT_IS_NUMBER(s->str)) {
#else
    if (!((u32)s->str & 0x40000000)) {
#endif
        while (*p != 0) {
            if ((s->flags & 1) && *p == 10) break;
            s->sum += *p << ((*p + s->cnt) & 0xF);
            p++;
            s->cnt++;
        }
    }
}
