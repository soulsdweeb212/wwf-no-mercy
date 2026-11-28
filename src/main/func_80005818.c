#include "common.h"

typedef struct OSContPad {
    u16 button;
    s8 stick_x;
    s8 stick_y;
    u8 errno;
} OSContPad;
typedef struct S68 {
    char pad0[0x68];
} S68;
typedef struct PadState {
    char pad0[4];
    u16 button;
    u16 press;
    u16 release;
    s8 x;
    s8 y;
} PadState;
extern s16 D_80043612;
extern s8 D_80043660;
extern OSContPad D_80063350[4];
extern s32 D_80063368;
extern s32 D_80063388;
extern S68 D_80063398[4];
extern u8 D_80063538;
extern u8 D_80063539;
extern s8 D_8006353A;
extern u8 D_8006353B;
extern s8 D_8006353C[4];
extern s8 D_80063540[4];
extern s8 D_80063544[4];
extern PadState D_8009EDA0[4];
void func_80005C54(s32);
void func_80005D64(s16);
void func_80005DA4(s32);
void func_800344F0(s32 *);
void func_80034570(s32 *);
void func_80034590(s32 *);
void func_80034618(OSContPad *);
void func_80036CD0(s32 *, s32, s32);
s32 func_80039890(S68 *, s32);
void func_800399D4(s32 *, S68 *, s32);

void func_80005818(s16 arg0) {
    OSContPad prev[4];
    u32 i;
    u16 t;
    u16 b;
    PadState *p;

    if (D_8006353A != 1) {
        func_80036CD0(&D_80063368, 0, 1);
        for (i = 0; i < 4; i++) {
            prev[i] = D_80063350[i];
        }
        func_80034618(D_80063350);
        if (D_80063538 != D_80063539) {
            D_80063538 = D_80063539;
        }
        if (arg0 == 1 && D_80043612 == 0) {
            func_800344F0(&D_80063368);
            func_80036CD0(&D_80063368, 0, 1);
            func_80034570(&D_80063388);
        } else {
            if (D_80043612 != 0) {
                func_80005DA4(1);
            }
            for (i = 0; i < 4; i++) {
                if ((D_8006353B >> i) & 1) {
                    if (D_8006353C[i] != 0) {
                        if (D_80063544[i] >= 0) {
                            if (D_80063544[i] == 0) {
                                func_80039890(&D_80063398[i], 1);
                            }
                            if (D_80063544[i] >= 0) {
                                D_80063544[i]++;
                            } else {
                                func_80005D64(i);
                            }
                            continue;
                        }
                    } else if (D_80063544[i] >= 0) {
                        continue;
                    }
                    if (D_80063540[i] == 1) {
                        func_800399D4(&D_80063368, &D_80063398[i], i);
                    }
                    if (func_80039890(&D_80063398[i], 0) == 4) {
                        continue;
                    }
                } else {
                    if (D_80063544[i] >= 0) {
                        continue;
                    }
                    if (D_80063540[i] != 1) {
                        continue;
                    }
                    func_800399D4(&D_80063368, &D_80063398[i], i);
                    func_80039890(&D_80063398[i], 0);
                }
                do {
                    D_80063544[i]--;
                    if (D_80063544[i] < -3) {
                        D_80063540[i] = 0;
                        D_80063544[i] = 0;
                    }
                } while (0);
            }
            if (D_80043660 < 4) {
                func_80005C54(D_80043660++);
            } else {
                func_800344F0(&D_80063368);
                func_80036CD0(&D_80063368, 0, 1);
                func_80034570(&D_80063388);
                D_80043660 = 0;
            }
        }
        func_80034590(&D_80063368);
        for (i = 0; i < 4; i++) {
            p = &D_8009EDA0[i];
            if (D_80063350[i].errno != 0 || !((D_80063538 >> i) & 1)) {
                p->button = 0;
                p->press = 0;
                p->release = 0;
                p->x = 0;
                p->y = 0;
            } else {
                b = D_80063350[i].button;
                t = b ^ prev[i].button;
                p->button = b;
                p->press = t & D_80063350[i].button;
                p->release = t & prev[i].button;
                p->x = D_80063350[i].stick_x;
                p->y = D_80063350[i].stick_y;
            }
        }
    }
}
