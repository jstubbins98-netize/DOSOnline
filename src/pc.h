#ifndef DOS_PC_H
#define DOS_PC_H
typedef unsigned char byte;
typedef unsigned short word;
void *memset(void *,int,unsigned);
void *memmove(void *,const void *,unsigned);
void *memcpy(void *,const void *,unsigned);
unsigned strlen(const char *);
unsigned ticks(void);
unsigned elapsed(unsigned start);
int key(void);
void mode3(void);
void video(int row,int col,byte ch,byte color);
void cursor(int row,int col,int show);
int serial_open(int port,unsigned baud);
void serial_close(void);
int serial_read(void);
void serial_write(const byte *data,unsigned n);
void sound_poll(void);
#endif
