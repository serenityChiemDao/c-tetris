
#include "playfield.h"
#include <stdlib.h>

struct Playfield{
  int height;
  int width;

  char** matrix;
};


Playfield* new_pPlayfield(int const height, int const width){
  if (height <= 0 || width <= 0) {
    return NULL;
  }

  Playfield* const pPlayfield = malloc(sizeof *pPlayfield);
  if(pPlayfield == NULL)
    return NULL;

  pPlayfield->matrix = malloc(height * sizeof *pPlayfield->matrix);
  if(pPlayfield->matrix == NULL)
  {
    free(pPlayfield);
    return NULL;
  }

  for(int h = 0; h < height; ++h){
    pPlayfield->matrix[h] = malloc(width * sizeof *pPlayfield->matrix[h]);

    if(pPlayfield->matrix[h] == NULL){
      for(--h; h >= 0; --h)
        free(pPlayfield->matrix[h]);

      free(pPlayfield->matrix);
      free(pPlayfield);
      return NULL;
    }
  }

  pPlayfield->height = height;
  pPlayfield->width = width;

  for(int h = 0; h < height; ++h)
    for(int w = 0; w < width; ++w)
      pPlayfield->matrix[h][w] = ' ';

  //TODO Remove hard coded tetrominos

  pPlayfield->matrix[0][0] = 'L';
  pPlayfield->matrix[0][1] = 'L';
  pPlayfield->matrix[0][2] = 'L';
  pPlayfield->matrix[1][2] = 'L';

  pPlayfield->matrix[1][0] = 'S';
  pPlayfield->matrix[1][1] = 'S';
  pPlayfield->matrix[2][1] = 'S';
  pPlayfield->matrix[2][2] = 'S';

  pPlayfield->matrix[1][4] = 'J';
  pPlayfield->matrix[0][4] = 'J';
  pPlayfield->matrix[0][5] = 'J';
  pPlayfield->matrix[0][6] = 'J';

  pPlayfield->matrix[2][4] = 'Z';
  pPlayfield->matrix[2][5] = 'Z';
  pPlayfield->matrix[1][5] = 'Z';
  pPlayfield->matrix[1][6] = 'Z';

  pPlayfield->matrix[0][3] = 'I';
  pPlayfield->matrix[1][3] = 'I';
  pPlayfield->matrix[2][3] = 'I';
  pPlayfield->matrix[3][3] = 'I';

  pPlayfield->matrix[0][7] = 'O';
  pPlayfield->matrix[0][8] = 'O';
  pPlayfield->matrix[1][7] = 'O';
  pPlayfield->matrix[1][8] = 'O';

  pPlayfield->matrix[2][6] = 'T';
  pPlayfield->matrix[2][7] = 'T';
  pPlayfield->matrix[3][7] = 'T';
  pPlayfield->matrix[2][8] = 'T';

  return pPlayfield;
}

void free_pPlayfield(Playfield* const pPlayfield){

  if(pPlayfield == NULL)
    return;

  for(int h = 0; h < pPlayfield->height; ++h)
    free(pPlayfield->matrix[h]);

  free(pPlayfield->matrix);
  free(pPlayfield);
  
}

void set_Playfield
(Playfield const *const pPlayfield, int const l, int const c, char const value){
  if(pPlayfield == NULL || !(0 <= l && l < pPlayfield->height) ||
     !(0 <= c && c < pPlayfield->width))
    return;

  pPlayfield->matrix[l][c] = value;
}

int height(Playfield const *const pPlayfield){
  if(pPlayfield == NULL)
    return 0;

  return pPlayfield->height;
}

int width(Playfield const *const pPlayfield){
  if(pPlayfield == NULL)
    return 0;

  return pPlayfield->width;
}

char get_Playfield
(Playfield const *const pPlayfield, int const l, int const c){
  if(pPlayfield == NULL || !(0 <= l && l < pPlayfield->height) ||
     !(0 <= c && c < pPlayfield->width))
    return 0;

  return pPlayfield->matrix[l][c];
}

