#ifndef INPUT_H
#define INPUT_H
#include "types.h"

int readLine(char *buffer, int size);
void readName(const char *prompt, char *buffer, int size, int allowSpaces);
int readAge(void);
int readMove(const char *prompt);
void ReadPlayer(Player *p, int number);
int readIntInRange(const char *prompt, int min, int max);
#endif
