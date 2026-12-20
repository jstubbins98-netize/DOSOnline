#ifndef DOS_SOUND_H
#define DOS_SOUND_H

enum { START_CHIME, DING, DIAL_TONE, HANG_TONE, ALERT_TONE, TICK };
void sound_enable(unsigned char on);
void sound_play(unsigned char cue);
#endif
