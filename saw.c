#include <stdio.h>
#include <stdlib.h>
//#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <ncurses.h>
#include <unistd.h>

#include "snake_game_funct.h"
#include "snake.h"
#include "cookies.h"
#include "saw.h"

cookies *saw = NULL;

int printSaw_symNum = 0, printSaw_tOut = 50;
long printSawTime = 0;

void printSaw(int * y, int * x)
{
    attrset( COLOR_PAIR(1) );
    attron(A_BOLD);

    if ( printSaw_symNum == 0 && (time_now_ms() > printSawTime+printSaw_tOut) ){
        move(*y,*x);
        addch('\\');
        printSaw_symNum = 1;
        printSawTime = time_now_ms();
    }
    if ( printSaw_symNum == 1 && (time_now_ms() > printSawTime+printSaw_tOut) ){
        move(*y,*x);
        addch('|');
        printSaw_symNum = 2;
        printSawTime = time_now_ms();
    }
    if ( printSaw_symNum == 2 && (time_now_ms() > printSawTime+printSaw_tOut) ){
        move(*y,*x);
        addch('/');
        printSaw_symNum = 3;
        printSawTime = time_now_ms();
    }
    if ( printSaw_symNum == 3 && (time_now_ms() > printSawTime+printSaw_tOut) ){
        move(*y,*x);
        addch('-');
        printSaw_symNum = 0;
        printSawTime = time_now_ms();
    }

    attroff(A_BOLD);
    attroff( COLOR_PAIR(1) );
}
void putSaw()
{
    timeout(-1);
    int new_sawY=0, new_sawX=0;
    while (1)
    {
        new_sawY = mrand(0,cur_term_rows-1);
        new_sawX = mrand(0,cur_term_cols-1);

        if ( validateCookieCoords(new_sawY,new_sawX) ) break;
    }

    saw = malloc(sizeof(struct CookiesData));
    saw->x = new_sawX;
    saw->y = new_sawY;
    saw->sym = '/';
    saw->applyed = 1;
    saw->moveCurrTime = time_now_ms();
    saw->movetimeOut = 220;
    saw->moveVectorTimeOut = 5000;
    saw->moveVectorCurrTime = time_now_ms();

    timeout(10);
    //return saw;
}
void checkMoveSaw(int moveVect)
{
    switch (moveVect)
    {
        case 1:
            saw->y = saw->y-1;
            if ( saw->y < 0 ) {
                saw->y = 0;
                saw->moveVector = mrand(1,4);
            }
        break;
        case 2:
            saw->y = saw->y+1;
            if ( saw->y > (cur_term_rows-1) ) {
                saw->y = cur_term_rows-1;
                saw->moveVector = mrand(1,4);
            }
        break;
        case 3:
            saw->x = saw->x-1;
            if ( saw->x < 0 ) {
                saw->x = 0;
                saw->moveVector = mrand(1,4);
            }
        break;
        case 4:
            saw->x = saw->x+1;
            if ( saw->x > (cur_term_cols-1) ) {
                saw->x = cur_term_cols-1;
                saw->moveVector = mrand(1,4);
            }
        break;
    }
}

void moveSaw()
{
    if ( time_now_ms() < (saw->moveCurrTime + saw->movetimeOut) ) return;

    int oldY,oldX;
    oldY = saw->y;
    oldX = saw->x;

    if ( time_now_ms() > (saw->moveVectorCurrTime + saw->moveVectorTimeOut) ){
        saw->moveVector = mrand(1,4);
        saw->moveVectorCurrTime = time_now_ms();
    }

    checkMoveSaw(saw->moveVector);

    printSaw(&saw->y,&saw->x);
    move(oldY,oldX);
    addch(' ');

    saw->moveCurrTime = time_now_ms();
}

int consumeSaw()
{
    if (Snake_Head->currY == saw->y && Snake_Head->currX == saw->x)
    {
        if (snakeLength == 1) return 2;
        timeout(-1);
        free(saw);
        saw = NULL;
        snakeShrink();
        timeout(10);
        return 1;
    }
    return 0;
}
