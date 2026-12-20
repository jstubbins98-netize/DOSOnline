/* DOSonline! 80x24 terminal, plus one status row. */
#ifndef MACONLINE_TERM_H
#define MACONLINE_TERM_H

#define TERM_COLS       80
#define TERM_ROWS       24
#define TERM_MAXPARAMS  8

/* Native text attributes, with bit 7 reserved for inverse video. */
#define ATTR_BOLD 8
#define ATTR_INVERSE 128

/* Called when the emulator must answer the host (cursor position reports,
   device attributes). The front end sends these bytes out the serial port. */
typedef void (*TermReplyProc)(void *ctx, const unsigned char *data, short len);

/* Called with a plain-text version of everything printed (for capture).
   Line ends are delivered as a single '\r' (Macintosh convention). */
typedef void (*TermTextProc)(void *ctx, unsigned char c);

typedef struct Term {
    unsigned char ch[TERM_ROWS][TERM_COLS];
    unsigned char at[TERM_ROWS][TERM_COLS];
    unsigned char dirty[TERM_ROWS];     /* row needs redrawing */

    short row, col;                     /* cursor position, 0-based */
    short savRow, savCol;
    unsigned char savAttr;
    unsigned char attr;                 /* current drawing attributes */
    short top, bottom;                  /* scrolling region, inclusive */

    unsigned char state;                /* parser state */
    unsigned char priv;                 /* CSI private marker ('?', '>', '=') */
    short params[TERM_MAXPARAMS];
    short nparams;                      /* index of the parameter being parsed */

    unsigned char wrapPending;          /* VT100 deferred auto-wrap */
    unsigned char autoWrap;
    unsigned char cursorVisible;
    unsigned char appCursorKeys;        /* DECCKM: arrows send ESC O x */

    unsigned char autoLF;               /* treat incoming CR as CR+LF */

    short scrolled;                     /* whole-screen scrolls since last
                                           render; lets the front end blit */
    short bells;                        /* BEL characters received */
    unsigned char lastText;             /* last byte given to text proc */

    TermReplyProc reply;
    TermTextProc  text;
    void         *ctx;
} Term;

void term_init(Term *t, TermReplyProc reply, TermTextProc text, void *ctx);
void term_reset(Term *t);
void term_clear(Term *t);
void term_feed(Term *t, const unsigned char *data, long len);
void term_putc(Term *t, unsigned char c);
void term_puts(Term *t, const char *s);
void term_mark_all_dirty(Term *t);

/* Plain-text equivalent of a cell (graphics become + - | # etc.). */
unsigned char term_cell_text(const Term *t, short row, short col);

#endif
