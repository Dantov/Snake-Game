#include <stdio.h>
#include <stdlib.h>
//#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <ncurses.h>
#include <unistd.h>

//gcc -Wall -g -c snake_game_funct.c -lncurses
//gcc -Wall -g snake_game.c snake_game_funct.o -o snakegame -lncurses

// gettin access to macros and extern variables
#include "snake_game_funct.h"
#include "saw.h"

// you must define extern variables one time
int cur_term_rows=0, cur_term_cols=0;

int main(int argc, char **argv)
{
	srand(time(NULL));

    initscr();

    int workcolors = 0;
    workcolors = has_colors();
    if (workcolors) start_color();

    init_pair(1,COLOR_RED,COLOR_BLACK);
    init_pair(2,COLOR_GREEN,COLOR_BLACK);
    init_pair(3,COLOR_BLUE,COLOR_BLACK);
    init_pair(4,COLOR_YELLOW,COLOR_BLACK);

    cbreak();         // ctrl-c will no work
    keypad(stdscr,1); // allow to handle keys
    noecho();
    curs_set(0);      // hide cursor

    Start_Game:
    getmaxyx(stdscr, cur_term_rows, cur_term_cols); // size of terminal

    int currY,currX, newY, newX;
    currY = newY = cur_term_rows/2;
    currX = newX = cur_term_cols/2;

    int consumed = 0; //delay = 0
    int moveVector = 0; // 0 - stay on palce; moves: 1-UP; 2-Down; 3-Left; 4-Right;

    Snake_Head = createSnakeBody(currY,currX,'O');

    printSnakePart(currY,currX,Snake_Head);
    //printCurrCoords(&currY,&currX);

    int key;
    timeout(1); // non blocking mode for keypressing
    int gameover=0,moveRes = 0,consumedSaw=0;
    while( 1 )
    {
        if (gameover) {
            timeout(-1); // will wait for keypressing
            //sleep(3);
            key = getch();
            if ( key == ENTER_KEY ) {

                destroySnake();
                destroyCookie();
                clear();
                refresh();
                goto Start_Game;
            }
            if ( key == KEY_ESCAPE ) break;
        }

        key = getch();
        if ( key == KEY_ESCAPE ) break;
        //printKeyCodes(key);

        switch(key)
        {
            case KEY_UP:
                if ( !canSnakeGo(KEY_UP, moveVector) ) break;

                moveVector = 1;
                //delay = 120000;
                //attrset(COLOR_PAIR(1));
                attroff( COLOR_PAIR(3) );
            break;

            case KEY_DOWN:
                if ( !canSnakeGo(KEY_DOWN, moveVector) ) break;

                moveVector = 2;
                //delay = 120000;
                //attrset(COLOR_PAIR(2));
                attroff( COLOR_PAIR(3) );
            break;

            case KEY_LEFT:
                if ( !canSnakeGo(KEY_LEFT, moveVector) ) break;

                moveVector = 3;
                //delay = 80000;
                //attrset(COLOR_PAIR(3));
                attroff( COLOR_PAIR(3) );
            break;

            case KEY_RIGHT:
                if ( !canSnakeGo(KEY_RIGHT, moveVector) ) break;

                moveVector = 4;
                //delay = 80000;
                //attrset(COLOR_PAIR(3));
                attroff( COLOR_PAIR(3) );
            break;

            case KEY_RESIZE:
                getmaxyx(stdscr, cur_term_rows, cur_term_cols);
                printCurrCoords(&currY,&currX);
            break;

            case KEY_SPACE:
                //Snake_last = snakeExtand(currY,currX,moveVector);

                //attroff(COLOR_PAIR(1));
            break;

            case ERR:

                if (!cookie) {
                    insertCookie();
                    printCookie(&cookie->y,&cookie->x,cookie->sym);
                } else {
                    printCookie(&cookie->y,&cookie->x,cookie->sym);
                }

                if (!saw)
                {
                    putSaw();
                    printSaw(&saw->y,&saw->x);
                } else {
                    printSaw(&saw->y,&saw->x);
                    moveSaw();
                }

                printCookieCoords();

                if ( moveVector == 1 ) newY = currY-1;
                if ( moveVector == 2 ) newY = currY+1;
                if ( moveVector == 3 ) newX = currX-1;
                if ( moveVector == 4 ) newX = currX+1;

                if ( moveVector == 0 ) {
                    break;
                }

                if (consumed) attrset( COLOR_PAIR(3) );
                moveRes = moveSnake(newY,newX,&currY,&currX);
                if ( moveRes == -1 ) gameover = gameOver("OUT From Y");
                if ( moveRes == -2 ) gameover = gameOver("OUT From X");
                if ( moveRes == -3 ) gameover = gameOver("SELF INTERSECT");

                /*
                if ( newY < 0 || newY > (cur_term_rows-1) ) gameover = gameOver("OUT From Y");
                if ( newX < 0 || newX > (cur_term_cols-1) ) gameover = gameOver("OUT From X");
                */
                //if (isSnakeIntersect()) gameover = gameOver("SELF INTERSECT");

                consumed = 0;
                if (consumeCookie()) {
                    Snake_last = snakeExtand(currY,currX,moveVector);
                    consumed = 1;
                }
                consumedSaw = consumeSaw();
                if ( consumedSaw ) {
                    if (consumedSaw == 2) gameover = gameOver("SHRINKED HEAD");
                    //Snake_last = snakeExtand(currY,currX,moveVector);
                    //consumed = 1;
                }
            break;
        }
    }

    //nocbreak(); // turns terminal back
    endwin();
	return 0;
}
