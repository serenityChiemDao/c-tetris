
#ifndef PLAYFIELD_H
#define PLAYFIELD_H

typedef struct Playfield Playfield;

Playfield* new_pPlayfield(int const height, int const width);

void free_pPlayfield(Playfield* const pPlayfield);

void set_Playfield
(Playfield const *const pPlayfield, int const l, int const c, char const value);

int height(Playfield const *const pPlayfield);

int width(Playfield const *const pPlayfield);

char get_Playfield
(Playfield const *const pPlayfield, int const l, int const c);

#endif
