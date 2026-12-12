#ifndef SNAKE_GAME_COOKIES_H_SENTRY
#define SNAKE_GAME_COOKIES_H_SENTRY

int validateCookieCoords(int cookieY, int cookieX);
void printCookie(int * y, int * x, char sym);
void insertCookie();
int consumeCookie();
void destroyCookie();

#endif // end of file
