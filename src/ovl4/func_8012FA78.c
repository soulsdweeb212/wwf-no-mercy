#include "common.h"

typedef struct {
  u8 p0[0xA0];
  s16 fA0;
  s16 fA2;
  s16 fA4;
  s16 fA6;
  u8 p1[0x2ED - 0xA8];
  u8 f2ED;
  u8 p2[0x358 - 0x2EE];
} E;
extern E D_80159990[4];
extern char D_801593A8[];
extern s32 D_801593D8[4];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F980 and func_8012F9CC */
void func_8012F980(void *, s16, s32);
void func_8012F9CC(void *, void *, s32);
#endif
s32 func_8012FBD0(s32, void *);

#define AT(o) ((E *)((char *)D_80159990 + (o)))

void func_8012FA78(void) {
    s32 i;
    char *v;
    E *base = D_80159990;
    s16 *q;
    s32 *w;
    s32 off;
    E *cur;
    for (i = 0, q = &base->fA2, w = D_801593D8; i < 4; q = (s16 *)((char *)q + 0x358), w++, i++) {
        off = i * sizeof(E);
        if (AT(off)->fA0 != -1) {
            v = D_801593A8;
            v += i * 12;
            if (func_8012FBD0(i, v) == 0) {
                v = 0;
            }
            if (*q <= 0) {
                if (AT(off)->f2ED == 0) {
#ifdef TARGET_PC
                    cur = AT(off); /* PC: the N64 adds the offset to the address in an s32, which is too narrow */
#else
                    cur = (E *)(off + (s32)base);
#endif
                    func_8012F9CC(cur, v, *w);
                    continue;
                }
#ifdef TARGET_PC
                cur = AT(off); /* PC: as above */
#else
                cur = (E *)(off + (s32)base);
#endif
                func_8012F980(cur, AT(off)->fA6, 0);
            }
            func_8012F9CC(&base[i], v, *w);
            if (*q > 0) {
                base[i].fA4 = AT(off)->fA4 + 1;
                base[i].fA2 = AT(off)->fA2 - 1;
            }
        }
    }
}
