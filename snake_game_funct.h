#ifndef SNAKE_GAME_FUNCT_H_SENTRY
#define SNAKE_GAME_FUNCT_H_SENTRY


int mrand( int from, int to );


long int time_now_ms();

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
extern int cur_term_rows, cur_term_cols, snakeLength;
enum{KEY_ESCAPE = 27,KEY_SPACE = 32,ENTER_KEY = 10};

snake_part * createSnakeBody( int y, int x, char type );
snake_part * snakeExtand(int prev_y, int prev_x, int moveVector);
void printSnakePart( int y, int x, snake_part * snp );
int moveSnake( int nY, int nX, int *currY, int *currX );
void snakeShrink();

int canSnakeGo( int direction, int moveVector );
int checkSnakeIsOut(int nY, int nX);
int isSnakeSelfIntersect(snake_part *tmp);
void destroySnake();


int validateCookieCoords(int cookieY, int cookieX);
void printCookie(int * y, int * x, char sym);
void insertCookie();
int consumeCookie();
void destroyCookie();


void printSaw(int * y, int * x);
void putSaw();
int consumeSaw();
void moveSaw();
void checkMoveSaw(int moveVect);

int gameOver(char str[]);

// ------  DEBUG FUNCTS  ------//
void printCurrCoords( int *cY, int *cX);
void printKeyCodes( int k );
void printCookieCoords();

#endif // end of file