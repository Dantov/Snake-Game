#ifndef SNAKE_GAME_SNAKE_H_SENTRY
#define SNAKE_GAME_SNAKE_H_SENTRY

snake_part * createSnakeBody( int y, int x, char type );
snake_part * snakeExtand(int prev_y, int prev_x, int moveVector);
void printSnakePart( int y, int x, snake_part * snp );
int moveSnake( int nY, int nX, int *currY, int *currX );
void snakeShrink();
int canSnakeGo( int direction, int moveVector );
int checkSnakeIsOut(int nY, int nX);
int isSnakeSelfIntersect(snake_part *tmp);
void destroySnake();


#endif // end of file
