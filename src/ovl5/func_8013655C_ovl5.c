#include "common.h"

typedef struct {
    u8 pad0[0x3E];
    s16 unk3E[4];
    s16 unk46[4];
} Rec;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 and func_80005EFC */
void *func_800007D4(s32);
#endif
void func_8000093C(void *);
u8 *func_8000B5E8(s32);
void func_80005EC0(void *, void *, void *, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 and func_80005EFC */
void func_80005EFC(void *, void *, void *, void *);
#endif

/* Takes the arg1 ids of arg0 (those below 0xB01) out of the lists of records 0xA01-0xA12 and 0xB01-0xB12. */
void func_8013655C_ovl5(s32 *arg0, s32 arg1) {
    s32 i;
    s32 j;
    u8 changed;
    void *buf;
    Rec *w;
    u8 *p;

    buf = func_800007D4(0x6D8);
    w = func_800007D4(0x6E);
    for (i = 0; i < 0x24; i++) {
        p = func_8000B5E8(i < 0x12 ? i + 0xA01 : i + 0xAEF);
        if (p != NULL) {
#ifdef TARGET_PC
            /* PC: func_80005EFC writes the 0x6E bytes of settings that w points to as 16-bit values (s16 *). */
            func_80005EFC(p, buf, p + 0xB8, (s16 *)w);
#else
            func_80005EFC(p, buf, p + 0xB8, w);
#endif
            changed = 1;
            for (j = 0; j < arg1; j++) {
                if (arg0[j] < 0xB01) {
                    if (w->unk3E[0] == arg0[j]) {
                        changed = 1;
                        w->unk3E[0] = 0;
                        w->unk46[0] = 0;
                    }
                    if (w->unk3E[1] == arg0[j]) {
                        changed = 1;
                        w->unk3E[1] = 0;
                        w->unk46[1] = 0;
                    }
                    if (w->unk3E[2] == arg0[j]) {
                        changed = 1;
                        w->unk3E[2] = 0;
                        w->unk46[2] = 0;
                    }
                    if (w->unk3E[3] == arg0[j]) {
                        changed = 1;
                        w->unk3E[3] = 0;
                        w->unk46[3] = 0;
                    }
                }
            }
            if (changed) {
                func_80005EC0(buf, p, w, p + 0xB8);
            }
        }
    }
    if (buf != NULL) {
        func_8000093C(buf);
    }
    if (w != NULL) {
        func_8000093C(w);
    }
}
