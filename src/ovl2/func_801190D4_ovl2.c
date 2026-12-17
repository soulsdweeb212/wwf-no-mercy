#include "common.h"

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
} Key;

#ifdef TARGET_PC
/* PC: the records of D_8015C908 are port_decls.h's ScenePicture, whose node takes more room on the PC. */
typedef ScenePicture Node;
#else
typedef struct {
    u8 pad0[0xDC];
    Key *unkDC;
    s16 unkE0;
    s16 unkE2;
    s16 unkE4;
    s16 unkE6;
    u8 unkE8;
    u8 unkE9;
    s16 unkEA;
    s16 unkEC;
    s16 unkEE;
} Node;
#endif

typedef struct {
    u8 unk0;
} Evt;

s32 func_80036110(void);
f32 func_80036460(f32);
void func_80118C2C_ovl2(Node *, s32);
void func_80118D58_ovl2(Node *, s32, s32, s32, s32);
void func_80118DC0_ovl2(Node *, s32, s32, s32, s32);
void func_80118E54_ovl2(Node *, s32, s32, s32, s32);
void func_80118F74_ovl2(Node *, s32);
extern s16 D_8014B72E;
extern s32 D_8015C8E4;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8015C908 */
extern Node D_8015C908[4];
#endif
extern s32 D_8015CCF8;
extern s32 D_8015CD44;
extern s32 D_8015CD8C;
extern Evt *D_8016CDB8;

/* func_801190D4_ovl2 - name: animateScenePictures(frame)
 *
 * Sets, for frame of the current scene, the place, scale, alpha and angle of each of the four scene pictures of
 * D_8015C908, by the scene's kind (D_8015CCF8, 0x2 to 0x2B): fades, slides, zooms, shakes and spins.
 */
void func_801190D4_ovl2(s32 arg0) {
    Node *p;
    s32 i;
    s32 v;

    for (p = D_8015C908, i = 0; i < 4; i++, p++) {
        if (p->unkDC == NULL) {
            p->unkE8 = 0;
            continue;
        }
        if (D_8015CD8C < p->unkE9) {
            p->unkE8 = 0x20;
        } else {
            p->unkE8 = 0x10;
        }
        p->unkE6 = arg0;
        p->unkE4 = 0x100;
        switch (D_8015CCF8) {
        case 0x2:
            if (arg0 < 0x3C) {
                if (i != 0) {
                    p->unkEA = 0;
                } else {
                    p->unkEA = 0xFF;
                }
            } else {
                D_8015C8E4 = 1;
                v = arg0 - i * 96 + 4;
                if (v >= 0 && v < 0x80) {
                    if (v < 0x20) {
                        p->unkEA = v * 8;
                    } else if (v < 0x60) {
                        p->unkEA = 0xFF;
                    } else {
                        p->unkEA = (0x7F - v) * 8;
                    }
                } else {
                    p->unkEA = 0;
                }
            }
            break;
        case 0x3:
            if (i != 0) {
                if (arg0 < 0x20) {
                    p->unkEA = arg0 * 8;
                } else {
                    p->unkEA = 0xFF;
                }
            } else if (arg0 < 0x20) {
                p->unkEA = (0x20 - arg0) * 8;
            } else {
                p->unkEA = 0;
            }
            break;
        case 0x4:
            p->unkEA = 0xFF;
            break;
        case 0x5:
            switch (i) {
            case 1:
                p->unkE4 = 0x20;
                p->unkE6 = 0;
                if (arg0 >= 0x13B) {
                    p->unkEC++;
                } else {
                    p->unkEC = -1;
                }
                break;
            case 2:
                if (arg0 >= 0x1FE) {
                    p->unkEC = arg0 - 0x1FE;
                    p->unkE4 = p->unkEC * 3 + 0x20;
                } else {
                    p->unkEC = -1;
                }
                break;
            default:
                p->unkEC++;
                break;
            }
            break;
        case 0x6:
            p->unkEC = arg0;
            if (i == 0) {
                p->unkEA = 0xFF;
                p->unkE4 = 0x800 - p->unkEC * 192;
            } else {
                p->unkE4 = 0x200;
                if (p->unkEC < 4) {
                    p->unkEA = 0xFF - p->unkEC * 32;
                } else {
                    p->unkEA = 0;
                }
            }
            break;
        case 0x7:
            p->unkEC = arg0;
            if (i != 0 && arg0 >= 0x96) {
                if (arg0 < 0xA2) {
                    p->unkE4 = (0xA2 - arg0) * 16 + 0x100;
                }
            }
            switch (i) {
            case 1:
                func_80118DC0_ovl2(p, arg0, 0x9A, 8, 3);
                break;
            case 2:
                func_80118DC0_ovl2(p, arg0, 0x96, 8, 0);
                break;
            default:
                if (arg0 < 0xC2) {
                    p->unkE6 = 0;
                } else {
                    p->unkE6 = (arg0 - 0xC2) * 16;
                }
                break;
            }
            break;
        case 0x9:
            p->unkEC = arg0;
            switch (i) {
            case 1:
                func_80118DC0_ovl2(p, arg0, 0x14, 8, 0);
                break;
            case 2:
                func_80118DC0_ovl2(p, arg0, 0x1C, 8, 0);
                break;
            case 0:
                if (arg0 < 0x10) {
                    p->unkE6 = (0x10 - arg0) * 16;
                } else {
                    p->unkE6 = 0;
                }
                break;
            }
            break;
        case 0xA:
            switch (i) {
            case 1:
                func_80118DC0_ovl2(p, arg0, 0x14, 8, 0);
                break;
            case 2:
                func_80118DC0_ovl2(p, arg0, 0x1C, 8, 0);
                break;
            default:
                func_80118D58_ovl2(p, 0, arg0, 0, 0);
                func_80118C2C_ovl2(p, arg0);
                break;
            }
            break;
        case 0xB:
            if (i == 1) {
                if (arg0 < 0x1E) {
                    p->unkEA = 0;
                } else {
                    p->unkEA = 0xFF;
                    if (arg0 < 0x26) {
                        p->unkE0 = (arg0 - 30) * 60 - 0xF0;
                    } else {
                        p->unkE0 = 0xF0;
                    }
                }
            } else {
                func_80118D58_ovl2(p, 3, arg0 + 8, 0x17, 0x26);
                func_80118C2C_ovl2(p, arg0);
            }
            break;
        case 0xC:
            if (i == 1) {
                if (arg0 < 0x1E) {
                    p->unkEA = 0;
                } else {
                    p->unkEA = 0xFF;
                    if (arg0 < 0x26) {
                        p->unkE0 = (arg0 - 30) * 60 - p->unkDC->unkC;
                    } else {
                        p->unkE0 = p->unkDC->unkC;
                    }
                }
            } else {
                func_80118D58_ovl2(p, 1, arg0 + 8, 0x17, 0x26);
                func_80118C2C_ovl2(p, arg0);
            }
            break;
        case 0xD:
            if (i == 1) {
                if (arg0 < 0xF) {
                    p->unkEA = 0;
                } else {
                    p->unkEA = 0xFF;
                    if (arg0 < 0x26) {
                        p->unkE0 = (arg0 - 30) * 60 - p->unkDC->unkC;
                    } else {
                        p->unkE0 = p->unkDC->unkC;
                    }
                }
            } else {
                func_80118D58_ovl2(p, 4, arg0, 0xF, 0x1E);
                func_80118C2C_ovl2(p, arg0);
            }
            break;
        case 0xE:
            switch (i) {
            case 0:
                p->unkEA = 0x80;
                p->unkEE = 0x96;
                p->unkE4 = 0x150;
                break;
            case 1:
                p->unkE0 = p->unkDC->unkC + func_80036110() % 5 - 2;
                p->unkE2 = p->unkDC->unkE + func_80036110() % 5 - 2;
                p->unkEA = 0x80;
                p->unkEE = 0x96;
                p->unkE4 = 0x150;
                break;
            case 2:
                p->unkE0 = p->unkDC->unkC;
                p->unkE2 = p->unkDC->unkE;
                p->unkEE = arg0 + 0x64;
                p->unkEA = 0x80;
                p->unkE4 = 0x100;
                break;
            default:
                p->unkEA = 0xFF;
                p->unkEE = 0x12C;
                if (D_8016CDB8->unk0 == 0x25) {
                    p->unkE6 = D_8015CD44 + 0x3C;
                } else {
                    p->unkE6 = D_8015CD44;
                }
                func_80118E54_ovl2(p, p->unkDC->unkC, p->unkDC->unkE, 0, 0x100 - p->unkE6 * 3);
                break;
            }
            break;
        case 0xF:
            switch (i) {
            case 1:
                if (arg0 >= 0x37) {
                    p->unkEA = 0xFF;
                    p->unkEE = 0;
                    p->unkE0 = p->unkDC->unkC;
                } else if (arg0 < 0x19) {
                    p->unkEA = 0;
                } else {
                    p->unkEA = 0x80;
                    p->unkEE = (arg0 - 0x37) * 50;
                    p->unkE0 = p->unkDC->unkC + (0x37 - arg0) * 480 / 25;
                }
                break;
            case 2:
                if (arg0 >= 0x19 && arg0 < 0x37) {
                    p->unkEA = 0x80;
                    p->unkEE = (0x37 - arg0) * 50;
                    p->unkE0 = p->unkDC->unkC - (0x37 - arg0) * 480 / 25;
                } else {
                    p->unkEA = 0;
                }
                break;
            default:
                p->unkEC = func_80036460(arg0 * 4 * (3.14159 * (1.0 / 180))) * 64.0 + 64.0;
                p->unkE4 = 0x200;
                p->unkEE = 0;
                break;
            }
            break;
        case 0x10:
            if (arg0 < 0x19) {
                p->unkEA = 0;
            } else {
                p->unkEA = (arg0 - 0x19) * 51;
                p->unkE4 = (arg0 - 0x19) * 256 / 5;
            }
            break;
        case 0x11:
            switch (D_8016CDB8->unk0) {
            case 0x13:
                arg0 += 0xF;
            case 0xF:
                arg0 += 0xF;
                break;
            }
            switch (i) {
            case 1:
                p->unkE0 = p->unkDC->unkC - arg0 * 4;
                p->unkEA = 0xFF;
                break;
            case 2:
                p->unkE0 = p->unkDC->unkC + arg0 * 4;
                p->unkEA = 0xFF;
                break;
            default:
                p->unkEA = 0xFF;
                if ((arg0 / 10) & 1) {
                    p->unkE0 = p->unkDC->unkC + 0x54;
                    p->unkE2 = p->unkDC->unkE + 0x64;
                } else {
                    p->unkE0 = p->unkDC->unkC + 0x36;
                    p->unkE2 = p->unkDC->unkE - 0xE;
                }
                break;
            }
            break;
        case 0x12:
            if (i == 0) {
                if (arg0 < 0x14) {
                    p->unkEA = 0;
                } else {
                    p->unkEA = 0x80;
                    if (arg0 < 0x17) {
                        p->unkE4 = (arg0 - 0x1E) * 256 / 3 + 0x110;
                    } else if (arg0 < 0x1A) {
                        p->unkE4 = (0x1A - arg0) * 256 / 3 + 0x110;
                    } else {
                        p->unkE4 = 0x110;
                    }
                }
                p->unkE0 = p->unkDC->unkC + func_80036110() % 5 - 2;
                p->unkE2 = p->unkDC->unkE + func_80036110() % 5 - 2;
            } else if (arg0 < 0x14) {
                p->unkEA = 0;
            } else {
                p->unkEA = 0x80;
                if (arg0 < 0x19) {
                    p->unkE4 = (arg0 - 0x14) * 256 / 5 + 0x100;
                } else if (arg0 < 0x1E) {
                    p->unkE4 = (0x1E - arg0) * 256 / 5 + 0x100;
                } else {
                    p->unkE4 = 0x100;
                }
            }
            break;
        case 0x13:
            if (i == 0) {
                p->unkEA = 0x80;
                if (D_8015CD44 >= 9) {
                    p->unkE8 |= 0x80;
                    p->unkEE = -0x12C;
                } else {
                    p->unkEE = 0;
                }
            } else {
                p->unkEA = 0;
                switch ((D_8015CD44 / 3) & 3) {
                case 1:
                    p->unkE4 = 0x400;
                    if (i == 2) {
                        p->unkEA = 0xFF;
                    }
                    break;
                case 3:
                    p->unkE4 = 0x400;
                    if (i == 3) {
                        p->unkEA = 0xFF;
                    }
                    break;
                default:
                    p->unkE4 = 0x200;
                    if (i == 1) {
                        p->unkEA = 0xFF;
                    }
                    break;
                }
            }
            break;
        case 0x14:
        case 0x1E:
            switch (i) {
            case 0:
                p->unkE4 = (arg0 & 7) * 32;
                p->unkE6 = arg0;
                p->unkEE = -0x96;
                break;
            case 1:
                if (arg0 < 0xF) {
                    p->unkE0 = p->unkDC->unkC - (0xF - arg0) * 32;
                } else {
                    p->unkE0 = p->unkDC->unkC;
                }
                p->unkE4 = 0x100;
                p->unkEA = 0xFF;
                break;
            case 2:
                if (arg0 < 0xF) {
                    p->unkE0 = p->unkDC->unkC + (0xF - arg0) * 32;
                } else {
                    p->unkE0 = p->unkDC->unkC;
                }
                p->unkE4 = 0x100;
                p->unkEA = 0xFF;
                break;
            default:
                p->unkEC++;
                break;
            }
            break;
        case 0x15:
        case 0x1F:
            switch (i) {
            case 0:
                p->unkE4 = (arg0 & 7) * 32;
                p->unkE6 = arg0;
                p->unkEE = -0x96;
                break;
            case 1:
            case 2:
                p->unkE4 = 0x100;
                p->unkEA = 0xFF;
                break;
            default:
                p->unkE6 = (D_8015CCF8 == 0x1F) ? arg0 + 0x600A : arg0 + 0x200A;
                break;
            }
            break;
        case 0x16:
            switch (i) {
            case 0:
                if (arg0 < 5) {
                    p->unkEA = 0xFF;
                } else {
                    p->unkEA = 0;
                }
                break;
            case 1:
                if (arg0 < 5) {
                    p->unkEA = 0;
                } else {
                    p->unkEA = 0xFF;
                }
                break;
            case 2:
                p->unkEA = 0xFF;
                p->unkE0 = p->unkDC->unkC - arg0 * 4;
                break;
            case 3:
                p->unkEA = 0xFF;
                p->unkE0 = p->unkDC->unkC + arg0 * 4;
                break;
            }
            break;
        case 0x17:
            if (arg0 < 8) {
                p->unkEC = ((8 - arg0) * 128) | 0x4000;
                p->unkE4 = 0x100;
            } else {
                p->unkEC = 0;
                p->unkE4 = (0x10 - arg0) * 32;
            }
            p->unkEE = 0;
            break;
        case 0x18:
            if (i != 0) {
                func_80118F74_ovl2(p, arg0);
                break;
            }
        case 0x1D:
            p->unkE6 = arg0;
            break;
        case 0x8:
            func_80118F74_ovl2(p, arg0);
            break;
        case 0x19:
            p->unkE6 = arg0 * 8;
            break;
        case 0x1A:
        case 0x1B:
        case 0x1C:
            if (i == 0) {
                p->unkEA = 0xFF;
                p->unkEE = arg0 * 5;
                p->unkE4 = arg0 * 8 + 0x100;
            } else {
                switch (D_8015CCF8) {
                case 0x1A:
                    p->unkE6 = (arg0 & 0xFC) + 4;
                    p->unkE0 = 0x1C0 - p->unkE6 * 16;
                    p->unkE2 = p->unkE6 * 8 + 0x10;
                    p->unkEE = p->unkE6 * 10 - 0x96;
                    p->unkE4 = p->unkE6 * 64 + 0x100;
                    break;
                case 0x1B:
                    p->unkEE = 0;
                    p->unkE4 = 0x400 - arg0 * 32;
                    break;
                default:
                    p->unkE0 = p->unkDC->unkC + arg0 * 16;
                    p->unkE4 = 0x300;
                    break;
                }
                p->unkEA = 0xFF;
            }
            break;
        case 0x20:
            if (i == 0) {
                p->unkE4 = (arg0 & 7) * 32;
                p->unkE6 = arg0;
                p->unkEE = -0x96;
            } else {
                p->unkEC = func_80036460(arg0 * 4 * (3.14159 * (1.0 / 180))) * 512.0 + 64.0;
                p->unkE4 = 0x100;
                p->unkEE = 0;
            }
            break;
        case 0x21:
            if (arg0 < 0xF) {
                p->unkEA = 0;
            } else {
                p->unkEA = (arg0 - 0xF) * 255 / 16;
            }
            break;
        case 0x22:
            if (i == 2) {
                if (arg0 < 0x23) {
                    p->unkEA = 0;
                } else {
                    p->unkEA = 0xFF;
                    p->unkE4 = 0x400;
                    p->unkE0 = 0x1E0 - (arg0 - 0x23) * 480 / 25;
                }
            } else if (arg0 >= 0x2D) {
                p->unkEA = 0;
            } else if (arg0 >= 0x1E) {
                p->unkEA = (0x2D - arg0) * 16;
                p->unkE0 = 0xF0;
            } else {
                if (arg0 >= 0xF) {
                    if (i != 0) {
                        p->unkE0 = (arg0 - 0xF) * 16;
                    } else {
                        p->unkE0 = 0x1E0 - (arg0 - 0xF) * 16;
                    }
                    p->unkE2 = 0x78;
                } else if (i != 0) {
                    p->unkE2 = arg0 * 8;
                    p->unkE0 = 0;
                } else {
                    p->unkE2 = 0xF0 - arg0 * 8;
                    p->unkE0 = 0x1E0;
                }
                p->unkEA = 0xFF;
            }
            break;
        case 0x23:
        case 0x24:
        case 0x25:
            if (i != 0) {
                p->unkEA = 0;
            } else {
                if (D_8015CCF8 == 0x24) {
                    p->unkE0 = 0x1E0 - arg0 * 480 / 25;
                } else {
                    p->unkE0 = arg0 * 480 / 25;
                }
                p->unkEA = 0xFF;
                p->unkE4 = 0x400;
            }
            break;
        case 0x26:
            if (arg0 < 0x48) {
                p->unkE6 = 0;
            } else {
                p->unkE6 = (arg0 - 0x48) * 32;
            }
            break;
        case 0x27:
            if (arg0 >= 0x1E) {
                p->unkE6 = arg0 - 0x1E;
            } else {
                p->unkE6 = 0;
            }
            p->unkE0 = 0x200 - arg0 * 8;
            p->unkE4 = 0x100;
            p->unkEA = 0xFF;
            break;
        case 0x28:
            switch (i) {
            case 0:
                p->unkE4 = 0x300;
                p->unkEE = 0x64;
                if (arg0 < 0x28) {
                    if (arg0 < 0xA) {
                        p->unkEA = 0xFF;
                    } else {
                        p->unkEA = (0x28 - arg0) * 255 / 30;
                    }
                } else {
                    p->unkEA = 0;
                }
                break;
            case 1:
                p->unkE4 = 0x300;
                p->unkEE = -0x64;
                if (arg0 >= 5 && arg0 < 0x2D) {
                    if (arg0 >= 0xF) {
                        p->unkEA = (0x2D - arg0) * 255 / 30;
                    } else {
                        p->unkEA = 0xFF;
                    }
                } else {
                    p->unkEA = 0;
                }
                break;
            default:
                if (arg0 < 0x14) {
                    p->unkEA = 0;
                } else {
                    p->unkEA = 0xFF;
                }
                p->unkE4 = 0x200;
                break;
            }
            break;
        case 0x29:
            switch (i) {
            case 0:
                p->unkEE = 0x96;
                if (arg0 < 0x14) {
                    p->unkEA = (0x14 - arg0) * 255 / 20;
                } else {
                    p->unkEA = 0;
                }
                break;
            case 1:
                if (arg0 < 0x14) {
                    p->unkEA = 0;
                } else {
                    p->unkEA = 0x80;
                    if (arg0 < 0x19) {
                        p->unkE4 = (arg0 - 0x1E) * 256 / 5 + 0x110;
                    } else if (arg0 < 0x1E) {
                        p->unkE4 = (0x1E - arg0) * 256 / 5 + 0x110;
                    } else {
                        p->unkE4 = 0x110;
                    }
                }
                p->unkE0 = p->unkDC->unkC + func_80036110() % 5 - 2;
                p->unkE2 = p->unkDC->unkE + func_80036110() % 5 - 2;
                break;
            default:
                if (arg0 < 0x14) {
                    p->unkEA = 0;
                } else {
                    p->unkEA = 0xFF;
                    if (arg0 < 0x1E) {
                        p->unkE4 = (arg0 - 0x14) * 256 / 10 + 0x100;
                    } else if (arg0 < 0x28) {
                        p->unkE4 = (0x28 - arg0) * 256 / 10 + 0x100;
                    } else {
                        p->unkE4 = 0x100;
                    }
                }
                break;
            }
            break;
        case 0x2A:
            switch (i) {
            case 0:
                if (arg0 >= 0xA) {
                    p->unkEC++;
                    if (p->unkEC >= 0x2F) {
                        p->unkEC = 0x2E;
                    }
                } else {
                    p->unkEC = -1;
                }
                break;
            case 1:
                if (arg0 >= 0x14) {
                    p->unkEC++;
                } else {
                    p->unkEC = 0;
                }
                if (arg0 < 0x80) {
                    p->unkE4 = arg0;
                } else {
                    p->unkE4 = 0x80;
                }
                if (arg0 >= 0x82 && arg0 < 0x8A) {
                    p->unkE6 = arg0 - 0x82;
                } else {
                    p->unkE6 = 0;
                }
                break;
            default:
                if (arg0 < 0x82) {
                    p->unkE6 = 0;
                } else {
                    p->unkE6 = arg0 - 0x82;
                }
                break;
            }
            break;
        case 0x2B:
            if (D_8014B72E != 0) {
                p->unkE6 = D_8014B72E * 255 / 10;
            } else {
                p->unkE6 = 0;
            }
            break;
        }
    }
}
