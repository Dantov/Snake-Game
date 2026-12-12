#include <stdio.h>
#include <stdlib.h>
//#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <ncurses.h>
#include <unistd.h>

#include "snake_game_funct.h"

#include "snake.h"
#include "saw.h"
#include "cookies.h"

cookies *cookie = NULL;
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


void destroyCookie()
{
    free(cookie);
    cookie = NULL;
}
