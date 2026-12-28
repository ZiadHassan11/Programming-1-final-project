#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "input.h"
#include "game.h"

int readLine(char *buffer, int size){
    if( fgets(buffer,size,stdin) == NULL ) 
    return 0;
    if( strlen(buffer) > 0 && buffer[strlen(buffer)-1] == '\n' ){
        buffer[strlen(buffer)-1] = '\0';
    }else {
        int c;                          
        while ((c = getchar()) != '\n' && c != EOF);
    }
    return 1;
}
static void inputClosed(void)   /*for invalid (NULL) input*/
{
    printf("\nInput closed. Exiting program.\n");
    exit(0);
}

static int isValidName(const char *name, int allowSpaces)  
{
    int i, letters = 0;
    for (i = 0; name[i] != '\0'; i++) {
        if (isalpha(name[i]))
            letters++;
        else if (!(allowSpaces && name[i] == ' '))
            return 0;
    }
    return letters > 0;
}
void readName(const char *prompt, char *buffer, int size, int allowSpaces)
{
    char line[100]; 
    while (1) {
        printf("%s", prompt);
        if (!readLine(line, sizeof line))
            inputClosed();
        if ((int)strlen(line) >= size) {
            printf("Too long. Use less than %d characters.\n", size);
            continue;
        }
        if (!isValidName(line, allowSpaces)) {
            printf("Invalid name. Use letters only%s.\n",
                   allowSpaces ? " (spaces allowed)" : " (no spaces)");
            continue;
        }
        strcpy(buffer, line);
        return;
    }
}
int readAge(void){
    return readIntInRange("Enter age: ", 1, 100);
}
int readMove(const char *prompt) /*reads a move to be (1-7) or one of letters*/
{
    char buf[100];
    while (1) {
        printf("%s", prompt);
        if (!readLine(buf, sizeof buf))
            inputClosed();
        if (strlen(buf) == 1) {
            int ch = toupper(buf[0]);
            if (ch >= '1' && ch <= '7')
                return ch - '0';
            if (ch == 'U' || ch == 'R' || ch == 'N' || ch == 'S' || ch == 'Q')
                return ch;
        }
        printf("Invalid input. Enter a column (1-7) or U, R, N, S, Q.\n");
    }
}
void ReadPlayer(Player *p, int number)
{
    printf("\nPlayer %d\n", number);
    readName("First name: ", p->first, NAME_LEN, 0);
    readName("Middle name: ", p->middle, NAME_LEN, 1);
    readName("Last name: ", p->last, NAME_LEN, 0);
    p->age = readAge();
    p->score = 0;
}
int readIntInRange(const char *prompt, int min, int max)  /*for any integer reading validation*/
{
    char buf[100];
    while (1) {
        int i, len, allDigits = 1;

        printf("%s", prompt);
        if (!readLine(buf, sizeof buf))
            inputClosed();

        len = strlen(buf);
        for (i = 0; i < len; i++)
            if (!isdigit(buf[i]))
                allDigits = 0;

        if (len == 0 || len > 9 || !allDigits) {
            printf("Invalid input. Enter a number from %d to %d.\n", min, max);
            continue;
        }
        if (atoi(buf) < min || atoi(buf) > max) {
            printf("Out of range. Enter a number from %d to %d.\n", min, max);
            continue;
        }
        return atoi(buf);
    }
}