/* Stormchime | an electric rooftop score attack */
#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>

typedef uint8_t u8;
typedef int8_t i8;
typedef uint16_t u16;

/* 8x8 type, rooftop tiles and lettering. 8x16 actors start at 128. */
static const unsigned char tiles[] = {
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    60,60,102,102,102,102,126,126,102,102,102,102,102,102,0,0,
    124,124,102,102,102,102,124,124,102,102,102,102,124,124,0,0,
    62,62,96,96,96,96,96,96,96,96,96,96,62,62,0,0,
    124,124,102,102,102,102,102,102,102,102,102,102,124,124,0,0,
    126,126,96,96,96,96,124,124,96,96,96,96,126,126,0,0,
    126,126,96,96,96,96,124,124,96,96,96,96,96,96,0,0,
    62,62,96,96,96,96,126,126,102,102,102,102,62,62,0,0,
    102,102,102,102,102,102,126,126,102,102,102,102,102,102,0,0,
    60,60,24,24,24,24,24,24,24,24,24,24,60,60,0,0,
    30,30,12,12,12,12,12,12,12,12,108,108,56,56,0,0,
    102,102,102,102,108,108,120,120,108,108,102,102,102,102,0,0,
    96,96,96,96,96,96,96,96,96,96,96,96,126,126,0,0,
    66,66,102,102,126,126,90,90,90,90,66,66,66,66,0,0,
    98,98,98,98,114,114,90,90,78,78,70,70,70,70,0,0,
    60,60,102,102,102,102,102,102,102,102,102,102,60,60,0,0,
    124,124,102,102,102,102,124,124,96,96,96,96,96,96,0,0,
    60,60,102,102,102,102,102,102,126,126,108,108,62,62,0,0,
    124,124,102,102,102,102,124,124,108,108,102,102,102,102,0,0,
    62,62,96,96,96,96,60,60,6,6,6,6,124,124,0,0,
    126,126,24,24,24,24,24,24,24,24,24,24,24,24,0,0,
    102,102,102,102,102,102,102,102,102,102,102,102,60,60,0,0,
    102,102,102,102,102,102,102,102,102,102,60,60,24,24,0,0,
    66,66,66,66,90,90,90,90,126,126,102,102,66,66,0,0,
    102,102,102,102,60,60,24,24,60,60,102,102,102,102,0,0,
    102,102,102,102,102,102,60,60,24,24,24,24,24,24,0,0,
    126,126,6,6,12,12,24,24,48,48,96,96,126,126,0,0,
    60,60,102,102,102,102,102,102,102,102,102,102,60,60,0,0,
    24,24,56,56,24,24,24,24,24,24,24,24,60,60,0,0,
    60,60,102,102,6,6,12,12,24,24,48,48,126,126,0,0,
    124,124,6,6,6,6,60,60,6,6,6,6,124,124,0,0,
    12,12,28,28,60,60,108,108,126,126,12,12,12,12,0,0,
    126,126,96,96,96,96,124,124,6,6,6,6,124,124,0,0,
    60,60,96,96,96,96,124,124,102,102,102,102,60,60,0,0,
    126,126,6,6,12,12,24,24,48,48,48,48,48,48,0,0,
    60,60,102,102,102,102,60,60,102,102,102,102,60,60,0,0,
    60,60,102,102,102,102,62,62,6,6,6,6,60,60,0,0,
    24,24,24,24,24,24,24,24,24,24,0,0,24,24,0,0,
    6,6,6,6,12,12,24,24,48,48,96,96,96,96,0,0,
    0,0,24,24,24,24,126,126,24,24,24,24,0,0,0,0,
    0,0,0,0,0,0,126,126,0,0,0,0,0,0,0,0,
    0,102,96,255,64,255,0,255,0,126,0,60,0,24,0,0,
    102,0,153,0,129,0,129,0,66,0,36,0,24,0,0,0,
    0,0,0,0,32,0,0,0,0,0,0,2,0,0,0,0,
    0,0,16,0,0,16,84,56,0,16,16,0,0,0,0,0,
    30,30,18,18,18,18,118,118,238,238,0,68,0,0,0,0,
    0,0,0,0,0,0,255,0,0,0,0,0,0,0,0,0,
    24,24,60,60,98,126,66,126,0,60,0,24,0,0,0,0,
    24,0,36,0,66,0,66,0,36,0,24,0,0,0,0,0,
    0,60,56,126,0,255,0,153,0,153,0,126,0,42,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,128,128,0,0,0,0,0,0,0,0,0,128,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,11,11,116,127,8,119,128,247,0,
    0,0,4,4,0,128,128,88,216,34,250,1,251,4,243,8,
    0,0,0,0,0,0,0,0,0,0,0,128,128,96,224,16,
    0,0,0,0,0,0,0,0,8,8,0,0,0,0,0,0,
    0,1,0,2,0,12,0,16,0,32,0,64,0,128,0,0,
    64,0,32,0,24,0,4,3,3,0,1,0,0,0,0,0,
    0,0,0,0,0,0,0,128,128,80,208,40,248,22,238,0,
    0,0,16,16,0,0,0,0,0,0,0,0,0,16,8,32,
    247,0,247,0,247,8,231,16,195,32,1,192,0,0,0,0,
    225,16,128,96,0,128,0,0,0,0,0,0,0,0,0,0,
    244,4,240,8,56,2,58,1,59,0,59,4,51,8,33,16,
    0,0,0,9,5,16,3,32,1,192,128,0,134,6,166,38,
    0,0,76,76,72,72,0,0,0,0,0,0,12,12,76,76,
    0,0,200,200,196,196,0,0,0,0,0,0,76,76,204,204,
    238,1,238,1,238,0,238,16,206,32,134,64,2,128,0,0,
    4,192,3,128,0,0,0,0,24,24,0,0,0,0,0,0,
    76,76,0,0,0,0,0,0,76,76,72,72,0,0,0,0,
    76,76,12,12,0,0,0,0,0,0,68,68,76,76,0,0,
    128,160,0,0,17,17,19,19,0,0,128,128,128,128,19,19,
    128,0,0,0,0,0,38,38,38,38,0,0,0,0,0,0,
    0,0,0,0,0,0,76,76,76,76,0,0,0,0,0,0,
    0,0,0,0,0,0,204,204,140,140,0,0,0,0,0,0,
    68,68,76,76,0,0,0,0,0,0,76,76,72,72,0,0,
    136,136,152,152,0,0,0,0,0,0,152,152,144,144,0,0,
    255,255,64,255,255,0,175,0,0,0,0,0,0,0,0,0,
    0,0,0,0,1,1,1,1,1,1,1,1,1,0,1,0,
    127,127,127,127,255,224,255,224,224,224,224,224,255,255,0,255,
    227,227,227,227,227,0,227,0,0,0,0,0,0,0,0,0,
    255,255,255,255,255,60,255,60,60,60,60,60,124,120,4,120,
    193,193,193,193,199,7,199,7,7,7,7,7,15,15,0,15,
    254,254,254,254,255,135,255,135,135,135,135,135,143,15,128,15,
    15,15,15,15,143,143,143,143,143,143,143,143,159,31,128,31,
    252,252,252,252,255,15,255,15,15,15,15,15,255,248,7,248,
    24,24,24,24,30,30,30,30,31,31,31,31,63,51,12,51,
    6,6,6,6,30,30,30,30,254,254,254,254,254,204,50,204,
    15,15,15,15,63,60,63,60,60,60,60,60,124,120,4,120,
    252,252,252,252,252,0,252,0,0,0,0,0,0,0,0,0,
    120,120,120,120,120,120,120,120,120,120,120,120,255,255,0,255,
    120,120,120,120,120,120,120,120,120,120,120,120,248,240,8,240,
    255,255,255,255,255,15,255,15,15,15,15,15,31,30,1,30,
    241,241,241,241,241,1,241,1,1,1,1,1,3,3,0,3,
    128,128,128,128,225,225,225,225,255,255,255,255,255,60,195,60,
    99,99,99,99,227,227,227,227,227,227,227,227,231,199,32,199,
    255,255,255,255,255,192,255,192,192,192,192,192,254,254,0,254,
    192,192,192,192,192,0,192,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,7,0,7,7,0,7,0,
    252,3,255,3,0,7,0,7,1,254,1,254,254,0,254,0,
    0,192,192,192,64,128,64,128,128,0,128,0,0,0,0,0,
    0,120,120,120,8,240,8,240,0,240,0,240,240,0,240,0,
    0,15,15,15,1,30,1,30,24,7,24,7,7,0,7,0,
    0,15,15,15,1,30,1,30,6,248,6,248,248,0,248,0,
    1,30,31,30,2,60,2,60,0,60,0,60,60,0,60,0,
    128,120,248,120,64,60,64,60,0,60,0,60,60,0,60,0,
    0,51,51,51,19,96,19,96,0,96,0,96,96,0,96,0,
    0,204,204,204,196,24,196,24,0,24,0,24,24,0,24,0,
    0,120,120,120,8,240,8,240,192,63,192,63,63,0,63,0,
    0,0,0,0,0,1,0,1,0,241,0,241,241,0,241,0,
    15,240,255,240,16,225,16,225,0,225,0,225,225,0,225,0,
    0,240,240,240,16,224,16,224,0,227,0,227,227,0,227,0,
    0,30,30,30,2,60,2,60,0,255,0,255,255,0,255,0,
    0,3,3,3,1,6,1,6,0,198,0,198,198,0,198,0,
    0,60,60,60,60,1,60,1,0,1,0,1,1,0,1,0,
    0,199,199,199,64,143,64,143,0,143,0,143,143,0,143,0,
    126,128,254,128,128,0,128,0,0,255,0,255,255,0,255,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};
static const unsigned char actors[] = {
    0,0,0,0,0,0,1,0,3,1,7,3,7,3,6,3,
    14,7,12,7,24,7,62,31,32,31,31,0,0,0,0,0,
    60,0,102,60,90,36,195,60,248,255,192,255,1,254,103,152,
    99,156,0,255,128,127,126,129,0,255,255,0,58,28,28,0,
    0,0,0,0,0,0,128,0,64,128,32,192,160,64,160,64,
    16,224,16,224,152,96,4,248,4,248,248,0,0,0,0,0,
    8,8,32,32,0,0,1,8,3,1,7,3,7,3,6,3,
    14,7,12,7,24,7,63,31,32,31,31,0,0,0,0,0,
    60,0,118,60,90,36,195,60,252,255,192,255,0,255,224,31,
    14,241,31,224,31,224,255,255,0,255,255,0,58,28,28,0,
    16,16,4,4,0,0,128,16,64,128,32,192,32,192,224,0,
    16,224,16,224,24,224,252,248,4,248,248,0,0,0,0,0,
    0,0,1,0,3,1,31,3,63,31,121,62,112,63,224,127,
    192,127,192,127,64,63,32,31,30,1,1,0,0,0,0,0,
    126,0,255,126,255,255,192,255,0,255,129,126,195,60,195,60,
    0,255,0,255,219,60,60,195,0,255,255,0,0,0,0,0,
    0,0,128,0,192,128,248,192,124,248,158,120,14,252,3,254,
    1,254,1,254,2,252,4,248,120,128,128,0,0,0,0,0,
    0,0,1,0,3,1,31,3,63,31,120,63,112,63,224,127,
    192,127,192,127,64,63,32,31,30,1,1,0,0,0,0,0,
    126,0,255,126,255,255,192,255,0,255,129,126,129,126,0,255,
    60,195,126,129,126,129,60,195,0,255,255,0,60,60,24,24,
    0,0,128,0,192,128,248,192,124,248,30,248,14,252,3,254,
    1,254,1,254,2,252,4,248,120,128,128,0,0,0,0,0,
    24,24,0,16,0,36,0,4,60,0,126,60,253,126,249,126,
    193,126,66,60,60,0,0,0,0,0,0,0,0,0,0,0,
    0,66,0,36,24,0,189,24,231,60,66,60,36,24,102,24,
    219,0,24,0,0,0,0,0,0,0,0,0,0,0,0,0,
    28,28,48,56,96,112,64,96,192,255,254,255,12,14,24,28,
    48,56,96,112,124,127,12,14,24,28,48,56,48,56,24,24,
    0,0,16,16,16,16,16,82,56,56,126,255,56,56,16,84,
    16,16,16,16,0,0,0,0,0,0,0,0,0,0,0,0,
    3,0,3,1,7,3,3,1,31,3,62,31,120,63,240,127,
    224,127,192,127,192,127,64,63,32,31,31,0,0,0,0,0,
    3,0,143,3,255,143,252,255,128,255,120,135,127,184,63,222,
    31,224,0,255,14,241,7,249,3,252,129,126,120,7,7,0,
    255,0,255,255,255,255,0,255,0,255,0,255,0,255,195,60,
    195,60,0,255,0,255,255,0,255,129,255,0,0,255,255,0,
    192,0,241,192,255,241,63,255,3,255,30,225,254,29,252,123,
    248,7,0,255,112,143,224,159,192,63,131,124,60,192,192,0,
    192,0,192,128,192,128,128,0,240,0,248,240,60,248,30,252,
    14,252,2,252,2,252,4,248,8,240,240,0,0,0,0,0,
    0,195,0,102,0,60,24,24,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    24,24,48,60,32,60,0,24,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,1,0,7,2,14,6,30,12,60,28,60,28,124,
    0,0,0,128,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    60,124,60,124,60,124,60,124,62,126,62,126,63,127,31,127,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,128,128,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    31,63,15,63,7,31,3,15,0,7,0,1,0,0,0,0,
    192,192,240,240,255,255,255,255,254,255,0,255,0,0,0,0,
    0,0,0,24,192,240,128,224,0,192,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,1,1,1,1,15,15,0,0,
    3,3,1,1,0,7,3,3,6,7,6,7,12,14,48,56,
    48,56,96,112,96,112,192,224,128,192,128,192,240,240,192,224,
    0,128,128,192,0,192,0,128,0,0,0,0,0,0,0,0
};

#define NIGHT RGB(3,3,9)
#define ICE RGB(30,31,30)
#define SUN RGB(31,22,5)
#define HOT RGB(31,7,10)
#define AQUA RGB(7,28,29)
static const palette_color_t backgrounds[] = {
 NIGHT,RGB(11,10,20),RGB(18,14,28),ICE,
 NIGHT,RGB(13,6,7),RGB(29,8,11),RGB(31,24,19),
 NIGHT,RGB(10,7,16),RGB(15,10,21),RGB(25,15,11),
 NIGHT,RGB(20,7,4),SUN,RGB(31,30,17),
 NIGHT,RGB(6,11,20),AQUA,RGB(17,31,30),
 NIGHT,RGB(12,5,12),HOT,RGB(31,16,16),
 NIGHT,RGB(7,6,15),RGB(17,13,27),RGB(24,20,31),
 NIGHT,RGB(7,7,14),RGB(14,10,21),SUN
};
static const palette_color_t sprites[] = {
 NIGHT,RGB(12,5,5),SUN,RGB(31,31,22),
 NIGHT,RGB(4,2,11),RGB(18,14,30),RGB(28,26,31),
 NIGHT,RGB(4,5,13),RGB(10,24,31),ICE,
 NIGHT,RGB(31,10,9),RGB(17,2,8),RGB(31,31,22),
 NIGHT,RGB(10,3,10),RGB(30,8,16),RGB(31,23,16),
 NIGHT,RGB(9,4,13),AQUA,ICE,
 NIGHT,RGB(31,9,2),SUN,ICE,
 NIGHT,RGB(12,4,11),RGB(27,15,29),RGB(31,31,26)
};

#define INTRO 0
#define PLAY 1
#define WIN 2
#define LOST 3
#define PAUSED 4
#define BELL 97
#define DROPS 8
static u8 state, wave, life, charge, clockLeft, subtick, anim, keys, tap;
static u8 player, nextSprite, lastSprite, inv, tune, note, cue, hold;
static u8 strike, origin, width, hits, windup, target, turn, gap, hp;
static i8 speed;
static u8 cloud[3], alive[3], dx[DROPS], dy[DROPS], thorn[DROPS];
static u8 sparks[3], sx[3];
static u16 score, best;
static const i8 sway[] = {0,2,4,5,6,6,5,4,2,0,-2,-4,-5,-6,-6,-5,-4,-2};
static const u16 melody[] = {1312,1481,1605,1677,1754,1820,1862,1900,1936,1950};
static u8 phase;
static void chime(u8 n) {
    u16 pitch = melody[n];
    NR21_REG=0x80;
    NR22_REG=0x92;
    NR23_REG=(u8)pitch;
    NR24_REG=0x80|(u8)(pitch>>8);
}
static void noise(u8 pitch) {
    NR41_REG=0;
    NR42_REG=0xa2;
    NR43_REG=pitch;
    NR44_REG=0x80;
}
static void song(u8 n) {
    note=0; tune=n;
}
static void music(void) {
    if (!tune || (anim&7)) return;
    if (tune==1) chime(note+2);
    else chime(6-note);
    if (++note==6) tune=0;
}

static u8 glyph(char c) {
    if (c>='A') return c-'A'+1;
    if (c>='0') return c-'0'+27;
    if (c=='!') return 37;
    if (c=='/') return 38;
    if (c=='+') return 39;
    if (c=='-') return 40;
    return 0;
}
static u8 row[20], colors[20];
static void line(u8 y, u8 color, const char *str) {
    u8 n=0,i;
    while (str[n]) n++;
    for (i=0;i<20;i++) { row[i]=0; colors[i]=color; }
    i=(20-n)>>1;
    while (*str) row[i++]=glyph(*str++);
    VBK_REG=1; set_bkg_tiles(0,y,20,1,colors);
    VBK_REG=0; set_bkg_tiles(0,y,20,1,row);
}
static void tile(u8 x,u8 y,u8 t,u8 p) {
    VBK_REG=1; set_bkg_tile_xy(x,y,p);
    VBK_REG=0; set_bkg_tile_xy(x,y,t);
}
static void number(u8 x,u8 y,u16 n) {
    u8 i=5;
    while(i) { row[--i]=27+n%10; n/=10; }
    set_bkg_tiles(x,y,5,1,row);
}
static void scene(void) {
    u8 x,y,t,p;
    line(31,0,"");
    for(y=0;y<18;y++) {
        for(x=0;x<20;x++) {
            t=0;p=0;
            if(y<10) {
                if ((u8)(x*29+y*71)<42) t=43;
                if ((x*7+y*11)%53==3) t=44;
            } else if (y<14) { t=50+(y-10)*8+(x&7);p=2; }
            else if (y==14) {t=82;p=6;}
            row[x]=t;colors[x]=p;
        }
        VBK_REG=1;set_bkg_tiles(0,y,20,1,colors);
        VBK_REG=0;set_bkg_tiles(0,y,20,1,row);
    }
}
static void moon(void) {
    u8 i;
    for(i=0;i<9;i++)tile(2+i%3,6+i/3,174+i,6);
}
static void title(void) {
    u8 i;
    if(state==INTRO) DISPLAY_OFF;
    state=INTRO;
    scene();
    for(i=0;i<40;i++) tile(i%20,i/20,83+i,3);
    line(3,4,"CLEAR THREE WAVES");
    line(7,0,"A CATCH   B ZAP");
    line(8,7,"2 FAN   3 CRACK!");
    line(9,6,"D-PAD TO ROLL");
    line(15,4,"PRESS START");
    line(16,6,"BEST      ");
    number(10,16,best);
    DISPLAY_ON;
    song(1);
}
static void hearts(void) {
    u8 i;
    for(i=0;i<3;i++) tile(7+i,0,i<life?41:42,1);
}
static void timer(void) {
    u8 p=clockLeft<=5?5:4;
    tile(17,0,27+clockLeft/10,p);
    tile(18,0,27+clockLeft%10,p);
}
static void meter(void) {
    u8 i;
    for(i=0;i<2;i++) tile(i+9,15,i<charge?47:48,4);
    if(charge==2) line(16,7,"FULL! B FOR FAN");
    else if(charge) line(16,4,"B ZAP   2 FOR FAN");
    else if(wave==1) line(16,6,"2 FAN   3 CRACK!");
    else {line(16,5,"DODGE SPIKES");tile(2,16,49,5);}
}
static void message(u8 p,const char *s) {
    line(16,p,s);cue=36;
}
static void bosses(void) {
    u8 i;
    for(i=0;i<5;i++) tile(7+i,1,i<hp?47:48,5);
}
static void stage(void) {
    u8 i;
    wave++;
    for(i=0;i<DROPS;i++) dy[i]=0;
    alive[0]=wave!=3;
    alive[1]=wave!=2;
    alive[2]=wave!=3;
    hp=5;
    gap=wave==1?50:wave==2?54:47;
    windup=28;
    target=1;turn=0;phase=0;
    tile(12,0,wave+27,7);
    if(wave==3) bosses();
    meter();
    if(wave==3) message(5,"THUNDERHEAD!");
    else if(wave==2) message(5,"DODGE SPIKES!");
    else message(4,"HOLD A FOR HAIL");
    chime(wave+2);
}
static void begin(void) {
    state=PLAY;
    anim=0;
    score=wave=charge=inv=strike=hold=tune=0;
    speed=0; player=80; life=3;
    sparks[0]=sparks[1]=sparks[2]=0;
    clockLeft=22;subtick=60;
    scene();
    moon();
    line(0,0,"");
    tile(13,0,38,6);tile(14,0,30,6);
    number(1,0,score);
    hearts();timer();
    line(15,0,"A CATCH      B ZAP");
    stage();
}
static void finish(u8 win) {
    state=win?WIN:LOST;
    if(win) score+=life*200+clockLeft*50;
    if(score>best) best=score;
    line(1,0,"");
    line(2,0,"");
    line(3,win?7:5,win?"SKY CLEAR!":life?"TIME UP":"BELL BROKEN");
    line(4,6,win?"TIME + LIFE BONUS":"");
    line(5,0,"SCORE      ");
    number(10,5,score);
    line(6,4,"BEST       ");
    number(10,6,best);
    line(7,0,"");
    line(8,7,"A RETRY");
    line(9,6,"SELECT TITLE");
    line(15,7,win?"STORM SILENCED":"TRY AGAIN!");
    line(16,4,win?"":"2 FAN   3 CRACK!");
    number(1,0,score); song(win?1:2);
}

static u8 distance(u8 x,u8 y) {
    return x>y?x-y:y-x;
}
static void moveClouds(void) {
    i8 d=sway[phase];
    cloud[0]=(wave==2?44:30)+d;
    cloud[1]=80+(wave==3?d*6:d);
    cloud[2]=(wave==2?116:130)-d;
}
static void roll(void) {
    if(keys & J_LEFT) {if(speed>-6) speed-=2;}
    else if(keys & J_RIGHT) {if(speed<6) speed+=2;}
    else if(speed>0) speed-=2;
    else if(speed<0) speed+=2;
    /* A raised bell trades travel speed for a wider catch. */
    if(keys&J_A)player+=speed/3;
    else player+=speed/2;
    if(player<12) player=12;
    if(player>148) player=148;
}
static void crack(u8 overload) {
    if(inv) return;
    charge=0;inv=48;life--;
    noise(0x55);
    hearts();meter();
    message(5,overload?"OVERLOAD!":"CRACK!");
}
static void drop(u8 x,u8 bad) {
    u8 i;
    for(i=0;i<DROPS;i++) {
        if(dy[i]) continue;
        dx[i]=x;dy[i]=38;thorn[i]=bad;break;
    }
}
static void weather(void) {
    u8 i;
    if(--windup) return;
    if(wave==1) {
        drop(cloud[target],0);
        for(i=0;i<3;i++) {
            if(!target) target=2; else target--;
            if(alive[target])break;
        }
    } else if(wave==2) {
        if(alive[0]) drop(cloud[0],alive[2] && (turn&1));
        if(alive[2]) drop(cloud[2],alive[0] && !(turn&1));
    } else {
        drop(cloud[1]-34,target==0);
        drop(cloud[1],target==1);
        drop(cloud[1]+34,target==2);
        target=target==0?2:target-1;
    }
    noise(0x12);
    windup=gap;
    turn++;
}
static void falling(void) {
    u8 i,d;
    for(i=0;i<DROPS;i++) {
        if(!dy[i]) continue;
        dy[i]+=dy[i]<52?1:2;
        if(dy[i]>=114) dy[i]=0;
        if(inv || dy[i]<95)continue;
        d=distance(player,dx[i]);
        if(!thorn[i] && (keys&J_A) && d<=15) {
            dy[i]=0;
            if(charge==2) crack(1);
            else {
                score+=10;
                number(1,0,score);
                charge++;cue=0;meter();chime(charge==1?4:7);
            }
        } else if(d<=10) {
            dy[i]=0;
            if(!thorn[i] && charge==2) {
                message(4,"DEFLECT!");chime(2);
            } else crack(0);
        }
    }
}
static void ring(void) {
    u8 i;
    if(!charge) {chime(0);return;}
    origin=player; width=charge; charge=0;
    strike=12;hits=0;
    noise(0x34);chime(9);
    for(i=0;i<3;i++) {
        if(!alive[i] || distance(origin,cloud[i])>(width==1?(wave==3?26:18):56)) continue;
        hits++;
        sx[i]=cloud[i];sparks[i]=14;
        if(wave==3) {
            u8 damage=width==1?1:3;
            hp=hp>damage?hp-damage:0;
            bosses();
            if(hp)continue;
        }
        alive[i]=0;
    }
    if(wave==1 && !alive[target]) {
        for(i=0;i<3;i++) if(alive[i]) {target=i;break;}
    }
    meter();
    if(hits) {
        score+=width==2?350:100;
        if(hits>1)score+=(hits-1)*200;
        number(1,0,score);
        if(hits>1) message(7,"CHAIN STRIKE!");
        else if(width==2) message(7,"FORK STRIKE!");
        else message(4,"ZAP!");
    } else message(6,"MISSED!");
    if(!alive[0]&&!alive[1]&&!alive[2]) {
        hold=32;
        for(i=0;i<DROPS;i++)dy[i]=0;
    }
}
static void game(void) {
    if(strike)strike--;
    if(inv)inv--;
    if(cue && !--cue) meter();
    if(hold) {
        if(!--hold) {
            if(wave==3)finish(1);
            else {stage();moveClouds();}
        }
        return;
    }
    if(!--subtick) {subtick=60;clockLeft--;timer();}
    if((anim&3)==0 && ++phase==18)phase=0;
    moveClouds();
    roll();
    weather();
    falling();
    if(!life||!clockLeft) {finish(0);return;}
    if(tap&J_B)ring();
}
/* Sprite origins are screen pixels at top left. */
static void obj(u8 x,u8 y,u8 t,u8 p) {
    u8 k=nextSprite++;
    set_sprite_tile(k,t);
    set_sprite_prop(k,p);
    move_sprite(k,x+8,y+20);
}
static void wide(u8 x,u8 y,u8 t,u8 p) {
    obj(x-12,y,t,p);
    obj(x-4,y,t+2,p);
    obj(x+4,y,t+4,p);
}
static void bell(u8 x,u8 y,u8 open) {
    wide(x,y,open?134:128,inv&&(anim&4)?4:charge==2?6:0);
    if(charge) {
        obj(x-10,y-6,172,5);
        if(charge==2)obj(x+2,y-6,172,6);
    }
}
static void beam(void) {
    u8 i,j;
    u8 p=(strike&2)?6:5;
    if(!strike)return;
    for(i=0;i<4;i++) {
        j=i*12;
        obj(origin-4,88-i*16,156,p);
        if(width==1)continue;
        if(origin+10>j) {
            obj(origin-j-16,88-i*16,186,p|S_FLIPX);
            obj(origin-j-8,88-i*16,184,p|S_FLIPX);
        }
        if(origin+j<160) {
            obj(origin+j,88-i*16,184,p);
            obj(origin+j+8,88-i*16,186,p);
        }
    }
}
static void paint(void) {
    u8 i,x,y,p,about,bad;
    nextSprite=0;
    if(state==INTRO) {
        wide(33,39+((anim>>3)&1),140,1);
        wide(80,39-((anim>>3)&1),146,4);
        wide(127,39+((anim>>3)&1),140,1);
        bell(80,BELL-((anim>>4)&1),anim&16);
        obj(22,117,158,anim&16?6:5);
        obj(130,117,158,anim&16?6:5);
    } else if(state==PLAY||state==PAUSED) {
        if(!inv||anim&2) {
            bell(player,BELL+(speed!=0 && anim&4),keys&J_A);
            if(speed && (anim&4)) obj(speed<0?player+9:player-17,102,158,0);
        }
        for(i=0;i<3;i++) {
            x=cloud[i];y=23+(((anim>>3)+i)&1);
            if(alive[i]) {
                about=windup<18 && (wave!=1||i==target);
                bad=wave==2 && alive[0] && alive[2] && (i==0?(turn&1):!(turn&1));
                p=about?(bad?4:2):1;
                if(wave==3) {
                    u8 t=6;
                    p=sparks[i]?6:about?7:4;
                    while(t<16) {
                        obj(x-20+(t-6)*4,y,154+t,p);
                        t+=2;
                    }
                    if(about) obj(x-4+(target-1)*34,39,170,4);
                } else {
                    wide(x,y,about?146:140,p);
                    if(about)obj(x-4,39,bad?154:170,bad?3:5);
                }
            }
            if(sparks[i]) {
                sparks[i]--;
                x=sx[i];p=sparks[i]&2?5:6;
                obj(x-21+sparks[i],y-4,158,p);
                obj(x+13-sparks[i],y+3,158,p);
            }
        }
        for(i=0;i<DROPS;i++) {
            if(dy[i]) obj(dx[i]-4,dy[i]-6,thorn[i]?154:152,thorn[i]?3:2);
        }
        beam();
    } else {
        wide(80,BELL-((anim>>3)&1),128,state==WIN?0:7);
        if(state==WIN) {
            obj(50,94+(anim&7),158,6);obj(102,101-(anim&7),158,5);
        }
    }
    for(i=nextSprite;i<lastSprite;i++)hide_sprite(i);
    lastSprite=nextSprite;
}
void main(void) {
    u8 now;
    DISPLAY_OFF;
    SPRITES_8x16;
    set_bkg_data(0,123,tiles);
    set_sprite_data(128,60,actors);
    SCY_REG=252;
    set_bkg_palette(0,8,backgrounds);
    set_sprite_palette(0,8,sprites);
    NR52_REG=0x80;NR50_REG=0x77;NR51_REG=0xff;
    SHOW_BKG; SHOW_SPRITES;
    title();
    while(1) {
        vsync();
        now=joypad();tap=now&~keys;keys=now;
        anim++;
        if(state==INTRO) {
            if(tap&(J_START|J_A)) {begin();moveClouds();}
        } else if(state==WIN||state==LOST) {
            if(tap&J_SELECT) {inv=charge=0;title();}
            else if(tap&(J_START|J_A)) {begin();moveClouds();}
        } else if(tap&J_START) {
            if(state==PAUSED) {state=PLAY;cue=0;meter();}
            else {state=PAUSED;line(16,7,"PAUSED  /  START");}
        } else if(state==PLAY)game();
        paint();
        music();
    }
}
