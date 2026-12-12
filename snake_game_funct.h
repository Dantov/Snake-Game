#ifndef SNAKE_GAME_FUNCT_H_SENTRY
#define SNAKE_GAME_FUNCT_H_SENTRY

typedef struct CookiesData
{
    int x;
    int y;
    char sym;
    int applyed;
    int symbolId;

    int moveVector;
    int moveVectorTimeOut;
    long moveVectorCurrTime;

    int movetimeOut;
    long moveCurrTime;
} cookies;

typedef struct SnakeBodyPart // every next element move to coordinates of previous
{
    int currX;
    int currY;
    char sym;
    int id;
    struct SnakeBodyPart *next;
} snake_part;

extern cookies *cookie,*saw;
extern snake_part *Snake_Head, *Snake_last;
extern int cur_term_rows, cur_term_cols;



extern int snakeLength;

enum{KEY_ESCAPE = 27,KEY_SPACE = 32,ENTER_KEY = 10};


// real define variables (memory allocated one time here)


int mrand( int from, int to );
long int time_now_ms();
int gameOver(char str[]);

// ------  DEBUG FUNCTS  ------//
void printCurrCoords( int *cY, int *cX);
void printKeyCodes( int k );
void printCookieCoords();

#endif // end of file
