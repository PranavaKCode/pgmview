// Author - Pranava Kumar
#ifndef SOUND_H
#define SOUND_H

int sound_load(const char *path);
void sound_start(void);
void sound_restart(void);
double sound_seconds(void);
void sound_stop(void);

#endif
