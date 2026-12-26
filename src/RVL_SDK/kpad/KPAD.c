#include <types.h>

// HYPOTHESIS: untyped placeholders for the zero-initialized .bss of this unit, sizes and order from the original layout.
unsigned char lbl_804F9FC0[0x14a0] __attribute__((aligned(8))) = { 0 };
unsigned char lbl_804FB460[0x40] __attribute__((aligned(8))) = { 0 };
// HYPOTHESIS: untyped placeholders for the zero-initialized .sbss of this unit, sizes and order from the original layout.
unsigned char lbl_805A0CA0[0x4] __attribute__((aligned(8))) = { 0 };
unsigned char lbl_805A0CA4[0x4] __attribute__((aligned(4))) = { 0 };
unsigned char lbl_805A0CA8[0x8] __attribute__((aligned(4))) = { 0 };
typedef struct { u32 x, y; } Pair;
Pair lbl_805A0CB0 = { 0, 0 };
unsigned char lbl_805A0CB8[0x4] __attribute__((aligned(4))) = { 0 };
unsigned char lbl_805A0CBC[0x4] __attribute__((aligned(4))) = { 0 };

// TODO: clean up, give variables real names
extern int lbl_8059ED5C;
extern int lbl_8059ED60;

void KPADSetFSStickClamp(char a, char b) {
    lbl_8059ED5C = a;
    lbl_8059ED60 = b;
}

extern unsigned char lbl_804F9FC0[];

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
void KPADSetAccParam(int idx, float a, float b) {
    unsigned char* p = lbl_804F9FC0 + idx * 0x528;
    *(float*)(p + 0x9c) = a;
    *(float*)(p + 0xa0) = b;
}

// TODO: clean up, give variables real names
// HYPOTHESIS: per-channel KPAD state is 0x528 bytes; 0x520 is a DPD enable flag.
typedef struct { u8 pad[0x520]; u8 f520; u8 pad2[7]; } KPADChanFlags;
void KPADDisableDPD(int arg0) {
    ((KPADChanFlags *)lbl_804F9FC0)[arg0].f520 = 0;
}

// TODO: clean up, give variables real names
void KPADEnableDPD(int arg0) {
    ((KPADChanFlags *)lbl_804F9FC0)[arg0].f520 = 1;
}

// TODO: clean up, give variables real names
/* jj_80228448 */
extern unsigned char lbl_804F9FC0[];

void KPADiControlDpdCallback(int arg0, int arg1) {
    unsigned char *p;
    void (*fn)(int, int);

    p = lbl_804F9FC0 + arg0 * 0x528;
    if (arg1 == 0) {
        if (*(void (**)(int, int))(p + 0x4D8) != 0 && p[0x523] == 0) {
            p[0x523] = 1;
            fn = *(void (**)(int, int))(p + 0x4D8);
            fn(arg0, 1);
            p[0x522] = 0;
        }
    }
    p[0x51F] = 0;
}

/* jj_80225A88 */
extern double sqrt(float);
extern float lbl_8059ED2C;
typedef struct { char pad0[0x54]; float x, y; char pad1[0x448]; float a, b, c; } Object;
// TODO: clean up, give variables real names
void calc_acc_vertical(Object *p) {
    float nx, oy, ox, t, t2;
    float sum = p->a * p->a + p->b * p->b;
    float x = (float)sqrt(sum);
    float y = -p->c;
    float len = (float)sqrt(sum + y * y);
    if (0.0f == len || len >= 2.0f) return;
    nx = x / len;
    y /= len;
    if (len > 1.0f) len = 2.0f - len;
    ox = p->x;
    t = len * lbl_8059ED2C;
    oy = p->y;
    len *= t;
    nx -= ox;
    t2 = len;
    t2 *= nx;
    x = ox + t2;
    y = oy + len * (y - oy);
    len = (float)sqrt(x * x + y * y);
    if (0.0f != len) {
        p->x = x / len;
        p->y = y / len;
    }
}

/* jj_80227164 */
extern double sqrt(float);

// TODO: clean up, give variables real names
void clamp_stick_circle(float* out, int a, int b, int c, int d) {
    float fa = (float)a;
    float fb = (float)b;
    float fc = (float)c;
    float fd = (float)d;
    float len = (float)sqrt(fa * fa + fb * fb);
    if (len <= fc) {
        out[1] = 0.0f;
        out[0] = 0.0f;
    } else if (len >= fd) {
        out[0] = fa / len;
        out[1] = fb / len;
    } else {
        float t = (len - fc) / (fd - fc) / len;
        out[0] = fa * t;
        out[1] = fb * t;
    }
}

/* jj_802267B0 */
extern f32 lbl_8059ED58;

typedef struct Point {
    f32 x;
    f32 y;
    s8 flag8;
    s8 flag9;
    u8 pad[2];
} Point;

typedef struct Obj {
    u8 pad00[0x5E];
    s8 f5E;
    u8 pad5F[0xB0 - 0x5F];
    f32 fB0;
    f32 fB4;
    u8 padB8[0xC4 - 0xB8];
    Point pts[6];
    u8 pad10C[0x490 - 0x10C];
    f32 f490;
    f32 f494;
    f32 f498;
    u8 pad49C[0x4B8 - 0x49C];
    f32 f4B8;
    f32 f4BC;
} Obj;

// TODO: clean up, give variables real names
s8 select_1obj_continue(Obj* obj) {
    Point* outer;
    Point* inner;
    Point* bestA;
    Point* bestB;
    f32 best;
    f32 dx;
    f32 dy;
    f32 d2;
    f32 vx;
    f32 vy;
    f32 fx;
    f32 fy;
    f32 ty;

    best = lbl_8059ED58 * lbl_8059ED58;
    outer = &obj->pts[4];
    do {
        if (outer->flag8 == 0 && outer->flag9 == 0) {
            inner = &obj->pts[0];
            do {
                if (inner->flag8 == 0) {
                    dx = outer->x - inner->x;
                    dy = outer->y - inner->y;
                    d2 = dx * dx + dy * dy;
                    if (d2 < best) {
                        best = d2;
                        bestA = outer;
                        bestB = inner;
                    }
                }
                inner++;
            } while (inner < &obj->pts[4]);
        }
        outer++;
    } while (outer < &obj->pts[6]);

    if (best == lbl_8059ED58 * lbl_8059ED58) {
        return 0;
    }

    *bestA = *bestB;

    vx = obj->fB0 * obj->f4B8 + obj->fB4 * obj->f4BC;
    vy = obj->fB4 * obj->f4B8 - obj->fB0 * obj->f4BC;
    fx = obj->f490 * vx;
    obj->f494 = vx;
    fy = obj->f490 * vy;
    obj->f498 = vy;

    if (bestA == &obj->pts[4]) {
        obj->pts[5].x = bestA->x + fx;
        ty = bestA->y + fy;
        obj->pts[5].flag8 = 0;
        obj->pts[5].flag9 = -1;
        obj->pts[5].y = ty;
    } else {
        obj->pts[4].x = bestA->x - fx;
        ty = bestA->y - fy;
        obj->pts[4].flag8 = 0;
        obj->pts[4].flag9 = -1;
        obj->pts[4].y = ty;
    }

    if ((s8) obj->f5E < 0) {
        return -1;
    }
    return 1;
}

/* jj_80225760 */
#define Obj Obj_jj80225760

typedef struct Obj {
    u32 w0;
    u32 w4;
    u32 w8;
    u8 pad0C[0x60 - 0x0C];
    u32 w60;
    u32 w64;
    u32 w68;
    u8 pad6C[0x4CC - 0x6C];
    u16 h4cc;
    u16 h4ce;
    u16 h4d0;
    u16 h4d2;
    u16 h4d4;
    u16 h4d6;
} Obj;

void calc_button_repeat(Obj *o, u32 arg1, s32 arg2) {
    if (o->w4 != 0 || o->w8 != 0) {
        o->h4cc = 0;
        o->h4ce = o->h4d0;
        if (o->w4 != 0 && o->h4d2 != 0) {
            o->w0 |= 0x80000000;
        }
    } else if (o->w0 != 0) {
        u16 a;
        u16 r8;
        u32 b;
        a = o->h4cc + arg2;
        o->h4cc = a;
        if (a >= 0x9C40) {
            o->h4cc = a - 0x9C40;
        }
        r8 = o->h4cc;
        if (r8 >= o->h4ce) {
            o->w0 |= 0x80000000;
            b = o->h4ce + o->h4d2;
            o->h4ce = b;
            if (r8 >= 0x4E20) {
                o->h4cc = r8 - 0x4E20;
                o->h4ce = (u16)b - 0x4E20;
            }
        }
    }

    if (arg1 != 2) {
        return;
    }

    if (o->w64 != 0 || o->w68 != 0) {
        o->h4d4 = 0;
        o->h4d6 = o->h4d0;
        if (o->w64 != 0 && o->h4d2 != 0) {
            o->w60 |= 0x80000000;
        }
    } else if (o->w60 != 0) {
        u16 a;
        u16 r6;
        u32 b;
        a = o->h4d4 + arg2;
        o->h4d4 = a;
        if (a >= 0x9C40) {
            o->h4d4 = a - 0x9C40;
        }
        r6 = o->h4d4;
        if (r6 >= o->h4d6) {
            o->w60 |= 0x80000000;
            b = o->h4d6 + o->h4d2;
            o->h4d6 = b;
            if (r6 >= 0x4E20) {
                o->h4d4 = r6 - 0x4E20;
                o->h4d6 = (u16)b - 0x4E20;
            }
        }
    }
}
#undef Obj

/* jj_802265FC */
#define Obj Obj_jj802265FC
#define Point Point_jj802265FC
typedef struct Vec2 {
    f32 x;
    f32 y;
} Vec2;

typedef struct Point {
    f32 x;
    f32 y;
    s8 flag8;
    s8 flag9;
    u8 pad[2];
} Point;

typedef struct Obj {
    u8 pad00[0xB0];
    f32 fB0;
    f32 fB4;
    u8 padB8[0xC4 - 0xB8];
    Point pts[6];
    u8 pad10C[0x4A0 - 0x10C];
    f32 f4A0;
    u8 pad4A4[0x4B8 - 0x4A4];
    f32 f4B8;
    f32 f4BC;
    u8 pad4C0[0x4F4 - 0x4C0];
    f32 f4F4;
    f32 f4F8;
    f32 f4FC;
    f32 f500;
} Obj;

s8 select_1obj_first(Obj* obj) {
    Point* p;
    f32 s[4];
    f32 offX;
    f32 offY;

    p = &obj->pts[0];

    offX = obj->fB0 * obj->f4B8 + obj->fB4 * obj->f4BC;
    offY = obj->fB4 * obj->f4B8 - obj->fB0 * obj->f4BC;
    offX *= obj->f4A0;
    offY *= obj->f4A0;

    do {
        if (p->flag8 == 0) {
            s[2] = p->x - offX;
            s[3] = p->y - offY;
            s[0] = p->x + offX;
            s[1] = p->y + offY;
            if (s[2] <= obj->f4F4 || s[2] >= obj->f4FC || s[3] <= obj->f4F8 || s[3] >= obj->f500) {
                if (s[0] > obj->f4F4 && s[0] < obj->f4FC && s[1] > obj->f4F8 && s[1] < obj->f500) {
                    obj->pts[5] = *p;
                    *(Vec2*)&obj->pts[4].x = *(Vec2*)&s[2];
                    obj->pts[4].flag8 = 0;
                    obj->pts[4].flag9 = -1;
                    return -1;
                }
            } else {
                if (s[0] <= obj->f4F4 || s[0] >= obj->f4FC || s[1] <= obj->f4F8 || s[1] >= obj->f500) {
                    obj->pts[4] = *p;
                    *(Vec2*)&obj->pts[5].x = *(Vec2*)&s[0];
                    obj->pts[5].flag8 = 0;
                    obj->pts[5].flag9 = -1;
                    return -1;
                }
            }
        }
        p++;
    } while (p < &obj->pts[4]);
    return 0;
}
#undef Point
#undef Obj

/* jj_802261EC */
#define Vec2 Vec2_jj802261EC
#pragma fp_contract off
extern float lbl_8059ED40;
extern const float lbl_8059ED48;
typedef struct 
{
  float x;
  float y;
  signed char flag;
  char pad[3];
} Elem;
typedef struct 
{
  float x;
  float y;
} Vec2;
inline static float dot2(const Vec2 *b, const Vec2 *a)
{
  return (a->x * b->x) + (a->y * b->y);
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
s8 select_2obj_first(void *base)
{
  float scale;
  float best = lbl_8059ED48;
  char *new_var;
  float threshold;
  Elem *new_var4[2];
  char *new_var2;
  Elem *outer = (Elem *) (((char *) base) + 0xC4);
  Elem *inner;
  Elem *best_first;
  Elem *best_second;
  char *new_var3;
  threshold = 0.0f;
  scale = 1.0f;
  new_var4[0] = (Elem *) (((char *) base) + 0xE8);
  do
  {
    if (outer->flag == 0)
    {
      new_var = (char *) base;
      inner = outer + 1;
      new_var4[1] = (Elem *) (new_var + 0xE8);
      do
      {
        if (inner->flag == 0)
        {
          float dy;
          float dx = inner->x - outer->x;
          dy = inner->y - outer->y;
          {
            float inverse = scale / ((float) sqrt((dx * dx) + (dy * dy)));
            float speed;
            Vec2 projection;
            dx *= inverse;
            new_var = (char *) base;
            dy *= inverse;
            new_var2 = new_var + 0xB4;
            new_var3 = new_var + 0xB4;
            projection.x = ((*((float *) (((char *) base) + 0xB0))) * dx) + ((*((float *) new_var3)) * dy);
            projection.y = ((*((float *) new_var2)) * dx) - ((*((float *) (new_var + 0xB0))) * dy);
            speed = (*((float *) (((char *) base) + 0x510))) * inverse;
            if ((!(speed <= (*((float *) (new_var + 0x514))))) && (!(speed >= lbl_8059ED40)))
            {
              float value = dot2(&projection, (Vec2 *) (new_var + 0x4B8));
              if (value < threshold)
              {
                float magnitude = -value;
                if (magnitude > best)
                {
                  best = magnitude;
                  best_first = inner;
                  best_second = outer;
                }
              }
              else
                if (value > best)
              {
                best = value;
                best_first = outer;
                best_second = inner;
              }
            }
          }
        }
        inner++;
      }
      while (inner <= new_var4[1]);
    }
    outer++;
  }
  while (outer < new_var4[0]);
  if (best == lbl_8059ED48)
  {
    return 0;
  }
  *((Elem *) (((char *) base) + 0xF4)) = *best_first;
  *((Elem *) (new_var + 0x100)) = *best_second;
  return 2;
}
#undef Vec2

/* jj_8022728C */

// TODO: clean up, give variables real names
void clamp_stick_cross(float *out, int x, int y, int min, int max)
{
    float a, b, len;
    if (x < 0) {
        int v = -x;
        if (v <= min)
            out[0] = 0.0f;
        else if (v >= max)
            out[0] = 1.0f;
        else
            out[0] = (float)-(x + min) / (float)(max - min);
        out[0] = -out[0];
    } else if (x <= min)
        out[0] = 0.0f;
    else if (x >= max)
        out[0] = 1.0f;
    else
        out[0] = (float)(x - min) / (float)(max - min);
    if (y < 0) {
        int v = -y;
        if (v <= min)
            out[1] = 0.0f;
        else if (v >= max)
            out[1] = 1.0f;
        else
            out[1] = (float)-(y + min) / (float)(max - min);
        out[1] = -out[1];
    } else if (y <= min)
        out[1] = 0.0f;
    else if (y >= max)
        out[1] = 1.0f;
    else
        out[1] = (float)(y - min) / (float)(max - min);
    a = out[0];
    b = out[1];
    if (a * a + b * b > 1.0f) {
        len = (float)sqrt(a * a + b * b);
        out[0] = out[0] / len;
        out[1] = out[1] / len;
    }
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
typedef struct { u32 x, y, z; } Triple;
extern f32 lbl_8059ED30;
extern u16 lbl_8059ED38;
extern f32 lbl_8059ED3C, lbl_8059ED44;
#pragma opt_unroll_loops off
void reset_kpad(void *arg0) {
    u8 *p = arg0;
    f32 temp_f1 = *(f32 *)(p + 0xA4);
    f32 z = 0.0f;
    f32 q = 0.75f;
    f32 n = -0.75f;
    f32 v = 1.0f;
    f32 m = -1.0f;
    f32 temp_f0;
    f32 cb;
    u8 *var_r29, *var_r5;
    *(u8 *)(p + 0x51D) = 0;
    *(f32 *)(p + 0x4F4) = m + lbl_8059ED3C;
    *(f32 *)(p + 0x4FC) = v - lbl_8059ED3C;
    *(f32 *)(p + 0x4F8) = n + lbl_8059ED3C;
    *(f32 *)(p + 0x500) = q - lbl_8059ED3C;
    *(f32 *)(p + 0x504) = v / lbl_8059ED44;
    *(f32 *)(p + 0x508) = m / lbl_8059ED44;
    *(f32 *)(p + 0x50C) = lbl_8059ED30 * lbl_8059ED30;
    *(f32 *)(p + 0x514) = *(f32 *)lbl_805A0CBC;
    cb = *(f32 *)lbl_805A0CB8;
    temp_f0 = cb / temp_f1;
    *(f32 *)(p + 0x510) = cb;
    *(s32 *)(p + 8) = 0;
    *(s32 *)(p + 4) = 0;
    *(s32 *)(p + 0) = 0;
    *(u16 *)(p + 0x4CC) = 0;
    *(u16 *)(p + 0x4CE) = *(u16 *)(p + 0x4D0);
    *(u8 *)(p + 0x5E) = 0;
    *(u8 *)(p + 0x4CA) = 0;
    *(Pair *)(p + 0x28) = lbl_805A0CB0;
    *(f32 *)(p + 0x4B8) = v;
    *(f32 *)(p + 0x4BC) = z;
    *(Pair *)(p + 0x20) = *(Pair *)(p + 0x28);
    *(f32 *)(p + 0x30) = z;
    *(f32 *)(p + 0x4B0) = v;
    *(f32 *)(p + 0x34) = v;
    *(f32 *)(p + 0x4B4) = z;
    *(f32 *)(p + 0x38) = z;
    *(Pair *)(p + 0x3C) = lbl_805A0CB0;
    *(f32 *)(p + 0x14) = z;
    *(f32 *)(p + 0xC) = z;
    *(f32 *)(p + 0x10) = m;
    *(f32 *)(p + 0x44) = z;
    *(f32 *)(p + 0x54) = v;
    *(f32 *)(p + 0x58) = z;
    *(f32 *)(p + 0x48) = temp_f1;
    *(f32 *)(p + 0x50) = z;
    *(f32 *)(p + 0x4C) = z;
    *(f32 *)(p + 0x49C) = temp_f1;
    *(f32 *)(p + 0x4A0) = temp_f0;
    *(f32 *)(p + 0x490) = temp_f0;
    *(s32 *)(p + 0x494) = *(s32 *)(p + 0xB0);
    *(s32 *)(p + 0x498) = *(s32 *)(p + 0xB4);
    *(f32 *)(p + 0x18) = v;
    *(f32 *)(p + 0x1C) = z;
    *(Triple *)(p + 0x4A4) = *(Triple *)(p + 0xC);
    *(Pair *)(p + 0x4C0) = *(Pair *)(p + 0x4B8);
    *(u16 *)(p + 0x4C8) = lbl_8059ED38;
    *(u16 *)(p + 0x10C) = 0;
    var_r29 = p + 0xE8;
    do {
        *(s8 *)(var_r29 + 8) = -1;
        var_r29 -= 0xC;
    } while (var_r29 >= p + 0xC4);
    var_r5 = p + 0x100;
    do {
        *(s8 *)(var_r5 + 8) = -1;
        var_r5 -= 0xC;
    } while (var_r5 >= p + 0xF4);
    *(u8 *)(p + 0x10F) = 0;
    *(u8 *)(p + 0x51E) = 1;
}

/* HYPOTHESIS: stick state and raw sample layouts, from the offsets used */
typedef struct {
    u32 w0, w4, w8;
    Pair a;
    Pair b;
    f32 trigL;
    f32 trigR;
} StickExt;
typedef struct {
    Pair origin;
    f32 f8, fC, f10, f14, f18;
} StickNunchuk;
typedef union {
    StickNunchuk nun;
    StickExt ext;
} StickU;
typedef struct {
    u8 pad0[0x60];
    StickU stick;
    u8 pad84[0x4D0 - 0x84];
    u16 h4D0;
    u8 pad4D2[2];
    u16 h4D4;
    u16 h4D6;
    u8 pad4D8[0x51E - 0x4D8];
    u8 reinit;
} StickChan;
typedef struct {
    u8 pad0[0x28];
    u8 mode;
    u8 pad29[3];
    s16 x2C;
    s16 y2E;
    union {
        struct { s8 x, y; } b;
        s16 x30;
    } u30;
    s16 y32;
    u8 trigL;
    u8 trigR;
    u8 type;
} StickRaw;
extern int lbl_8059ED5C, lbl_8059ED60;
extern int lbl_8059ED64, lbl_8059ED68, lbl_8059ED6C, lbl_8059ED70;

void read_kpad_stick(StickChan* p, StickRaw* in) {
    void (*clamp)(float*, int, int, int, int) = clamp_stick_cross;
    StickU* s = &p->stick;
    u8 mode;
    if (*(int*)lbl_805A0CA8 != 0) {
        clamp = clamp_stick_circle;
    }
    mode = in->mode;
    if (mode == 1 && (u8)(in->type + 253) <= 2) {
        {
            if (p->reinit != 0) {
                p->reinit = 0;
                s->nun.origin = lbl_805A0CB0;
                s->nun.f10 = 0.0f;
                s->nun.f8 = 0.0f;
                s->nun.fC = -1.0f;
                s->nun.f14 = 1.0f;
                s->nun.f18 = 0.0f;
            }
            clamp((float*)&s->nun.origin, in->u30.b.x, in->u30.b.y, lbl_8059ED5C, lbl_8059ED60);
        }
    } else if (mode == 2 && (u8)(in->type + 250) <= 2) {
        {
            if (p->reinit != 0) {
                p->reinit = 0;
                s->ext.a = lbl_805A0CB0;
                s->ext.b = lbl_805A0CB0;
                s->ext.trigR = 0.0f;
                s->ext.trigL = 0.0f;
                s->ext.w8 = 0;
                s->ext.w4 = 0;
                s->ext.w0 = 0;
                p->h4D4 = 0;
                p->h4D6 = p->h4D0;
            }
            clamp((float*)&s->ext.a, in->x2C, in->y2E, lbl_8059ED64, lbl_8059ED68);
            clamp((float*)&s->ext.b, in->u30.x30, in->y32, lbl_8059ED64, lbl_8059ED68);
            {
            int hi = lbl_8059ED70;
            int lo = lbl_8059ED6C;
            if (in->trigL <= lo) {
                s->ext.trigL = 0.0f;
            } else if (in->trigL >= hi) {
                s->ext.trigL = 1.0f;
            } else {
                s->ext.trigL = (f32)(in->trigL - lo) / (f32)(hi - lo);
            }
            }
            {
            int hi = lbl_8059ED70;
            int lo = lbl_8059ED6C;
            if (in->trigR <= lo) {
                s->ext.trigR = 0.0f;
            } else if (in->trigR >= hi) {
                s->ext.trigR = 1.0f;
            } else {
                s->ext.trigR = (f32)(in->trigR - lo) / (f32)(hi - lo);
            }
            }
        }
    }
}

/* calc_acc_horizon */
extern float lbl_8059ED34;
extern u16 lbl_8059ED38;
// HYPOTHESIS: layout from the offsets calc_acc_horizon uses
typedef struct {
    u8 pad0[0xA8];
    f32 fA8, fAC;
    u8 padB0[0x4A4 - 0xB0];
    f32 accX, accY;
    u8 pad4AC[0x4B8 - 0x4AC];
    f32 hx, hy;
    f32 hx2, hy2;
    u16 h4C8;
    u8 pad4CA[0x50C - 0x4CA];
    f32 f50C;
} HoriObj;
void calc_acc_horizon(HoriObj *p) {
    f32 len = (f32)sqrt(p->accX * p->accX + p->accY * p->accY);
    f32 vx, vy, x, y, t;
    if (0.0f == len || len >= 2.0f) return;
    vx = p->accX / len;
    vy = p->accY / len;
    if (len > 1.0f) len = 2.0f - len;
    len *= len * lbl_8059ED2C;
    x = p->hx + len * ((p->fA8 * vx + p->fAC * vy) - p->hx);
    y = p->hy + len * ((p->fAC * vx - p->fA8 * vy) - p->hy);
    t = (f32)sqrt(x * x + y * y);
    if (0.0f == t) return;
    p->hx = x / t;
    p->hy = y / t;
    p->hx2 = p->hx2 + lbl_8059ED34 * (p->hx - p->hx2);
    p->hy2 = p->hy2 + lbl_8059ED34 * (p->hy - p->hy2);
    x = p->hx - p->hx2;
    y = p->hy - p->hy2;
    if (x * x + y * y <= p->f50C) {
        if (p->h4C8 != 0) p->h4C8--;
    } else {
        p->h4C8 = lbl_8059ED38;
    }
}

/* select_2obj_continue */
extern float lbl_8059ED40;
extern float lbl_8059ED4C;
// HYPOTHESIS: layout from the offsets select_2obj_continue uses
typedef struct { f32 x, y; s8 err; u8 pad[3]; } S2Obj;
typedef struct { f32 x, y; } S2Vec;
typedef struct {
    u8 pad0[0xC4];
    S2Obj sample[4];
    S2Obj regular[2];
    u8 pad10C[0x494 - 0x10C];
    f32 f494, f498;
    f32 f49C;
    u8 pad4A0[0x504 - 0x4A0];
    f32 f504, f508, f50C, f510, f514;
} S2Kpad;
s8 select_2obj_continue(S2Kpad *kp) {
    S2Obj *op1, *op2, *rp1, *rp2;
    f32 f1, vs, dx, dy, min = 2.0f;
    S2Vec nrm;
    s8 rev;
    op1 = kp->sample;
    do {
        if (op1->err == 0) {
            op2 = op1 + 1;
            do {
                if (op2->err == 0) {
                    dx = op2->x - op1->x;
                    dy = op2->y - op1->y;
                    f1 = 1.0f / (f32)sqrt(dx * dx + dy * dy);
                    nrm.x = dx * f1;
                    nrm.y = dy * f1;
                    f1 *= kp->f510;
                    if (!(f1 <= kp->f514) && !(f1 >= lbl_8059ED40)) {
                        f1 -= kp->f49C;
                        if (f1 < 0.0f) f1 *= kp->f508;
                        else f1 *= kp->f504;
                        if (!(f1 >= 1.0f)) {
                            vs = kp->f494 * nrm.x + kp->f498 * nrm.y;
                            if (vs < 0.0f) { vs = -vs; rev = 1; }
                            else rev = 0;
                            if (!(vs <= lbl_8059ED4C)) {
                                f1 += (1.0f - vs) / (1.0f - lbl_8059ED4C);
                                if (f1 < min) {
                                    min = f1;
                                    if (rev) { rp1 = op2; rp2 = op1; }
                                    else { rp1 = op1; rp2 = op2; }
                                }
                            }
                        }
                    }
                }
                ++op2;
            } while (op2 <= &kp->sample[3]);
        }
        ++op1;
    } while (op1 < &kp->sample[3]);
    if (2.0f == min) return 0;
    kp->regular[0] = *rp1;
    kp->regular[1] = *rp2;
    return 2;
}

/* KPADiSamplingCallback */
// HYPOTHESIS: WPAD prototypes as this unit calls them.
s32 WPADProbe(s32 chan, s32 *type);
void WPADRead(s32 chan, void *status);
u8 WPADGetDataFormat(s32 chan);
u8 WPADGetSensorBarPosition(void);
BOOL WPADIsDpdEnabled(s32 chan);
s32 WPADControlDpd(s32 chan, u32 command, void (*cb)(int, int));
s32 WPADSetDataFormat(s32 chan, u32 fmt);
// HYPOTHESIS: per-device-type DPD command and data format, two entries per row.
extern const u8 lbl_8047E234[][2];

// HYPOTHESIS: per-channel layout from the offsets KPADiSamplingCallback uses.
typedef struct {
    u8 pad0[0x36];
    u8 fmt;
    u8 pad37;
} KSRing;
typedef struct {
    u8 pad0[0xB8];
    f32 centerX, centerY;
    f32 dpdScale;
    u8 padC4[0x10E - 0xC4];
    u8 ringIdx;
    u8 ringCount;
    KSRing ring[16];
    u8 pad490[0x4D8 - 0x490];
    void (*controlCb)(s32, s32);
    u8 pad4DC[0x518 - 0x4DC];
    void (*samplingCb)(s32);
    u8 pad51C[0x51F - 0x51C];
    u8 dpdBusy;
    u8 dpdWanted;
    u8 dpdCommand;
    u8 cbBusy;
    u8 cbDone;
    u8 sensorDirty;
    u8 sensorUseBar;
    u8 pad526[2];
} KSKpad;

static inline void KSCalcDpdScale(KSKpad *kp) {
    f32 w = 1.0f;
    f32 h = 0.75f;
    f32 len = (f32)sqrt(w * w + h * h);
    if (kp->centerX < 0.0f) w += kp->centerX;
    else w -= kp->centerX;
    if (kp->centerY < 0.0f) h += kp->centerY;
    else h -= kp->centerY;
    w = (w < h) ? w : h;
    kp->dpdScale = len / w;
}

void KPADiSamplingCallback(s32 chan) {
    KSKpad *kp = &((KSKpad *)lbl_804F9FC0)[chan];
    s32 type;
    u32 dev;
    u32 idx;
    KSRing *rp;
    const u8 *row;
    u32 cmd;

    if (WPADProbe(chan, &type) != -1) {
        idx = kp->ringIdx;
        if (idx >= 16) idx = 0;
        rp = &kp->ring[idx];
        WPADRead(chan, rp);
        rp->fmt = WPADGetDataFormat(chan);
        kp->ringIdx = idx + 1;
        if (kp->ringCount < 16) kp->ringCount++;

        if (kp->sensorDirty != 0) {
            f32 y;
            if (kp->sensorUseBar != 0) {
                if (WPADGetSensorBarPosition() == 1) y = 0.2f;
                else y = -0.2f;
            } else {
                y = 0.0f;
            }
            kp->centerX = 0.0f;
            kp->centerY = -y;
            KSCalcDpdScale(kp);
            kp->sensorDirty = 0;
        }

        switch (type) {
        case 0:
        case 0xFB:
        case 0xFC:
        case 0xFF:
            dev = 0;
            break;
        case 1:
            dev = 2;
            break;
        case 2:
            dev = 4;
            break;
        default:
            goto end;
        }
        if (kp->dpdWanted != 0) dev++;
        cmd = WPADIsDpdEnabled(chan) ? kp->dpdCommand : 0;
        row = lbl_8047E234[dev];
        if (cmd != row[0]) {
            if (kp->controlCb != NULL && kp->cbBusy == 0) {
                kp->cbBusy = 1;
                kp->controlCb(chan, 0);
                kp->cbDone = 0;
            }
            if (kp->dpdBusy == 0) {
                kp->dpdBusy = 1;
                if (WPADControlDpd(chan, row[0], KPADiControlDpdCallback) == 0) {
                    kp->dpdCommand = row[0];
                }
            }
        } else {
            cmd = row[1];
            if (rp->fmt != cmd) {
                WPADSetDataFormat(chan, cmd);
            }
        }
    }
end:
    if (kp->samplingCb != NULL) kp->samplingCb(chan);
}

/* Shared layout for the functions below. Field names follow the public KPAD.h; the ones past the public part are
   named after what the code does with them. */
#define Vec2 KPADVec2
typedef struct Vec2 {
    f32 x, y;
} Vec2;

typedef struct {
    f32 x, y, z;
} KPADVec;

typedef struct {
    s16 x, y, z;
} WPADAccUnit;

typedef struct {
    s16 x, y;
    u16 size;
    u8 traceId;
    u8 pad;
} WPADDpdObject;

// One raw sample as WPADRead leaves it, plus the data format it was read with.
typedef struct {
    u16 button;
    s16 accX, accY, accZ;
    WPADDpdObject obj[4];
    u8 dev;
    s8 err;
    union {
        struct {
            s16 accX, accY, accZ;
        } fs;
        struct {
            u16 button;
        } cl;
        u16 raw[6];
    } ex;
    u8 fmt;
    u8 pad37;
} KPADSample;

typedef struct {
    f32 x, y;
    s8 error;
    s8 estimated;
    u8 pad[2];
} KPADObject;

typedef struct {
    u32 hold, trig, release;
    KPADVec acc;
    f32 accValue, accSpeed;
    Vec2 pos, vec;
    f32 speed;
    Vec2 horizon, horiVec;
    f32 horiSpeed;
    f32 dist, distVec, distSpeed;
    Vec2 accVertical;
    u8 devType;
    s8 wpadErr;
    s8 dpdValid;
    u8 dataFormat;
    union {
        struct {
            Vec2 stick;
            KPADVec acc;
            f32 accValue, accSpeed;
        } fs;
        struct {
            u32 hold, trig, release;
        } cl;
        u32 raw[9];
    } ex;
} KPADStatus;

typedef struct {
    KPADStatus status;
    f32 posPlayRadius, posSensitivity;
    f32 horiPlayRadius, horiSensitivity;
    f32 distPlayRadius, distSensitivity;
    f32 accPlayRadius, accSensitivity;
    f32 dpdDist;
    Vec2 accHorizon, dpdHorizon, center;
    f32 dpdScale;
    KPADObject sample[4];
    KPADObject regular[2];
    s16 validObjs;
    u8 ringIdx;
    u8 ringCount;
    KPADSample ring[16];
    f32 secLength;
    Vec2 secNormal;
    f32 secDist, secReference;
    KPADVec hardAcc;
    Vec2 secHorizon, accHori, accHoriSmooth;
    u16 accHoriTimer;
    u8 secStableCount;
    u8 pad4CB;
    u16 repeatCount, repeatNext, repeatDelay, repeatPulse;
    u16 exRepeatCount, exRepeatNext;
    void (*controlCb)(s32, s32);
    KPADVec accScale;
    KPADVec fsAccScale;
    f32 boundMinX, boundMinY, boundMaxX, boundMaxY;
    f32 distInv, distInvNeg, horiLimitSq, distNumerator, distMin;
    void (*samplingCb)(s32);
    u8 busy;
    u8 needReset;
    u8 reinitStick;
    u8 dpdBusy, dpdWanted, dpdCommand;
    u8 cbBusy, cbDone;
    u8 sensorDirty, sensorUseBar;
    u8 reviseAcc;
    u8 pad527;
} KPADInside;

extern f32 lbl_8059ED74, lbl_8059ED78;

void PSMTXMultVec(const f32 m[3][4], const KPADVec *src, KPADVec *dst);

static inline f32 clamp_acc(f32 acc, f32 limit) {
    if (acc < 0.0f) {
        if (acc < -limit) return -limit;
    } else {
        if (acc > limit) return limit;
    }
    return acc;
}

static inline void calc_acc(KPADInside *kp, f32 *acc, f32 next) {
    f32 rate, diff;
    diff = next - *acc;
    if (diff < 0.0f) {
        rate = -diff;
    } else {
        rate = diff;
    }
    if (rate >= kp->accPlayRadius) {
        rate = 1.0f;
    } else {
        rate /= kp->accPlayRadius;
        rate *= rate;
        rate *= rate;
    }
    rate *= kp->accSensitivity;
    *acc += rate * diff;
}

// Reads the accelerometers of the remote and of the free-style unit.
void read_kpad_acc(KPADInside *kp, KPADSample *raw) {
    KPADVec fsAcc;
    KPADVec prev;
    KPADVec fsPrev;

    switch (raw->fmt) {
    case 1:
    case 2:
    case 4:
    case 5:
    case 7:
    case 8:
        break;
    case 3:
    case 6:
    default:
        return;
    }

    kp->hardAcc.x = clamp_acc((f32)-raw->accX * kp->accScale.x, lbl_8059ED74);
    kp->hardAcc.y = clamp_acc((f32)-raw->accZ * kp->accScale.z, lbl_8059ED74);
    kp->hardAcc.z = clamp_acc((f32)raw->accY * kp->accScale.y, lbl_8059ED74);

    prev = kp->status.acc;
    calc_acc(kp, &kp->status.acc.x, kp->hardAcc.x);
    calc_acc(kp, &kp->status.acc.y, kp->hardAcc.y);
    calc_acc(kp, &kp->status.acc.z, kp->hardAcc.z);
    kp->status.accValue = (f32)sqrt(kp->status.acc.x * kp->status.acc.x + kp->status.acc.y * kp->status.acc.y +
                                    kp->status.acc.z * kp->status.acc.z);
    prev.x -= kp->status.acc.x;
    prev.y -= kp->status.acc.y;
    prev.z -= kp->status.acc.z;
    kp->status.accSpeed = (f32)sqrt(prev.x * prev.x + prev.y * prev.y + prev.z * prev.z);

    calc_acc_horizon((HoriObj *)kp);
    calc_acc_vertical((Object *)kp);

    if (raw->err == 0 && raw->dev == 1 && (raw->fmt == 4 || raw->fmt == 5)) {
        fsAcc.x = clamp_acc((f32)-raw->ex.fs.accX * kp->fsAccScale.x, lbl_8059ED78);
        fsAcc.y = clamp_acc((f32)-raw->ex.fs.accZ * kp->fsAccScale.z, lbl_8059ED78);
        fsAcc.z = clamp_acc((f32)raw->ex.fs.accY * kp->fsAccScale.y, lbl_8059ED78);
        if (kp->reviseAcc != 0) {
            PSMTXMultVec((const f32(*)[4])lbl_804FB460, &fsAcc, &fsAcc);
        }

        fsPrev = kp->status.ex.fs.acc;
        calc_acc(kp, &kp->status.ex.fs.acc.x, fsAcc.x);
        calc_acc(kp, &kp->status.ex.fs.acc.y, fsAcc.y);
        calc_acc(kp, &kp->status.ex.fs.acc.z, fsAcc.z);
        kp->status.ex.fs.accValue = (f32)sqrt(kp->status.ex.fs.acc.x * kp->status.ex.fs.acc.x +
                                              kp->status.ex.fs.acc.y * kp->status.ex.fs.acc.y +
                                              kp->status.ex.fs.acc.z * kp->status.ex.fs.acc.z);
        fsPrev.x -= kp->status.ex.fs.acc.x;
        fsPrev.y -= kp->status.ex.fs.acc.y;
        fsPrev.z -= kp->status.ex.fs.acc.z;
        kp->status.ex.fs.accSpeed = (f32)sqrt(fsPrev.x * fsPrev.x + fsPrev.y * fsPrev.y + fsPrev.z * fsPrev.z);
    }
}

// Updates horizon, distance and pointer position from the two chosen sensor bar objects.
void calc_dpd_variable(KPADInside *kp, s8 valid) {
    Vec2 next;
    Vec2 v;
    f32 rotX, rotY;
    f32 dist, diff, speed, rate, cosine, sine, midX, midY;

    if (valid == 0) {
        kp->status.dpdValid = 0;
        return;
    }

    next.x = kp->dpdHorizon.x * kp->secNormal.x + kp->dpdHorizon.y * kp->secNormal.y;
    next.y = kp->dpdHorizon.y * kp->secNormal.x - kp->dpdHorizon.x * kp->secNormal.y;
    if (kp->status.dpdValid == 0) {
        kp->status.horizon = next;
        kp->status.horiVec = *(Vec2 *)&lbl_805A0CB0;
        kp->status.horiSpeed = 0.0f;
    } else {
        v.x = next.x - kp->status.horizon.x;
        v.y = next.y - kp->status.horizon.y;
        speed = (f32)sqrt(v.x * v.x + v.y * v.y);
        if (speed >= kp->horiPlayRadius) {
            rate = 1.0f;
        } else {
            rate = speed / kp->horiPlayRadius;
            rate *= rate;
            rate *= rate;
        }
        rate *= kp->horiSensitivity;
        v.x = kp->status.horizon.x + rate * v.x;
        v.y = kp->status.horizon.y + rate * v.y;
        rate = (f32)sqrt(v.x * v.x + v.y * v.y);
        v.x /= rate;
        v.y /= rate;
        kp->status.horiVec.x = v.x - kp->status.horizon.x;
        kp->status.horiVec.y = v.y - kp->status.horizon.y;
        kp->status.horiSpeed = (f32)sqrt(kp->status.horiVec.x * kp->status.horiVec.x +
                                         kp->status.horiVec.y * kp->status.horiVec.y);
        kp->status.horizon = v;
    }

    dist = kp->distNumerator / kp->secLength;
    if (kp->status.dpdValid == 0) {
        kp->status.dist = dist;
        kp->status.distVec = 0.0f;
        kp->status.distSpeed = 0.0f;
    } else {
        diff = dist - kp->status.dist;
        if (diff < 0.0f) {
            rate = -diff;
        } else {
            rate = diff;
        }
        if (rate >= kp->distPlayRadius) {
            rate = 1.0f;
        } else {
            rate /= kp->distPlayRadius;
            rate *= rate;
            rate *= rate;
        }
        rate *= kp->distSensitivity;
        kp->status.distVec = rate * diff;
        if (kp->status.distVec < 0.0f) {
            kp->status.distSpeed = -kp->status.distVec;
        } else {
            kp->status.distSpeed = kp->status.distVec;
        }
        kp->status.dist += kp->status.distVec;
    }

    v.x = 0.5f * (kp->regular[0].x + kp->regular[1].x);
    v.y = 0.5f * (kp->regular[0].y + kp->regular[1].y);
    cosine = kp->secNormal.x * kp->dpdHorizon.x + kp->secNormal.y * kp->dpdHorizon.y;
    sine = -kp->secNormal.y * kp->dpdHorizon.x + kp->secNormal.x * kp->dpdHorizon.y;
    rotX = cosine * v.x - sine * v.y;
    rotY = sine * v.x + cosine * v.y;
    v.x = kp->dpdScale * (kp->center.x - rotX);
    v.y = kp->dpdScale * (kp->center.y - rotY);
    next.x = -kp->accHorizon.y * v.x + kp->accHorizon.x * v.y;
    next.y = -kp->accHorizon.x * v.x - kp->accHorizon.y * v.y;
    if (kp->status.dpdValid == 0) {
        kp->status.pos = next;
        kp->status.vec = *(Vec2 *)&lbl_805A0CB0;
        kp->status.speed = 0.0f;
    } else {
        v.x = next.x - kp->status.pos.x;
        v.y = next.y - kp->status.pos.y;
        speed = (f32)sqrt(v.x * v.x + v.y * v.y);
        if (speed >= kp->posPlayRadius) {
            rate = 1.0f;
        } else {
            rate = speed / kp->posPlayRadius;
            rate *= rate;
            rate *= rate;
        }
        rate *= kp->posSensitivity;
        kp->status.vec.x = rate * v.x;
        kp->status.vec.y = rate * v.y;
        kp->status.speed =
            (f32)sqrt(kp->status.vec.x * kp->status.vec.x + kp->status.vec.y * kp->status.vec.y);
        kp->status.pos.x += kp->status.vec.x;
        kp->status.pos.y += kp->status.vec.y;
    }

    kp->status.dpdValid = valid;
}

extern f32 lbl_8059ED50, lbl_8059ED54;

// Picks the two sensor bar objects out of the four the camera reports.
void read_kpad_dpd(KPADInside *kp, KPADSample *raw) {
    WPADDpdObject *wp;
    KPADObject *op, *op2;
    KPADObject *first, *last;
    f32 dy, dx, inv, dist;
    s8 valid;

    if (raw->fmt == 2 || raw->fmt == 5 || raw->fmt == 8) {
        wp = &raw->obj[3];
        op = &kp->sample[3];
        do {
            if (wp->size != 0) {
                op->x = 0.001953125f * (f32)wp->x - 0.99902344f;
                op->y = 0.001953125f * (f32)wp->y - 0.74902344f;
                op->error = 0;
                op->estimated = 0;
            } else {
                op->error = -1;
            }
            --wp;
        } while (--op >= &kp->sample[0]);
    } else {
        op = &kp->sample[3];
        do {
            op->error = -1;
        } while (--op >= &kp->sample[0]);
    }

    first = &kp->sample[0];
    last = &kp->sample[3];
    op = last;
    do {
        if (op->error >= 0 && (op->x <= kp->boundMinX || op->x >= kp->boundMaxX || op->y <= kp->boundMinY ||
                               op->y >= kp->boundMaxY)) {
            op->error |= 1;
        }
    } while (--op >= first);

    op = first;
    do {
        if (op->error == 0) {
            op2 = op + 1;
            do {
                if (op2->error == 0 && op->x == op2->x && op->y == op2->y) {
                    op2->error |= 2;
                }
            } while (++op2 <= last);
        }
    } while (++op < last);

    kp->validObjs = 0;
    op = &kp->sample[3];
    do {
        if (op->error == 0) ++kp->validObjs;
    } while (--op >= &kp->sample[0]);

    if (!(kp->status.accVertical.x <= lbl_8059ED54)) {
        if (kp->status.dpdValid == 2 || kp->status.dpdValid == -2) {
            if (kp->validObjs >= 2 && (valid = select_2obj_continue((S2Kpad *)kp))) goto selected;
            if (kp->validObjs >= 1 && (valid = select_1obj_continue((Obj *)kp))) goto selected;
        } else if (kp->status.dpdValid == 1 || kp->status.dpdValid == -1) {
            if (kp->validObjs >= 2 && (valid = select_2obj_first(kp))) goto selected;
            if (kp->validObjs >= 1 && (valid = select_1obj_continue((Obj *)kp))) goto selected;
        } else {
            if (kp->validObjs >= 2 && (valid = select_2obj_first(kp))) goto selected;
            if (kp->validObjs == 1 && (valid = select_1obj_first((Obj_jj802265FC *)kp))) goto selected;
        }
    }
    valid = 0;

selected:
    if (valid != 0) {
        dx = kp->regular[1].x - kp->regular[0].x;
        dy = kp->regular[1].y - kp->regular[0].y;
        dist = (f32)sqrt(dx * dx + dy * dy);
        inv = 1.0f / dist;
        kp->secLength = dist;
        dx *= inv;
        dy *= inv;
        kp->secDist = kp->distNumerator * inv;
        kp->secNormal.x = dx;
        kp->secNormal.y = dy;
        kp->secHorizon.x = kp->dpdHorizon.x * dx + kp->dpdHorizon.y * dy;
        kp->secHorizon.y = kp->dpdHorizon.y * dx - kp->dpdHorizon.x * dy;

        if (kp->accHoriTimer == 0 &&
            kp->secHorizon.x * kp->accHori.x + kp->secHorizon.y * kp->accHori.y <= lbl_8059ED50) {
            kp->regular[0].error = kp->regular[1].error = 1;
            valid = 0;
        }

        if (kp->status.dpdValid == 2 && valid == 2) {
            if (kp->secStableCount == 200) {
                kp->secReference = kp->secLength;
            } else {
                kp->secStableCount++;
            }
        } else {
            kp->secStableCount = 0;
        }
    } else {
        kp->secStableCount = 0;
    }

    calc_dpd_variable(kp, valid);
}

s32 WPADGetStatus(void);
void WPADGetAccGravityUnit(s32 chan, u32 type, WPADAccUnit *unit);
void WPADSetSamplingCallback(s32 chan, void (*cb)(s32));
int OSDisableInterrupts(void);
int OSRestoreInterrupts(int enabled);
void *memcpy(void *dst, const void *src, u32 size);

// Tells the application that the pointer camera has been switched off.
static inline void notify_dpd_disabled(KPADInside *kp, s32 chan) {
    if (kp->controlCb != NULL && kp->cbDone == 0) {
        kp->cbDone = 1;
        kp->controlCb(chan, 1);
        kp->cbBusy = 0;
    }
    kp->dpdBusy = 0;
}

// Fills samplingBufs with up to length samples, newest first.
s32 KPADRead(s32 chan, KPADStatus *samplingBufs, u32 length) {
    KPADSample newest;
    KPADInside *kp = &((KPADInside *)lbl_804F9FC0)[chan];
    KPADStatus *sp;
    KPADStatus *scan;
    KPADStatus *dst;
    u32 left;
    u32 samples;
    KPADSample *raw;
    s32 count = 0;
    u32 total;
    u32 n;
    s32 idx;
    s32 enabled;
    s32 result;
    u32 button, zc, clButton, hold, change, old;
    u8 dev, rawDev;

    if (WPADGetStatus() != 3) return 0;

    enabled = OSDisableInterrupts();
    if (kp->busy != 0) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    kp->busy = 1;
    result = WPADProbe(chan, NULL);
    if (result == -1 && kp->controlCb != NULL && kp->cbBusy != 0 && kp->cbDone == 0) {
        notify_dpd_disabled(kp, chan);
    }
    OSRestoreInterrupts(enabled);

    if (kp->needReset != 0) {
        kp->status.wpadErr = result;
        reset_kpad(kp);
    }
    WPADSetSamplingCallback(chan, KPADiSamplingCallback);

    if (kp->ringCount != 0 && samplingBufs != NULL && length != 0) {
        s32 ringEnabled = OSDisableInterrupts();
        total = kp->ringCount;
        count = total;
        if (total > length) count = length;
        dst = &samplingBufs[count];
        left = count;
        kp->ringCount = 0;
        idx = kp->ringIdx - count;
        if (idx < 0) idx += 16;

        --dst;
        while (--left != 0) {
            *(KPADSample *)--dst = kp->ring[idx];
            if (++idx >= 16) idx = 0;
        }
        newest = kp->ring[idx];
        OSRestoreInterrupts(ringEnabled);

        {
        WPADAccUnit coreUnit = { 1, 1, 1 };
        WPADAccUnit fsUnit = { 1, 1, 1 };

        WPADGetAccGravityUnit(chan, 0, &coreUnit);
        if (coreUnit.x * (coreUnit.z * coreUnit.y) != 0) {
            kp->accScale.x = 1.0f / (f32)coreUnit.x;
            kp->accScale.y = 1.0f / (f32)coreUnit.y;
            kp->accScale.z = 1.0f / (f32)coreUnit.z;
        } else {
            kp->accScale.z = kp->accScale.y = kp->accScale.x = 0.01f;
        }
        WPADGetAccGravityUnit(chan, 1, &fsUnit);
        if (fsUnit.x * (fsUnit.z * fsUnit.y) != 0) {
            kp->fsAccScale.x = 1.0f / (f32)fsUnit.x;
            kp->fsAccScale.y = 1.0f / (f32)fsUnit.y;
            kp->fsAccScale.z = 1.0f / (f32)fsUnit.z;
        } else {
            kp->fsAccScale.z = kp->fsAccScale.y = kp->fsAccScale.x = 0.005f;
        }
        }

        button = zc = clButton = 0xFFFF;
        dev = 0xFD;
        n = count;
        sp = &samplingBufs[count];
        scan = sp - 1;
        do {
            --scan;
            raw = n > 1 ? (KPADSample *)scan : &newest;
            switch (raw->err) {
            case 0:
                dev = raw->dev;
                if (dev == 1) {
                    zc = raw->button;
                    clButton = 0;
                } else if (dev == 2) {
                    clButton = raw->ex.cl.button;
                    zc = 0;
                } else {
                    clButton = 0;
                    zc = 0;
                }
                // fall through
            case -2:
            case -7:
                button = raw->button;
                break;
            }
        } while (--n != 0);

        if (button == 0xFFFF) {
            do {
                memcpy(samplingBufs, kp, sizeof(KPADStatus));
                samplingBufs++;
            } while (--count != 0);
        } else {
            if (zc == 0xFFFF) zc = kp->status.hold;
            if (clButton == 0xFFFF) clButton = kp->status.ex.cl.hold;

            old = kp->status.hold & 0xFFFF;
            kp->status.hold = (button & 0x9FFF) | (zc & 0x6000);
            change = kp->status.hold ^ old;
            kp->status.trig = change & kp->status.hold;
            kp->status.release = change & old;
            if (dev == 2) {
                old = kp->status.ex.cl.hold & 0xFFFF;
                kp->status.ex.cl.hold = clButton & 0xFFFF;
                change = kp->status.ex.cl.hold ^ old;
                kp->status.ex.cl.trig = change & kp->status.ex.cl.hold;
                kp->status.ex.cl.release = change & old;
            }
            calc_button_repeat((Obj_jj80225760 *)kp, dev, total);

            samples = count;
            --sp;
            do {
                --sp;
                raw = samples > 1 ? (KPADSample *)sp : &newest;
                kp->status.wpadErr = raw->err;
                rawDev = raw->dev;
                if (kp->status.devType != rawDev && (u8)(raw->err + 2) <= 2) {
                    kp->status.devType = rawDev;
                    kp->reinitStick = 1;
                }
                kp->status.dataFormat = raw->fmt;
                switch (raw->err) {
                case 0:
                    read_kpad_stick((StickChan *)kp, (StickRaw *)raw);
                    // fall through
                case -7:
                    read_kpad_acc(kp, raw);
                    read_kpad_dpd(kp, raw);
                    break;
                default:
                    kp->status.dpdValid = 0;
                    break;
                }
                sp[1] = kp->status;
            } while (--samples != 0);
        }
    }

    kp->busy = 0;
    return count;
}

void WPADInit(void);
u8 WPADGetDpdSensitivity(void);
void WPADControlMotor(s32 chan, u32 command);
void OSRegisterVersion(const char *version);
void *memset(void *dst, int value, u32 size);
double sin(double x);
double cos(double x);
extern const char *lbl_8059ED10;
extern f32 lbl_8059ED14;
extern Vec2 lbl_8059ED18, lbl_8059ED20;
extern f32 lbl_8059ED28, lbl_8059ED7C;

// Rotation that levels the free-style unit's accelerometer.
#define KPAD_FS_ROT ((f32(*)[4])lbl_804FB460)

static inline void set_obj_interval(f32 interval) {
    s32 enabled = OSDisableInterrupts();
    lbl_8059ED28 = interval;
    *(f32 *)lbl_805A0CB8 = *(f32 *)lbl_805A0CBC = interval / 0.383864f;
    OSRestoreInterrupts(enabled);
}

static inline void init_ring(KPADInside *kp) {
    u32 i = 0;
    KPADSample *raw = kp->ring;
    do {
        raw->err = -1;
    } while (raw++, ++i < 16);
}

// Stops every motor and asks each channel to start over at its next read.
static inline void reset_all_channels(void) {
    s32 chan = 3;
    KPADInside *kp = &((KPADInside *)lbl_804F9FC0)[3];
    do {
        if (WPADGetStatus() == 3) {
            WPADControlMotor(chan, 0);
        }
        kp->needReset = 1;
        --kp;
    } while (--chan >= 0);
}

// Clears every channel and sets the default sensitivities.
void KPADInit(void) {
    KPADInside *kp;
    s32 chan;
    u32 i;

    WPADInit();
    memset(lbl_804F9FC0, 0, sizeof(lbl_804F9FC0));
    lbl_8059ED40 = 1.0f + (f32)WPADGetDpdSensitivity();

    kp = (KPADInside *)lbl_804F9FC0;
    for (chan = 0; chan < 4; chan++, kp++) {
        kp->dpdWanted = 1;
        kp->dpdCommand = 0;
        kp->status.devType = 0xFD;
        kp->status.dataFormat = 0;
        kp->dpdDist = lbl_8059ED14;
        kp->accHorizon = lbl_8059ED18;
        kp->dpdHorizon = lbl_8059ED20;
        kp->center = *(Vec2 *)lbl_805A0CA0;
        KSCalcDpdScale((KSKpad *)kp);
        kp->posPlayRadius = kp->horiPlayRadius = kp->distPlayRadius = kp->accPlayRadius = 0.0f;
        kp->posSensitivity = kp->horiSensitivity = kp->distSensitivity = kp->accSensitivity = 1.0f;
        kp->repeatDelay = 40000;
        kp->repeatPulse = 0;
        kp->repeatCount = 0;
        kp->repeatNext = kp->repeatDelay;
        kp->exRepeatCount = 0;
        kp->exRepeatNext = kp->repeatDelay;
        kp->sensorDirty = 1;
        kp->sensorUseBar = 1;
        kp->reviseAcc = 0;

        KPAD_FS_ROT[0][0] = 1.0f;
        KPAD_FS_ROT[0][1] = 0.0f;
        KPAD_FS_ROT[0][2] = 0.0f;
        KPAD_FS_ROT[0][3] = 0.0f;
        KPAD_FS_ROT[1][0] = 0.0f;
        KPAD_FS_ROT[1][1] = (f32)cos(0.017453292f * lbl_8059ED7C);
        KPAD_FS_ROT[1][2] = (f32)-sin(0.017453292f * lbl_8059ED7C);
        KPAD_FS_ROT[1][3] = 0.0f;
        KPAD_FS_ROT[2][0] = 0.0f;
        KPAD_FS_ROT[2][1] = (f32)sin(0.017453292f * lbl_8059ED7C);
        KPAD_FS_ROT[2][2] = (f32)cos(0.017453292f * lbl_8059ED7C);
        KPAD_FS_ROT[2][3] = 0.0f;

        init_ring(kp);
    }

    set_obj_interval(lbl_8059ED28);

    reset_all_channels();

    OSRegisterVersion(lbl_8059ED10);
}
#undef Vec2
