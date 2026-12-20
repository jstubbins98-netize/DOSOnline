/* DOSonline! - CommodoreOnline! adapted for real-mode DOS. */
#include "pc.h"
#include "term.h"
#include "sound.h"
#include "internet.h"
#include "wifi.h"

enum { CH_STOP=27, CH_ENTER=13, CH_DEL=8, CH_F1=315, CH_F2, CH_F3, CH_F4,
       CH_F5, CH_F6, CH_F7, CH_F8, CH_CURS_UP=328, CH_CURS_DOWN=336,
       CH_CURS_LEFT=331, CH_CURS_RIGHT=333 };
static Term term;
static InternetDial dial = {{0},{2,'2','3'},{4,'A','T','D','T'}};
static unsigned char cmd[256], phone[36], setup[66];
static const unsigned rates[]={300,1200,2400,4800,9600,19200};
static const char *const speeds[]={"300","1200","2400","4800","9600","19200"};
static const char *const ports[]={"COM1","COM2","COM3","COM4"};
static byte port,rate=2,echo,ready,testing,in_menu,audio=1;
static WifiReply reply;
static unsigned started;
static void text(int row,int col,const char *s,byte color)
{
    while (*s && col<80) video(row,col++,*s++,color);
}
static void fill(int row,int col,int len,byte color)
{
    while(len--) video(row,col++,' ',color);
}
static void line(const char *s)
{
    fill(24,0,80,0x1f); text(24,1,s,0x1f);
}
static void status(void)
{
    if (!ready) { line("Port unavailable. Press F5 to choose a different COM port."); return; }
    line(ports[port]); text(24,7,speeds[rate],0x1e);
    text(24,14,"8-N-1   F1 BBS  F2 Phone  F3 Test  F4 Hang  F5 Setup  F7 Help",0x1f);
}
static void send_text(const char *s)
{
    serial_write((const unsigned char*)s,strlen(s));
}
static void answer(void *ctx, const unsigned char *data, short n)
{
    (void)ctx;
    serial_write(data,(unsigned char)n);
}
static void draw(void)
{
    int r,c;
    if (term.scrolled) term_mark_all_dirty(&term);
    for(r=0;r<24;r++) {
        if(!term.dirty[r]) continue;
        int first=term.dirty[r]==1 ? 0 : term.dirty[r]-2;
        int end=term.dirty[r]==1 ? 80 : first+1;
        for(c=first;c<end;c++) {
            byte a=term.at[r][c];
            if(a&ATTR_INVERSE) a=((a&7)<<4)|((a>>4)&7)|(a&8);
            video(r,c,term.ch[r][c],a);
        }
        term.dirty[r]=0;
    }
    cursor(term.row,term.col,term.cursorVisible);
}
static void receive(void)
{
    int c, count=0;
    int result;
    sound_poll();
    while (count<64 && (c=serial_read())>=0) {
        ++count;
        term_putc(&term,c);
        if (testing && (result=wifi_reply(&reply,c))!=0) {
            testing=0;
            sound_play(result>0 ? DING : ALERT_TONE);
            line(result>0 ? "Modem OK - F7 Help" : "Modem ERROR - check settings");
        }
    }
    if (term.bells) { sound_play(DING); term.bells=0; }
    if (count && !in_menu) draw();
    if (testing && elapsed(started)>=55) {
        testing=0;
        sound_play(ALERT_TONE);
        line("No OK - check modem and speed");
    }
}
static int wait_key(void)
{
    int c;
    do { receive(); c=key(); } while (!c);
    return c;
}
static int edit(const char *label,byte *s,int max)
{
    int i,k,n=s[0],x=1+strlen(label),width=79-x;
    byte buf[128];
    memcpy(buf+1,s+1,n);
    for (;;) {
        line(label);
        for(i=0;i<n && i<width;i++) video(24,x+i,buf[1+i+(n>width?n-width:0)],0x1e);
        video(24,x+i,'_',0x1e);
        k=wait_key();
        if(k==CH_STOP) return 0;
        if(k==CH_ENTER) { buf[0]=n; memcpy(s,buf,n+1); return 1; }
        if(k==CH_DEL && n) --n;
        else if(k==21) n=0; /* Ctrl-U */
        else if(k>=32 && k<=126 && n<max) buf[++n]=k;
    }
}
static void internet(void)
{
    const char *err;
    if (!edit("Host: ",dial.host,127) || !edit("Port: ",dial.port,5) ||
        !edit("Dial prefix: ",dial.prefix,31)) return;
    err=internet_command(&dial,cmd);
    if (err) { sound_play(ALERT_TONE); line(err); wait_key(); return; }
    if (ready) sound_play(DIAL_TONE);
    serial_write(cmd+1,cmd[0]);
}
enum { PORT, BAUD, ECHO, FEED, AUDIO, WIFI, APPLY, CANCEL, ITEM_COUNT };
static const char *const labels[]={"Serial port","Baud rate","Local echo","Automatic line feed",
    "Sound effects","Wi-Fi modem setup...","Apply changes","Cancel"};
static const char *const hints[]={"Choose an unused standard serial port. Hang up first.",
    "Match the modem speed. The connection uses 8 data bits, no parity, 1 stop bit.",
    "Show your typing when the host does not echo it.","Move down after each carriage return.",
    "Play PC speaker sounds and terminal bells.","Send a setup command in modem command mode. Turn local echo off first.",
    "Use these settings for this session.","Keep the previous settings."};
static void menu_item(int i,const byte *v,int selected)
{
    int row=5+i*2;
    byte color=selected ? 0x30 : 0x1f;
    fill(row,12,56,color);
    text(row,14,selected ? ">" : " ",color);
    text(row,17,labels[i],color);
    if(i<WIFI) text(row,55,i==PORT ? ports[v[i]] : i==BAUD ? speeds[v[i]] : v[i]?"On":"Off",color);
}
static void settings(void)
{
    byte values[WIFI];
    int i,k,old,selected=PORT;
    values[PORT]=port;
    values[BAUD]=rate; values[ECHO]=echo; values[FEED]=term.autoLF;
    values[AUDIO]=audio;
    sound_play(TICK);
    in_menu=1;
    cursor(0,0,0);
    for(i=0;i<24;i++) fill(i,0,80,0x17);
    text(1,12,"DOSonline!                            SETTINGS   / 8-N-1",0x1e);
    text(3,12,"--------------------------------------------------------",0x1b);
    text(22,8,"Up/Down: Move    Left/Right: Change    Enter: Select    Esc: Cancel",0x1f);
    for (i=0;i<ITEM_COUNT;++i) menu_item(i,values,i==selected);
    line(hints[selected]);
    for (;;) {
        k=wait_key(); old=selected;
        if (k==CH_STOP) break;
        if (k==CH_CURS_DOWN) selected=(selected+1)%ITEM_COUNT;
        else if (k==CH_CURS_UP) selected=selected?selected-1:CANCEL;
        else if (selected<WIFI && (k==CH_CURS_LEFT || k==CH_CURS_RIGHT || k==CH_ENTER))
        {
            int count=selected==PORT ? 4 : selected==BAUD ? 6 : 2;
            values[selected]=(values[selected]+(k==CH_CURS_LEFT?count-1:1))%count;
        }
        else if (k==CH_ENTER) {
            if (selected==CANCEL) break;
            if (selected==WIFI) {
                if (values[ECHO]) { line("Turn local echo off first."); continue; }
                if (values[PORT]!=port || values[BAUD]!=rate || values[ECHO]!=echo || values[FEED]!=term.autoLF || values[AUDIO]!=audio || !ready) {
                    line("Apply changes first, then reopen F5."); continue;
                }
                memcpy(setup+1,"AT+CONFIG",9); setup[0]=9;
                if (edit("Setup: ",setup,63)) {
                    if (!wifi_prepare(setup)) { line("Use one AT command. Enter to retry."); continue; }
                    serial_write(setup+1,setup[0]);
                    break;
                }
            } else if (selected==APPLY) {
                if (!ready || values[PORT]!=port || values[BAUD]!=rate) {
                    ready=serial_open(values[PORT],rates[values[BAUD]]);
                    if (!ready) {
                        ready=serial_open(port,rates[rate]);
                        line("Port error. Retry or cancel."); continue;
                    }
                }
                audio=values[AUDIO]; sound_enable(audio); sound_play(DING);
                port=values[PORT]; rate=values[BAUD]; echo=values[ECHO]; term.autoLF=values[FEED];
                break;
            }
        } else continue;
        if (old!=selected) menu_item(old,values,0);
        menu_item(selected,values,1);
        line(hints[selected]);
    }
    /* The terminal kept receiving while the menu owned screen RAM. */
    in_menu=0;
    term_mark_all_dirty(&term);
    draw();
}
static void pause_link(void)
{
    unsigned t=ticks();
    while (elapsed(t)<28) receive();
}
static void keyboard(int k)
{
    byte c=k;
    byte arrow[]={27,term.appCursorKeys?'O':'[',0};
    if(k==CH_CURS_UP || k==CH_CURS_DOWN || k==CH_CURS_RIGHT || k==CH_CURS_LEFT) {
        arrow[2]=k==CH_CURS_UP?'A':k==CH_CURS_DOWN?'B':k==CH_CURS_RIGHT?'C':'D';
        serial_write(arrow,3); return;
    }
    if(k==339) c=127;
    else if(k>255) return;
    serial_write(&c,1);
    if(echo) { term_putc(&term,c); draw(); }
}
int main(void)
{
    int k;
    mode3();
    term_init(&term,answer,0,0);
    term_puts(&term,"\033[1;37;44m  DOSonline!  1.0                                      MS-DOS 6.22  /  80 x 24  \033[0m\r\n\r\n"
        "   \033[1;36mStartup defaults\033[0m   COM1   2400 baud   8-N-1\r\n\r\n"
        "   \033[1;33mF1\033[0m  Internet BBS               \033[1;33mF2\033[0m  Telephone\r\n"
        "   \033[1;33mF3\033[0m  Test modem                 \033[1;33mF4\033[0m  Hang up\r\n"
        "   \033[1;33mF5\033[0m  Settings / Wi-Fi           \033[1;33mF6\033[0m  Clear screen\r\n"
        "   \033[1;33mF7\033[0m  Key guide                  \033[1;33mF8\033[0m  Quit to DOS\r\n\r\n"
        "   Press F5 to match the modem, then F3 to test the connection.\r\n"
        "   Type directly to the modem or connected BBS.\r\n\r\n");
    ready=serial_open(port,rates[rate]); draw(); status();
    sound_enable(audio); sound_play(START_CHIME);
    for (;;) {
        k=wait_key();
        if (k<CH_F1 || k>CH_F8) { keyboard(k); continue; }
        testing=0;
        if (!ready && k<=CH_F4) { status(); continue; }
        if (k==CH_F1) internet();
        if (k==CH_F2 && edit("Phone: ",phone,34) && phone[0]) {
            if (ready) sound_play(DIAL_TONE);
            send_text("ATDT"); serial_write(phone+1,phone[0]); send_text("\r");
        }
        if (k==CH_F3) {
            reply.n=0; testing=1; started=ticks(); send_text("AT\r");
            line("Waiting for modem..."); continue;
        }
        if (k==CH_F4) {
            line("Hanging up..."); pause_link(); send_text("+++"); pause_link(); send_text("ATH0\r");
            if (ready) sound_play(HANG_TONE);
        }
        if (k==CH_F5) settings();
        if (k==CH_F6) { sound_play(TICK); term_reset(&term); draw(); }
        if (k==CH_F7) {
            line("F1 BBS   F2 Phone   F3 Test modem   F4 Hang up   F5 Settings    Any key: more"); wait_key();
            line("F6 Clear   F8 Quit   Prompts: Ctrl-U clears, Esc cancels.   Any key: return"); wait_key();
        }
        if (k==CH_F8) { line("Quit to DOS? Y/N"); k=wait_key(); if(k=='y'||k=='Y') break; }
        status();
    }
    sound_enable(0);
    serial_close(); mode3();
    return 0;
}
