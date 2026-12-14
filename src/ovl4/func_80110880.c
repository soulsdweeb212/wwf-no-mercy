#include "common.h"

extern char D_8014D1A8[];
extern double D_80150888;
extern double D_80150890;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801128C8 and func_8012EA74 */
extern float func_8012EA74(void *, void *);
extern int func_801128C8(void *, int, int);
#endif

#ifdef TARGET_PC
int func_80110880(void *arg0, void *arg1, int c) {
    /* PC: port_decls.h declares the records void *, because each caller has types of its own for them. */
    char *a = arg0;
    char *b = arg1;
#else
int func_80110880(char *a, char *b, int c) {
#endif
    float f;
    int v;
    if (*(u16 *)(a + 0x82) & 1) {
        if (!(*(u8 *)(a + 0xE9) & 1)) {
#ifdef TARGET_PC /* on PC, the field holds a 4-byte handle */
            if ((*(int *)(SLOT_PTR(char, *(u32 *)(a + 0x2E4)) + 0x34) & 0x2000)) {
#else
            if ((*(int *)(*(char **)(a + 0x2E4) + 0x34) & 0x2000)) {
#endif
                f = func_8012EA74(a + 0x120, D_8014D1A8 + *(s16 *)(a + 0xCC) * 12);
                if (*(u16 *)(a + 0x86) & 0x20) {
                    if ((*(u8 *)(a + 0xEE) & 4) || !(*(u8 *)(b + 0xEE) & 4)) {
#ifdef TARGET_PC
                        /* PC: the N64 reads the two 16-bit fields at +0x84 and +0x86 as one number. 0x10000 is bit 0
                         * of its high half, the field at +0x84, and 0x88 lies in its low half, the field at +0x86. */
                        if (!(*(u16 *)(a + 0x84) & 1) && (*(u16 *)(a + 0x86) & 0x88) == 8) {
#else
                        if ((*(int *)(a + 0x84) & 0x10088) == 8) {
#endif
                            if (c & 0xC030) {
                                if (D_80150888 <= f && f <= D_80150890) {
                                    *(u16 *)(a + 0x84) |= 1;
                                    if (func_801128C8(a, 0, 3)) {
                                        v = 0x400;
                                        if (c & 0x8000) v = 0x800;
                                        *(u16 *)(a + 0x86) |= v;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
