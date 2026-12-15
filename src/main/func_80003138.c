/* func_80003138 - name: renderThread()
 *
 * The game's drawing thread. (A thread is code that runs side by side with the rest of the game; on the N64 only one
 * runs at a time, by priority.) It sleeps until the game hands it a finished frame, sends that frame to the graphics
 * chips, and paces the game to the TV.
 *
 * Terms:
 *   frame record   8 bytes describing one picture; its first word is the frame buffer (the memory it is drawn into).
 *   graphics task  one batch of drawing commands given to the graphics chips in one go (see func_80002DE4).
 *   retrace        the TV finishing one screen refresh: 60 times a second.
 *   message queue  a mailbox that threads use to wake each other.
 *
 * What it does, over and over:
 *   1. Waits in the mailbox D_80060B00 for a frame record (D_80060B3C), sent by func_80003050 (a real frame) or
 *      func_80003094 / func_800030F4 (NULL: "just tell me when you are free").
 *   2. For a real frame: gives it the next of the two frame buffers (D_8038F800, D_803C7C00) and does the frame's
 *      set-up (func_8000071C, func_80002730).
 *   3. Answers in the mailbox D_80060B20, so the game goes on.
 *   4. Waits until two retraces have passed since the previous frame began, so the game shows at most 30 pictures a
 *      second.
 *   5. Sends the frame's meshes as graphics tasks (func_80002FA4), never more than two waiting at a time.
 *   Messages from the scheduler (mailbox D_80060AA8): 1 a retrace, 2 a task is done, 4 the reset button (screen black).
 *
 * Worth knowing:
 *   - It answers (3) before it draws (5), so the game builds frame N+1 while frame N is still being drawn, and may
 *     change memory that frame N uses. Seen in Project64: some wrestlers' vertex brightness already frame N+1's, a
 *     fading overlay one step ahead (alpha 0x07 instead of 0x0F), and a mesh given back meanwhile, which makes
 *     func_800028B4 end its batch early (6 tasks instead of 5; which frames depends on timing). Calling func_80003094
 *     right after func_80003050 removes all of it.
 *   - While it sends a frame, this thread itself writes only the two display-list buffers D_8005D8E0[0..1]. Measured
 *     by running the game's code on a PC: vertices, matrices, materials, textures and segment 1 were the same at a
 *     frame's last task as at each task's hand-over (112,266 tasks of 12 matches, 0 differences). */
#include "common.h"

void func_8000071C(s32);
void func_80002730(s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80002FA4 */
s16 func_80002FA4(void *, s16, s16);
#endif
void func_800036DC(s32);
void func_800344C0(void);
s32 func_80036CD0(void *, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80036E00 */
s32 func_80036E00(void *, void *, s32);
#endif
void func_80038410(f32);
void func_800387C0(s32);
extern s16 D_80043612;
extern u8 D_80060AA8[];
extern u8 D_80060B00[];
extern u8 D_80060B20[];
extern void **D_80060B3C;
extern s16 D_800619B4;
extern u8 D_8038F800[];
extern u8 D_803C7C00[];

void func_80003138(void) {
    s16 *msg;
    void **fb;
    s16 count;
    s16 field;
    s32 toggle;
    u32 pending;
    u32 retrace;
#ifdef TARGET_PC
    u32 slot = 0;
#endif

    toggle = 0;
    retrace = 2;
    pending = 0;
    field = 0;
    msg = NULL;
    for (;;) {
        func_80036CD0(D_80060B00, NULL, 1);
        fb = D_80060B3C;
        if (fb != NULL) {
            func_8000071C(0);
            if (toggle & 1) {
                *fb = D_803C7C00;
            } else {
                *fb = D_8038F800;
            }
            toggle ^= 1;
            func_80002730(field);
        }
#ifdef TARGET_PC
        /* PC: the message is a 32-bit word (port_decls.h). */
        func_80036E00(D_80060B20, 0, 1);
#else
        func_80036E00(D_80060B20, NULL, 1);
#endif
        while (retrace < 2) {
#ifdef TARGET_PC
            /* PC: a message has 4 bytes and holds the address as a handle (port.h). */
            func_80036CD0(D_80060AA8, &slot, 1);
            msg = SLOT_TO_PTR(slot);
#else
            func_80036CD0(D_80060AA8, &msg, 1);
#endif
            switch (*msg) {
            case 1:
                retrace++;
                break;
            case 2:
                pending--;
                break;
            case 4:
                D_80043612 = 1;
                pending += 0x40;
                func_80038410(1.0f);
                func_800387C0(1);
                func_800036DC(0);
                break;
            }
        }
        if (fb == NULL) {
            continue;
        }
        func_800344C0();
        retrace = 0;
        count = 0;
        do {
            while (count < D_800619B4 && pending < 2) {
                count = func_80002FA4(fb, field, count);
                pending++;
            }
#ifdef TARGET_PC
            /* PC: a message has 4 bytes and holds the address as a handle (port.h). */
            func_80036CD0(D_80060AA8, &slot, 1);
            msg = SLOT_TO_PTR(slot);
#else
            func_80036CD0(D_80060AA8, &msg, 1);
#endif
            switch (*msg) {
            case 1:
                retrace++;
                break;
            case 2:
                pending--;
                break;
            case 4:
                D_80043612 = 1;
                pending += 0x40;
                func_80038410(1.0f);
                func_800387C0(1);
                func_800036DC(0);
                break;
            }
        } while (count < D_800619B4 || pending != 0);
        field ^= 1;
    }
}
