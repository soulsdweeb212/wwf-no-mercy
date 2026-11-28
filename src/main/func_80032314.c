#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Acmd;

typedef struct Filter {
    void *unk0;
    Acmd *(*handler)(struct Filter *, u16 *, s32, s32, Acmd *);
} Filter;

typedef struct {
    Filter *src;
    u8 pad4[0x14 - 0x4];
    s32 state;
    s16 pan;
    s16 volume;
    s16 lratl;
    s16 rratl;
    u16 f20;
    u16 f22;
    u16 lratm;
    u16 ltgt;
    u16 f28;
    u16 rratm;
    u16 rtgt;
    u16 f2E;
    s32 sample;
    s32 delta;
    s32 first;
    u8 pad3C[0x48 - 0x3C];
    s32 motion;
} EnvMixer;

u16 func_800326EC(f64, f64, s32, u16 *);
u32 func_80034AE0(s32);
extern s16 D_80053620[];

#define CMD(pkt, a, b) { Acmd *_a = (Acmd *)(pkt); _a->w0 = (a); _a->w1 = (b); }

Acmd *func_80032314(void *filter, u16 *outp, s16 *buf, s32 outCount, s32 sampleOffset, Acmd *p) {
    EnvMixer *e = filter;
    Filter *src = e->src;
    s32 v;
    s32 delta;

    if ((e->motion != 1) | (outCount == 0)) {
        return p;
    }
    p = src->handler(src, outp, outCount, sampleOffset, p);
    CMD(p++, *outp | 0x08000000, ((*buf + 0x440) << 16) | ((outCount * 2) & 0xFFFF));
    CMD(p++, ((*buf + 0x580) & 0xFFFF) | 0x08080000, ((*buf + 0x6C0) << 16) | ((*buf + 0x800) & 0xFFFF));
    if (e->first != 0) {
        e->first = 0;
        v = (s32)(e->volume * D_80053620[e->pan]) >> 15;
        e->f28 = v;
        delta = e->delta;
        e->ltgt = func_800326EC((f64)e->lratl, (f64)(s16)v, delta, &e->lratm);
        v = (s32)(e->volume * D_80053620[0x7F - e->pan]) >> 15;
        e->f2E = v;
        delta = e->delta;
        e->rtgt = func_800326EC((f64)e->rratl, (f64)(s16)v, delta, &e->rratm);
        CMD(p++, (u16)e->lratl | 0x09060000, 0);
        CMD(p++, (u16)e->rratl | 0x09040000, 0);
        CMD(p++, e->f28 | 0x09020000, (e->ltgt << 16) | e->lratm);
        CMD(p++, e->f2E | 0x09000000, (e->rtgt << 16) | e->rratm);
        CMD(p++, e->f20 | 0x09080000, e->f22);
        CMD(p++, 0x03090000, func_80034AE0(e->state));
    } else {
        CMD(p++, 0x03080000, func_80034AE0(e->state));
    }
    *outp += outCount * 2;
    e->sample += outCount;
    return p;
}
