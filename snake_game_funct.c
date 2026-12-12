#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <ncurses.h>
#include <unistd.h>

#include "snake_game_funct.h"


#include "snake.h"
#include "cookies.h"
#include "saw.h"

// you must define extern variables one time
snake_part *Snake_Head = NULL, *Snake_last = NULL;
int snakeLength = 0;
int cur_term_rows=0, cur_term_cols=0;

int mrand( int from, int to )
{
	return 1+(int)( (double)to * rand() / ( RAND_MAX + (double)from ) );
}

struct timeval now_tv;
long int time_now_ms()
{
    //struct timeval now_tv;
    gettimeofday(&now_tv,NULL);
    return (now_tv.tv_sec * 1000000 + now_tv.tv_usec) / 1000; // to microseconds
}

int gameOver( char str[])
{
    //clear();
    attrset( COLOR_PAIR(1) );
    move(cur_term_rows/2,cur_term_cols/2);
    printw("Game OVER!!!!!!");

    move((cur_term_rows/2)+1,cur_term_cols/2);
    attron(A_UNDERLINE);
    printw("<<<YOUR SCORE: %d >>>", snakeLength);
    move((cur_term_rows/2)+2,cur_term_cols/2);
    printw("<<<TEXT: %s", str);
    attroff(A_UNDERLINE);
    attroff( COLOR_PAIR(1) );

    refresh();
    return 1;
}

// ------  DEBUG FUNCTS  ------//
void printCurrCoords( int *cY, int *cX)
{
    move(0,0);
    printw("        ");
    move(0,0);
    attron(A_BOLD);
    printw("row: %d",*cY);

    //attroff(A_BOLD);

    move(1,0);
    printw("        ");
    move(1,0);
    //attron(A_UNDERLINE);
    printw("col: %d",*cX);
    //attroff(A_UNDERLINE);

    move(2,0);
    printw("       ");
    move(2,0);
    printw("Len: %d",snakeLength);
}
void printKeyCodes( int k )
{
    if ( k == -1 ) return;
    move(2,0);
    printw("   ");
    move(2,0);
    attron(A_UNDERLINE);
    printw("%d",k);
    attroff(A_UNDERLINE);
}
void printCookieCoords()
{
    move(0,0);
    printw("     ");
    move(0,0);
    attron(A_BOLD);
    printw("%d:%d",cookie->x, cookie->y);
    attroff(A_BOLD);

    move(1,0);
    printw("              ");
    move(1,0);
    printw("%ld",time_now_ms());
}
