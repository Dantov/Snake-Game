#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <ncurses.h>
#include <unistd.h>

#include "snake_game_funct.h"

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

// real define variables (memory allocated one time here)
snake_part *Snake_Head = NULL, *Snake_last = NULL;
cookies *cookie,*saw = NULL;
int snakeLenght = 0;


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
        if (snakeLenght == 1) return 2;
        timeout(-1);
        free(saw); 
        saw = NULL;
        snakeShrink();
        timeout(10);
        return 1;
    }
    return 0;
}



                        /////////// SNAKE ////////////
snake_part * createSnakeBody( int y, int x, char type )
{
    snake_part *tmp;
    
    tmp = malloc(sizeof(struct SnakeBodyPart));
    tmp->currX = x;
    tmp->currY = y;

    tmp->sym = type;
    
    tmp->next = NULL;

    snakeLenght++;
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
            snakeLenght--;
            break;
        }
        tmp = tmp->next;
    }
    timeout(10);
}

snake_part * snakeExtand(int prev_y, int prev_x, int moveVector)
{
    snake_part *tmp;

    if ( snakeLenght == 1 ) tmp = Snake_Head;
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
    if ( moveVector == 0 || snakeLenght == 1 ) return 1;

    switch (direction)
    {
        case KEY_UP:        
            if ( moveVector == 2 && snakeLenght > 1) return 0;
        break;

        case KEY_DOWN:        
            if ( moveVector == 1 && snakeLenght > 1) return 0;
        break;

        case KEY_LEFT:        
            if ( moveVector == 4 && snakeLenght > 1) return 0;
        break;

        case KEY_RIGHT:        
            if ( moveVector == 3 && snakeLenght > 1) return 0;
        break;
    }
	
	return 1;
}





////////   COOKIES   ////////
int validateCookieCoords(int cookieY, int cookieX)
{
    snake_part *tmp;
    tmp = Snake_Head;

    while(tmp)
    {
        if ( tmp->currY == cookieY && tmp->currX == cookieX )
            return 0; //not valid

        tmp = tmp->next;
    }

    return 1; // valid
}
void printCookie(int * y, int * x, char sym)
{
    move(*y,*x);
    attrset( COLOR_PAIR(2) );
    attron(A_BOLD);
    addch(sym);
    attroff(A_BOLD);
    attroff( COLOR_PAIR(2) );
}

void insertCookie()
{
    timeout(-1);
    int new_cookieY=0, new_cookieX=0;
    while (1)
    {
        new_cookieY = mrand(0,cur_term_rows-1);
        new_cookieX = mrand(0,cur_term_cols-1);

        if ( validateCookieCoords(new_cookieY,new_cookieX) ) break;    
    }
    //cookies *c;
    cookie = malloc(sizeof(struct CookiesData));
    cookie->x = new_cookieX;
    cookie->y = new_cookieY;
    cookie->sym = 'X';
    cookie->applyed = 1;

    printCookie(&cookie->y,&cookie->x,cookie->sym);
    timeout(10);
    //return cookie;
}

int consumeCookie()
{
    if (Snake_Head->currY == cookie->y && Snake_Head->currX == cookie->x)
    {
        //timeout(-1);
        free(cookie); 
        cookie = NULL;
        //timeout(10);
        return 1;
    }

    return 0;
}

int gameOver( char str[])
{
    //clear();
    attrset( COLOR_PAIR(1) );
    move(cur_term_rows/2,cur_term_cols/2);
    printw("Game OVER!!!!!!");

    move((cur_term_rows/2)+1,cur_term_cols/2);
    attron(A_UNDERLINE);
    printw("<<<YOUR SCORE: %d >>>", snakeLenght);
    move((cur_term_rows/2)+2,cur_term_cols/2);
    printw("<<<TEXT: %s", str);
    attroff(A_UNDERLINE);
    attroff( COLOR_PAIR(1) );

    refresh();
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
    snakeLenght = 0;
}
void destroyCookie()
{
    free(cookie); 
    cookie = NULL;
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
    printw("Len: %d",snakeLenght);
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