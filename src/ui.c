
#include "ui.h"
#include "playfield.h"

#include <ncurses.h>
#include <stdio.h>

#define COLOR_ORANGE (COLOR_WHITE + 1)

enum {
    PAIR_RED = 1,
    PAIR_GREEN,
    PAIR_YELLOW,
    PAIR_BLUE,
    PAIR_MAGENTA,
    PAIR_CYAN,
    PAIR_WHITE,
    PAIR_ORANGE,
    PAIR_EMPTY
};

int init_colors_OK(void){
  if (!has_colors() || !can_change_color()) {
    fprintf(stderr, "Your terminal does not support colours or "
            "colour changing\n");
    return 0;
  }

  start_color();

  init_color(COLOR_RED, 1000, 0, 0);
  init_pair(PAIR_RED, COLOR_RED, COLOR_RED);

  init_color(COLOR_GREEN, 0, 1000, 0);
  init_pair(PAIR_GREEN, COLOR_GREEN, COLOR_GREEN);

  init_color(COLOR_YELLOW, 1000, 1000, 0);
  init_pair(PAIR_YELLOW, COLOR_YELLOW, COLOR_YELLOW);

  init_color(COLOR_BLUE, 0, 0, 1000);
  init_pair(PAIR_BLUE, COLOR_BLUE, COLOR_BLUE);

  init_color(COLOR_MAGENTA, 1000, 0, 1000);
  init_pair(PAIR_MAGENTA, COLOR_MAGENTA, COLOR_MAGENTA);

  init_color(COLOR_CYAN, 0, 1000, 1000);
  init_pair(PAIR_CYAN, COLOR_CYAN, COLOR_CYAN);

  init_color(COLOR_WHITE, 1000, 1000, 1000);
  init_pair(PAIR_WHITE, COLOR_WHITE, COLOR_WHITE);

  init_color(COLOR_ORANGE, 1000, 512, 0);
  init_pair(PAIR_ORANGE, COLOR_ORANGE, COLOR_ORANGE);

  init_pair(PAIR_EMPTY, COLOR_BLACK, COLOR_BLACK);

  return 1;
}

void displayWalls
(int const topY, int const leftmostX, int const height, int const width,
 Style style){
  for(int h = height; h >= 0; --h){
    if(style == CLASSIC){
      mvprintw(topY + height - h, leftmostX, "<!");
      mvprintw(topY + height - h, leftmostX + 2 * width + 2, "!>");
    }

    else if(style == MODERN){
      attron(COLOR_PAIR(PAIR_WHITE));
      mvprintw(topY + height - h, leftmostX, "  ");
      mvprintw(topY + height - h, leftmostX + 2 * width + 2, "  ");
      attroff(COLOR_PAIR(PAIR_WHITE));
    }

  }
}

void displayFloor
(int const topY, int const leftmostX, int const height, int const width,
 Style style){
  for(int w = 0; w < width; ++w)
    if(style == CLASSIC){
      mvprintw(topY + height, leftmostX + 2 * w + 2, "==");
      mvprintw(topY + height + 1, leftmostX + 2 * w + 2, "\\/");
    }
    else if(style == MODERN){
      attron(COLOR_PAIR(PAIR_WHITE));
      mvprintw(topY + height, leftmostX + 2 * w + 2, "  ");
      mvprintw(topY + height + 1, leftmostX + 2 * w + 2, "  ");
      attroff(COLOR_PAIR(PAIR_WHITE));
    }
}

void displayCell(int const y, int const x, int const color_pair){
  attron(COLOR_PAIR(color_pair));
  mvprintw(y, x, "  ");
  attroff(COLOR_PAIR(color_pair));
}

void displayMatrix
(int const topY, int const leftmostX, Playfield const *const pPlayfield,
 Style style){

  int const heightV = height(pPlayfield);
  int const widthV = width(pPlayfield);

  for(int h = heightV; h > 0; --h){
    for(int w = 0; w < widthV; ++w)
      if(style == CLASSIC){
        switch(get_Playfield(pPlayfield, h - 1, w)){
          case ' ':
            mvprintw(topY + heightV - h, leftmostX + 2 * w + 2, " .");
          break;

          default:
            mvprintw(topY + heightV - h, leftmostX + 2 * w + 2, "[]");
          break;
        }
      }
      else if(style == MODERN){
        switch(get_Playfield(pPlayfield, h - 1, w)){
          case 'I':
            displayCell(topY + heightV - h, leftmostX + 2 * w + 2, PAIR_CYAN);
          break;
          case 'L':
            displayCell(topY + heightV - h, leftmostX + 2 * w + 2, PAIR_ORANGE);
          break;
          case 'J':
            displayCell(topY + heightV - h, leftmostX + 2 * w + 2, PAIR_BLUE);
          break;
          case 'S':
            displayCell(topY + heightV - h, leftmostX + 2 * w + 2, PAIR_GREEN);
          break;
          case 'Z':
            displayCell(topY + heightV - h, leftmostX + 2 * w + 2, PAIR_RED);
          break;
          case 'T':
            displayCell(topY + heightV - h, leftmostX + 2 * w + 2,
                        PAIR_MAGENTA);
          break;
          case 'O':
            displayCell(topY + heightV - h, leftmostX + 2 * w + 2, PAIR_YELLOW);
          break;
          case ' ':
            displayCell(topY + heightV - h, leftmostX + 2 * w + 2, PAIR_EMPTY);
          break;
        }
      }
  }
}

void display(Playfield const *const pPlayfield, Style style){
  int const topY = (LINES - height(pPlayfield) - 2) / 2;
  int const leftmostX = (COLS - 2 * width(pPlayfield) - 4) / 2;

  displayWalls(topY, leftmostX, height(pPlayfield), width(pPlayfield), style);
  displayFloor(topY, leftmostX, height(pPlayfield), width(pPlayfield), style);
  displayMatrix(topY, leftmostX, pPlayfield, style);


}
