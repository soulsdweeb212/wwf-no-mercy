#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0xA0];
    s16 unkA0;
    char padA2[0x2B6];
} Man;                                   /* 0x358 */
typedef struct Rec {
    s16 x, y, z;
    s16 angle;
    s16 anim;
    u16 frame;
} Rec;                                   /* 0xC */
typedef struct ItemRec {
    s8 side;
    s8 kind;
    s16 x, y, z;
    s8 ang[4];
} ItemRec;                               /* 0xC */
typedef struct Replay {
    s32 man;
    s32 other;
    s32 index;                           /* the next record to write */
    s32 repeat;
    s32 offset;
    s32 start;
    s32 play;
    s32 end;
    s32 mask;
    s32 step;
    s32 count;
} Replay;                                /* 0x2C */
typedef struct Place {
    Vec3 pos;
    s32 angle;
} Place;
typedef struct ItemPlace {
    Vec3 pos;
    s32 ang[4];
} ItemPlace;

extern Man D_80159990[4];
extern s32 D_8014DB78[];
extern Rec (*D_801593E8)[600];
extern ItemRec (*D_801593EC)[600];
extern Replay D_801593F0;
extern s16 D_801594D2;
extern s32 D_80159628;
extern s32 D_80162A7C;
extern u8 D_8016B599;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80012130 */
void func_80012130(s16, s16, s16, Place *, s32, s8, s32, s32);
#endif
void func_80012994(s16, s16, s16);
void func_800159FC(s16, s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s32);
#endif
void func_80017780(s16, s16);
void func_8001B08C(s32);
void func_8001B0B8(void);
void func_8001B190(s32);
void func_8001B1D8(s32);
void func_8001EFB0(void);
void func_8001F088(void);
void func_8001F1C4(s32);
void func_8001F1F0(s32);
void func_8001F264(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800225BC and func_80024F84 */
void func_800225BC(s16, s16, s32);
void func_80024F84(s16, s8, s32, ItemPlace *);
#endif
void func_80025674(s32, s32);

/* plays one frame of the replay */
void func_8013140C(void) {
    Place place;
    ItemPlace itemPlace;
    s32 i;
    s32 angle;
    s32 sound;
    s32 n;
    s32 shown;
    s8 side;
    s32 frame;
    s32 mode;
    Rec *rec;
    ItemRec *itemRec;

    if (D_80162A7C & 8) {
        D_801594D2 = D_801593F0.mask;
        func_800225BC(0xB, 0, 0);
    } else {
        D_801594D2 = D_801593F0.mask & 0xFF3F;
    }
    D_80162A7C &= ~8;
    for (i = 0; i < 4; i++) {
        rec = &D_801593E8[i][D_801593F0.play];
        if (D_80159990[i].unkA0 != -1) {
            if (rec->anim == -1) {
                func_800159FC(i, 0);
            } else {
                func_800159FC(i, 1);
                if (D_80162A7C & D_8014DB78[i]) {
                    func_80012994(i, rec->anim, rec->frame & 0x3FE);
                }
                place.pos.x = rec->x * 0.1;
                place.pos.y = rec->y * 0.1;
                place.pos.z = rec->z * 0.1;
                angle = rec->angle & 0x3FF;
                if (angle & 0x200) {
                    angle |= -0x400;
                }
                place.angle = angle << 2;
                if (!(D_8016B599 & 0x40)) {
                    sound = 0;
                    if (rec->angle & 0x8000) {
                        sound = 0x36;
                    }
                    if (rec->angle & 0x4000) {
                        sound = 0x2F;
                    }
                    if (rec->angle & 0x2000) {
                        sound = 0x28;
                    }
                    if (rec->angle & 0x1000) {
                        sound = 0;
                    }
                    if (rec->angle & 0x800) {
                        sound = 0x37;
                    }
                    if (sound != 0) {
                        func_80017780(i, sound);
                    }
                }
                frame = rec->frame & 0x3FF;
                mode = rec->frame;
                if (D_80162A7C & D_8014DB78[i]) {
                    frame -= frame & 1;
                    mode = 0;
                } else if (mode & 0x8000) {
                    mode = 2;
                } else {
                    mode = (mode & 0x4000) ? 6 : 0;
                }
                func_80012130(i, rec->anim, frame, &place, 0, mode, 0, 0);
                D_80162A7C &= ~D_8014DB78[i];
            }
        }
        if (i == 0) {
            if (rec->frame & 0x2000) {
                D_80162A7C |= 0x100000;
                if (D_80159628 < 10) {
                    func_8001B0B8();
                } else if (D_80159628 == 0x18) {
                    func_8001F088();
                } else {
                    func_8001EFB0();
                }
            } else if (D_80162A7C & 0x100000) {
                D_80162A7C &= ~0x100000;
                if (D_8016B599 & 0x40) {
                    n = 1;
                } else {
                    n = 0;
                    func_800173C0(0x33);
                }
                if (D_80159628 < 10) {
                    func_8001B08C(n);
                } else {
                    func_8001F1C4(n);
                }
            }
            if (rec->frame & 0x1000) {
                if (D_80159628 < 10) {
                    func_8001B190(0);
                } else if (D_80159628 == 0x18) {
                    func_8001F1F0(0);
                }
            } else {
                if (D_80159628 < 10) {
                    func_8001B1D8(0);
                } else if (D_80159628 == 0x18) {
                    func_8001F264(0);
                }
            }
            if (rec->frame & 0x800) {
                if (D_80159628 < 10) {
                    func_8001B190(1);
                } else if (D_80159628 == 0x18) {
                    func_8001F1F0(1);
                }
            } else {
                if (D_80159628 < 10) {
                    func_8001B1D8(1);
                } else if (D_80159628 == 0x18) {
                    func_8001F264(1);
                }
            }
        }
    }
    for (i = 0; i < 7; i++) {
        itemRec = &D_801593EC[i][D_801593F0.play];
        side = itemRec->side & 7;
        if (side & 4) {
            side |= 0xFC;
        }
        itemPlace.pos.x = itemRec->x * 0.1;
        itemPlace.pos.y = itemRec->y * 0.1;
        itemPlace.pos.z = itemRec->z * 0.1;
        itemPlace.ang[0] = itemRec->ang[0] * 16.0;
        itemPlace.ang[1] = itemRec->ang[1] * 16.0;
        itemPlace.ang[2] = itemRec->ang[2] * 16.0;
        itemPlace.ang[3] = itemRec->ang[3] * 16.0;
        func_80024F84(i, side, itemRec->kind, &itemPlace);
        if (i == 6) {
            shown = 0;
            if (!(itemRec->side & 0x80)) {
                shown = 1;
            }
            func_80025674(shown, 1);
        }
    }
    if (D_801593F0.count == 0) {
        D_80162A7C |= 0x40000;
    } else {
        D_80162A7C &= ~0x40000;
    }
    if (++D_801593F0.count >= D_801593F0.step) {
        D_801593F0.count = 0;
        D_801593F0.play++;
    }
    if (D_801593F0.play >= 600) {
        D_801593F0.play = 0;
    }
    if (D_801593F0.play == D_801593F0.end) {
        D_801593F0.play = D_801593F0.start;
        if (D_801593F0.repeat != 9999) {
            D_801593F0.repeat--;
        }
        if (D_801593F0.repeat <= 0) {
            D_801594D2 = 0;
            D_80162A7C &= 0x80000;
        } else {
            D_80162A7C = (D_80162A7C & ~0x100000) | 0xF8;
        }
    }
}
