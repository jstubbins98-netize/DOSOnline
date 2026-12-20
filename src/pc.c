/* PC/AT real-mode services. No DOS extender, resident driver or C runtime. */
#include "pc.h"
#include "sound.h"
void *memset(void *p,int v,unsigned n) {
    byte *d=p; while(n--) *d++=v; return p;
}
void *memcpy(void *p,const void *q,unsigned n) {
    byte *d=p; const byte *s=q; while(n--) *d++=*s++; return p;
}
void *memmove(void *p,const void *q,unsigned n) {
    byte *d=p; const byte *s=q;
    if ((unsigned)d<(unsigned)s) return memcpy(p,q,n);
    while(n) { --n; d[n]=s[n]; } return p;
}
unsigned strlen(const char *s) { unsigned n=0; while(s[n]) ++n; return n; }
static byte in(word port) {
    byte v; asm volatile("inb %%dx,%%al":"=a"(v):"d"(port)); return v;
}
static void out(word port,byte v) {
    asm volatile("outb %%al,%%dx"::"a"(v),"d"(port));
}
/* Read the BIOS clock without consuming DOS's midnight flag. */
unsigned ticks(void) {
    unsigned value;
    asm volatile("pushw %%es; movw $0x40,%%ax; movw %%ax,%%es; movl %%es:0x6c,%%eax; popw %%es":"=a"(value));
    return value;
}
unsigned elapsed(unsigned start) {
    unsigned now=ticks(); return now>=start ? now-start : now+0x1800b0-start;
}
int key(void) {
    word ax;
    asm volatile("movb $1,%%ah; int $0x16; jnz 1f; xorw %%ax,%%ax; jmp 2f; 1: xorw %%ax,%%ax; int $0x16; 2:":"=a"(ax)::"cc","memory");
    return (byte)ax ? (byte)ax : ax ? 256+(ax>>8) : 0;
}
void mode3(void) {
    asm volatile("int $0x10"::"a"(3):"cc","memory","ebx","ecx","edx");
}
void video(int row,int col,byte ch,byte color) {
    word pos=(row*80+col)*2, v=ch|(color<<8);
    asm volatile("pushw %%es; movw $0xb800,%%ax; movw %%ax,%%es; movw %0,%%es:(%%di); popw %%es"::"r"(v),"D"(pos):"eax","memory");
}
void cursor(int row,int col,int show) {
    word pos=show ? row*80+col : 0x3fff;
    out(0x3d4,14); out(0x3d5,pos>>8); out(0x3d4,15); out(0x3d5,pos);
}
static word base;
static byte lcr,ier,mcr,lo,hi;
void serial_close(void) {
    unsigned t;
    if(!base) return;
    t=ticks(); while(!(in(base+5)&64) && elapsed(t)<10) {}
    out(base+3,0x83); out(base,lo); out(base+1,hi);
    out(base+3,lcr&127); out(base+4,mcr); out(base+1,ier); out(base+3,lcr);
    base=0;
}
int serial_open(int port,unsigned baud) {
    static const word ports[]={0x3f8,0x2f8,0x3e8,0x2e8};
    word next=ports[port], divisor=115200/baud;
    byte status=in(next+5);
    if(status==255 || !status) return 0;
    serial_close(); base=next;
    lcr=in(base+3); mcr=in(base+4);
    out(base+3,3); ier=in(base+1); out(base+1,0);
    out(base+3,0x83); lo=in(base); hi=in(base+1);
    out(base,divisor); out(base+1,divisor>>8);
    out(base+3,3); out(base+4,3); /* 8-N-1, DTR and RTS */
    return 1;
}
int serial_read(void) { return base && (in(base+5)&1) ? in(base) : -1; }
void serial_write(const byte *data,unsigned n) {
    if (!base) return;
    while(n--) {
        unsigned t=ticks();
        while(!(in(base+5)&32)) if(elapsed(t)>9) return;
        out(base,*data++);
    }
}
/* PIT channel 2. Advance notes while polling the serial port. */
static const word notes[][4]={{523,659,784,0},{1568,1175,0},{440,660,0},{660,330,0},{165,165,0},{880,0}};
static byte enabled,playing,cue,index_note;
static unsigned since;
static void silence(void) { out(0x61,in(0x61)&0xfc); playing=0; }
void sound_enable(byte on) { enabled=on; if(!on) silence(); }
static void note(void) {
    word hz=notes[cue][index_note++],divisor;
    if(!hz) { silence(); return; }
    divisor=1193182u/hz;
    out(0x43,0xb6); out(0x42,divisor); out(0x42,divisor>>8);
    out(0x61,in(0x61)|3); since=ticks(); playing=1;
}
void sound_play(byte id) { if(enabled) { cue=id; index_note=0; note(); } }
void sound_poll(void) { if(playing && elapsed(since)>=(cue==TICK?1:2)) note(); }
