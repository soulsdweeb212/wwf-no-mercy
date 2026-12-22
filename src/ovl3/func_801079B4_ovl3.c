#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    Vec3 pos;
    Vec3 rot;
    f32 scale;
} Place;

#ifdef TARGET_PC
/* PC: the screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u8 pad6[9];
    u8 unkF;
    s16 unk10;
    u8 pad12[2];
    u16 unk14;
} ItemDef;

typedef struct Part {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    s8 unk4F;
    s16 unk50;
    s16 unk52;
    s16 unk54;
    u8 unk56;
    u8 unk57;
    u8 unk58;
    s8 unk59;
    s16 unk5A;
    s16 unk5C;
    s16 unk5E;
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    s32 unk68;
    s32 unk6C;
    struct Part *unk70;
    s16 unk74;
    s16 unk76;
    u8 pad78[0x10];
} Part;

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    u8 pad12[2];
    Part *unk14;
    u8 pad18[0x120];
} Menu;
#endif

extern s8 D_800A3E31; /* D_800A1974 + 0x24BD */
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360 */
extern Menu D_80158360[];
#endif

s32 func_80107968_ovl3(Part *, s32);

void func_801079B4_ovl3(Part *p, s32 flags, Place *pos, f32 scale, Menu *m, s32 arg5) {
    Part *parent = p->unk70;
    s32 home;
    s32 rest;
    s32 step;
    s32 kind;
    s32 type;
    s32 n;
    s32 k;
    s32 x;
    s32 y;
    f32 target;
    f32 f;
    f32 old; /* unk48 before this frame */
    u16 lo;
    u16 hi;

    pos->pos.x = p->unk40;
    pos->pos.y = p->unk44 - 14 * 0.2;
    pos->pos.z = m->unk10;
    pos->scale = p->unk5C * (1.0 / 1024);
    pos->rot.x = 0.0f;
    pos->rot.y = 0.0f;
    pos->rot.z = 0.0f;
    if ((p->unk4A & 1) || D_800A3E31 != 0) {
        p->unk56 = 0;
        return;
    }
    kind = p->unk60 & 0xFF00;
    home = func_80107968_ovl3(p, p->unk4C);
    rest = func_80107968_ovl3(p, p->unk4E);
    type = p->unk64->unkF & 0xF;
    if (type == 1 || type == 5) {
        step = 3;
    } else {
        step = 2;
    }
    p->unk4A &= 0xFFFE;
    if (p->unk4A & 2) {
        target = 0.0f;
    } else if ((p->unk4A & 4) && (flags & 1)) {
        target = 128.0f;
    } else if (flags & 0x11) {
        target = 255.0f;
    } else {
        target = 0.0f;
    }
    if (p->unk56 != target) {
        p->unk59 += 8;
        if (p->unk56 < target) {
            f = p->unk56 + p->unk59 * 1.5;
            if (target < f) {
                p->unk56 = target;
                p->unk59 = 0;
            } else {
                p->unk56 = f;
            }
        } else {
            f = p->unk56 - p->unk59 * 1.5;
            if (f < target) {
                p->unk56 = target;
                p->unk59 = 0;
            } else {
                p->unk56 = f;
            }
        }
    }
    n = 0;
    p->unk57 = 0x80;
    if (parent != NULL) {
        n = parent->unk54;
    } else if (kind == 0x8100) {
        n = p->unk54;
        p->unk57 = 0;
    } else if (flags & 0x10) {
        p->unk57 = 0;
    } else if (p->unk56 == 0xFF && (flags & 0xA)) {
        n = p->unk54;
        n++;
        n &= 0xFF;
        p->unk57 = 0;
    }
    p->unk54 = n;
    if (p->unk56 == 0) {
        if (p->unk64->unkF & 0xF) {
            p->unk4C = p->unk4D = p->unk4E;
        }
        p->unk50 = home;
        p->unk52 = 0;
        p->unk54 = n;
        p->unk4F = 0;
        p->unk48 = 0;
        return;
    }
    if (!(p->unk64->unk14 & 0x200)) {
        old = p->unk48;
        if (parent != NULL && (parent->unk4A & 0x10)) {
            p->unk48 = parent->unk48;
        } else if (p->unk4A & 0x10) {
            if (!(p->unk4A & 0x80)) {
                if (old < 0.0f) {
                    p->unk48 += p->unk4F;
                } else {
                    p->unk48 -= p->unk4F;
                }
                if ((old < 0.0f && p->unk48 < 0) || (old > 0.0f && p->unk48 > 0)) {
                    if (p->unk48 < -0x7F || p->unk48 > 0x7F) {
                        p->unk4F = 2;
                    } else if (p->unk48 < -0x3F || p->unk48 > 0x3F) {
                        p->unk4F++;
                    } else {
                        p->unk4F--;
                    }
                } else {
                    p->unk4F = 0;
                    p->unk48 = 0;
                }
            } else {
                p->unk48 += p->unk4F;
                if (p->unk48 < 0) {
                    p->unk4F += 8;
                    if (p->unk48 < -0x14) {
                        p->unk48 = -0x14;
                        p->unk4F = 0;
                    }
                } else if (old < 0.0f) {
                    p->unk4F = 0;
                    p->unk48 = 0;
                } else {
                    p->unk4F--;
                }
            }
            if (p->unk48 == 0 && p->unk4F == 0) {
                p->unk4A &= 0xFFEF;
            }
        }
        if (p->unk4A & 0x80) {
            if (p->unk48 == 0 && p->unk4F == 0) {
                p->unk4A &= 0xFF7F;
            }
        } else {
            if (p->unk64->unkF & 0x20) {
                x = p->unk74;
                y = p->unk76;
            } else {
                x = p->unk64->unk0;
                y = p->unk64->unk2;
            }
            k = p->unk48;
            if (k > 0 || old > 0.0f) {
                if (!(p->unk64->unkF & 0x20)) {
                    pos->scale += (p->unk64->unk4 - p->unk5C) * k * (1.0 / (127 * 1024));
                }
            } else if (k < 0 || old < 0.0f) {
                k += 0x7F;
                pos->scale += (p->unk64->unk4 - p->unk5C) * k * (1.0 / (127 * 1024));
                if (p->unk64->unkF & 0x20) {
                    if (p->unk4F != 0) {
                        pos->scale = (p->unk4F - 6) * (1.0 / 3) * pos->scale + pos->scale;
                    }
                }
            } else {
                k = 0;
            }
            pos->pos.x += (x - p->unk40) * k * (1.0f / 127);
            pos->pos.y += (y - p->unk44) * k * (1.0f / 127);
            if (p->unk48 == 0) {
                if (p->unk4A & 0x40) {
                    p->unk4A &= 0xFFBF;
                    p->unk40 = x;
                    p->unk44 = y;
                    p->unk5C = p->unk64->unk4;
                    if ((p->unk64->unkF & 0x10) && p->unk62 == 2) {
                        p->unk62 = 0;
                    }
                }
                if ((p->unk60 & 0xFF00) == 0x3200) {
                    if (p->unk60 & 0x40) {
                        p->unk60 &= 0xFF1F;
                    }
                }
                if (p->unk4A & 0x20) {
                    p->unk4A &= 0xFFDF;
                    p->unk4A |= 1;
                    p->unk56 = 0;
                }
            }
        }
    }
    if (p->unk64->unkF & 0xF) {
        if (p->unk52 != 0) {
            p->unk50 += p->unk52;
            if (p->unk52 < 0) {
                p->unk52 -= step;
            } else {
                p->unk52 += step;
            }
            if ((p->unk52 < 0 && p->unk50 < home) || (p->unk52 > 0 && home < p->unk50)) {
                p->unk50 = rest;
                p->unk52 = 0;
                p->unk4C = p->unk4D = p->unk4E;
                if (p == D_80158360[25].unk14) {
                    p->unk56 = target;
                }
            }
        } else if (p->unk4D != p->unk4C) {
            p->unk52 = p->unk4D < p->unk4C ? 1 : -1;
            lo = (p->unk4A >> 8) & 0xF;
            hi = p->unk4A >> 12;
            if (lo == hi) {
                p->unk4E = p->unk4C;
            } else if (lo < p->unk4C) {
                p->unk4E = hi;
            } else if (p->unk4C < hi) {
                p->unk4E = lo;
            } else {
                p->unk4E = p->unk4C;
            }
        }
    }
    pos->scale *= scale;
    n = p->unk64->unkF;
    switch (n & 0xF) {
    case 1:
        if (n & 0x40) {
            pos->pos.y += p->unk50;
        }
        if (p->unk64->unkF & 0x80) {
            pos->pos.x += p->unk50;
        }
        break;
    case 5:
        home = ((u8)p->unk50 * 0xB4) * (1.0 / 128);
        if (n & 0x40) {
            pos->rot.x -= home;
        }
        if (p->unk64->unkF & 0x80) {
            pos->rot.y -= home;
        }
        break;
    default:
        switch (p->unk64->unkF & 0xF) {
        case 3:
        case 8:
            home = (((p->unk50 * 2) & 0xFF) * 0xB4) * (1.0 / 128);
            break;
        default:
            home = ((u8)p->unk50 * 0xB4) * (1.0 / 128);
            break;
        }
        if (p->unk64->unkF & 0x40) {
            pos->rot.x += home;
        }
        if (p->unk64->unkF & 0x80) {
            pos->rot.y += home;
        }
        break;
    }
}
