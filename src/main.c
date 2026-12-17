
#include <ncurses.h>
#include "ui.h"
#include <time.h>
#include "playfield.h"

int main(void) {
    initscr();              // Start ncurses mode
    cbreak();               // Disable line buffering
    noecho();               // Do not echo typed keys automatically
    keypad(stdscr, TRUE);   // Enable special keys (arrows, F-keys, etc.)
    nodelay(stdscr, TRUE);  // Make getch() non-blocking

    Style style = MODERN;

    if(!init_colors_OK())
      style = CLASSIC;

    int ch = ERR;

    clock_t start = clock();
    clock_t then = clock();

    Playfield* pPlayfield = new_pPlayfield(20, 10);

    while (ch != 'q' && ch != 'Q') {
        ch = getch();

        if (ch != ERR) 
            mvprintw(1, 1, "Pressed: %c", ch);

        if (clock() - then >= CLOCKS_PER_SEC){
            mvprintw(2, 1, "Seconds passed: %f",
                    (float)(clock() - start) / CLOCKS_PER_SEC);

            then = clock();
        }

        display(pPlayfield, style);
        refresh();
    }

    free_pPlayfield(pPlayfield);

    endwin(); // Restore normal terminal mode
    return 0;
}
