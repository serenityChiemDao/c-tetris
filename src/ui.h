
#ifndef UI_H
#define UI_H

#include "playfield.h"

typedef enum{
  CLASSIC,
  MODERN
}Style;

int init_colors_OK(void);

void display(Playfield const *const pPlayfield, Style style);

#endif
