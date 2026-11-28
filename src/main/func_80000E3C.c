#include "common.h"

typedef struct N { struct N *next; int data; } N;
typedef struct { char pad[0x260]; N *list; char pad2[0x18]; int cnt; } O;
extern u16 D_8005D8D4;
extern u16 D_8005D8D6;
void func_80036CD0(void *, int *, int);
void func_80036E00(int, void *, int);
void func_80038410(float);
void func_800387C0(int);
void func_8003C3A0(void);
void func_80000E3C(O *o) {
    int msg;
    u16 n;
    N *p;
    n = D_8005D8D6;
    while (1) {
        func_80036CD0((char *)o + 0x40, &msg, 1);
        switch (msg) {
        case 0x29A:
            o->cnt++;
            if (!(D_8005D8D4 & 2)) {
                for (p = o->list; p != 0; p = p->next)
                    func_80036E00(p->data, o, 0);
            }
            if (D_8005D8D4 != 0) {
                if (n != 0) {
                    n--;
                } else {
                    D_8005D8D4 |= 2;
                    func_80038410(1.0f);
                    func_800387C0(1);
                }
                func_8003C3A0();
            }
            break;
        case 0x29D:
            D_8005D8D4 = 1;
            for (p = o->list; p != 0; p = p->next)
                func_80036E00(p->data, (char *)o + 0x20, 0);
            break;
        }
    }
}
