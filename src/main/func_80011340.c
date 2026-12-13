#include "common.h"

#ifdef TARGET_PC
/* PC: the same steps on port_decls.h's AnimChannel, whose buffers, queues and read requests hold addresses. */
s32 func_8002EDA0(void *, void *, s32);
void *osCartRomInit(void);
s32 func_80036CD0(void *, void *, s32);

void func_80011340(s16 arg0, s32 arg1) {
    AnimChannel *c = &D_80069F20[arg0];
    s32 cur;
    s32 n;

    if (c->remain != 0) {
        cur = c->cur;
        n = 0x62;
        if (c->remain < 0x62) {
            n = c->remain;
        }
        osInvalDCache(c->buf[cur], n);
        c->mb[cur].retQueue = c->mq[cur];
        c->mb[cur].pri = arg1;
        c->mb[cur].devAddr = c->pos;
        c->mb[cur].dramAddr = c->buf[cur];
        c->mb[cur].size = n;
        while (func_8002EDA0(osCartRomInit(), &c->mb[cur], 0) != 0) {
        }
        cur ^= 1;
        if (c->busy) {
            func_80036CD0(c->mq[cur], NULL, 1);
        }
        c->cur = cur;
        c->busy = 1;
        c->pos += n;
        c->remain -= n;
    }
}
#else
typedef struct {
    u16 type;
    u8 pri;
    u8 status;
    void *retQueue;
} StrMesgHdr;
typedef struct {
    StrMesgHdr hdr;
    s32 dramAddr;
    s32 devAddr;
    s32 size;
    void *piHandle;
} StrIoMesg;
typedef struct {
    u8 mq[0x18];
} StrMesgQueue;
typedef struct {
    u8 pad0[2];
    u8 cur;
    u8 busy;
    u8 pad4[4];
    s32 buf[2];
    s32 pos;
    s32 remain;
    u8 pad18[0x40];
    StrMesgQueue mq[2];
    StrIoMesg mb[2];
    u8 padB8[8];
} StrChan;

s32 func_8002EDA0(void *, StrIoMesg *, s32);
void *osCartRomInit(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares osInvalDCache */
void osInvalDCache(s32, s32);
#endif
s32 func_80036CD0(void *, void *, s32);
extern StrChan D_80069F20[];

void func_80011340(s16 arg0, s32 arg1)
{
    s32 v;
    s32 cur;
    s32 n;

    v = D_80069F20[arg0].remain;
    if (v != 0) {
        cur = D_80069F20[arg0].cur;
        n = 0x62;
        if (v < 0x62) n = v;
        osInvalDCache(D_80069F20[arg0].buf[cur], n);
        D_80069F20[arg0].mb[cur].hdr.retQueue = &D_80069F20[arg0].mq[cur];
        D_80069F20[arg0].mb[cur].hdr.pri = arg1;
        D_80069F20[arg0].mb[cur].devAddr = D_80069F20[arg0].pos;
        D_80069F20[arg0].mb[cur].dramAddr = D_80069F20[arg0].buf[cur];
        D_80069F20[arg0].mb[cur].size = n;
        while (func_8002EDA0(osCartRomInit(), &D_80069F20[arg0].mb[cur], 0) != 0) {
        }
        cur ^= 1;
        if (D_80069F20[arg0].busy) {
            func_80036CD0(&D_80069F20[arg0].mq[cur], 0, 1);
        }
        D_80069F20[arg0].cur = cur;
        D_80069F20[arg0].busy = 1;
        D_80069F20[arg0].pos += n;
        D_80069F20[arg0].remain -= n;
    }
}
#endif
