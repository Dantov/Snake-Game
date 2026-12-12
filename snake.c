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



snake_part * createSnakeBody( int y, int x, char type )
{
    snake_part *tmp;

    tmp = malloc(sizeof(struct SnakeBodyPart));
    tmp->currX = x;
    tmp->currY = y;

    tmp->sym = type;

    tmp->next = NULL;

    snakeLength++;
    return tmp;
}

void snakeShrink()
{
    snake_part *tmp;
    tmp = Snake_Head;
    timeout(-1);
    while(tmp)
    {
        if ( tmp->next == Snake_last )
        {
            move(Snake_last->currY,Snake_last->currX);
            addch(' ');
            tmp->next = NULL;
            free(Snake_last);
            Snake_last = tmp;
            snakeLength--;
            break;
        }
        tmp = tmp->next;
    }
    timeout(10);
}

snake_part * snakeExtand(int prev_y, int prev_x, int moveVector)
{
    snake_part *tmp;

    if ( snakeLength == 1 ) tmp = Snake_Head;
    if ( Snake_last ) tmp = Snake_last;

    int newY = prev_y, newX = prev_x;


    if ( moveVector == 1 ) { // UP
        newY = prev_y+1;
    }
    if ( moveVector == 2 ) { //donw
        newY = prev_y-1;
    }

    if ( moveVector == 3 ) { //Left
        newX = prev_x+1;

    }
    if ( moveVector == 4 ) { //right
        newX = prev_x-1;
    }

    return tmp->next = createSnakeBody(newY,newX,'*');
}

void printSnakePart( int y, int x, snake_part * snp )
{
    move(y,x);
    addch(snp->sym);
    snp->currX = x;
    snp->currY = y;
}

int checkSnakeIsOut(int nY, int nX)
{
    if ( nY < 0 || nY > (cur_term_rows-1) ) return -1;//gameover = gameOver("OUT From Y");
    if ( nX < 0 || nX > (cur_term_cols-1) ) return -2;//gameover = gameOver("OUT From X");
    return 0;
}
int isSnakeSelfIntersect(snake_part *tmp)
{
    while(tmp)
    {
        if ( tmp->currY == Snake_Head->currY && tmp->currX == Snake_Head->currX )
            return 1;

        tmp = tmp->next;
    }
    return 0;
}

int moveSnake_tOut = 100;
long moveSnakeTime = 0;
int moveSnake( int nY, int nX, int *currY, int *currX )
{
    if (time_now_ms() < moveSnakeTime + moveSnake_tOut) return 0;

    snake_part *tmp;
    tmp = Snake_Head;

    int new_cY = *currY, new_cX = *currX;
    int tmpY   = new_cY, tmpX   = new_cX;

    move(*currY,*currX);
    addch(' ');
    printSnakePart(nY,nX,tmp);

    int out = 0;
    out = checkSnakeIsOut(nY,nX);
    if ( out < 0 ) return out;
    if (isSnakeSelfIntersect(Snake_Head->next)) return -3;

    tmp = Snake_Head->next;
    while(tmp)
    {
        tmpY = tmp->currY;
        tmpX = tmp->currX;

        printSnakePart(new_cY,new_cX,tmp);

        new_cY = tmpY;
        new_cX = tmpX;

        if ( tmp->next == NULL )
        {
            // eraise only for last elem
            move(tmpY,tmpX);
            addch(' ');
            break;
        }

        tmp = tmp->next;
    }

    *currY = nY;
    *currX = nX;

    moveSnakeTime = time_now_ms();
    return 0;
    //printCurrCoords(currY,currX);
}

int canSnakeGo( int direction, int moveVector )
{
    if ( moveVector == 0 || snakeLength == 1 ) return 1;

    switch (direction)
    {
        case KEY_UP:
            if ( moveVector == 2 && snakeLength > 1) return 0;
        break;

        case KEY_DOWN:
            if ( moveVector == 1 && snakeLength > 1) return 0;
        break;

        case KEY_LEFT:
            if ( moveVector == 4 && snakeLength > 1) return 0;
        break;

        case KEY_RIGHT:
            if ( moveVector == 3 && snakeLength > 1) return 0;
        break;
    }

	return 1;
}

void destroySnake()
{
    snake_part *tmp;
    tmp = Snake_Head;
    while(tmp)
    {
        free(tmp);
        tmp = tmp->next;
    }
    Snake_Head = NULL;
    Snake_last = NULL;
    snakeLength = 0;
}
