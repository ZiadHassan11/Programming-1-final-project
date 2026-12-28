#include <stdio.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "input.h"
#include "game.h"

int readLine(char *buffer, int size){
    if( fgets(buffer,size,stdin) == NULL ) return 0;
    if( strlen(buffer) > 0 && buffer[strlen(buffer)-1] == '\n' ){
        buffer[strlen(buffer)-1] = '\0';
    }else {
        int c;                          
        while ((c = getchar()) != '\n' && c != EOF);
    }
    return 1;
}
void readName(const char *prompt, char *buffer, int size){
    while(1){
        printf("%s", prompt);
        if(!readLine(buffer, size)){
            printf("\nInput closed. Exiting.\n");
            exit(0);
        }
        int len = strlen(buffer);
        if(len == 0 || len >= size){
            printf("Invalid input. Please enter a name with less than %d characters.\n", size);
            continue;
        }
        int valid = 1;
        for(int i = 0; i < len; i++){
            if(!isalpha(buffer[i]) && buffer[i] != ' '){
                valid = 0;
                break;
            }
        }
        if(!valid){
            printf("Invalid input. Please enter a name containing only letters and spaces.\n");
            continue;
        }
        break;
    }
}
int readAge(void){
    return readIntInRange("Enter age: ", 1, 100);
}
int readMove(const char *prompt){
    char buf[100];
    while(1){
        printf("%s", prompt);
        if(!readLine(buf, sizeof buf)){
            printf("\nInput closed. Exiting program.\n");
            exit(0);
        }
        if(strlen(buf) != 1){
            printf("Invalid input. Enter a column (1-7) or U, R, N, S, Q.\n");
            continue;
        }
        char ch = toupper(buf[0]);
        if(ch >= '1' && ch <= '7') return ch - '0';
        if(ch == 'U' || ch == 'R' || ch == 'N' || ch == 'S' || ch == 'Q') return ch;
        printf("Invalid input. Enter a column (1-7) or U, R, N, S, Q.\n");
    }
}
void ReadPlayer(Player *p, int number){
    printf("Enter first name for Player %d: ", number);
    readName("", p->first, NAME_LEN);
    printf("Enter middle name for Player %d: ", number);
    readName("", p->middle, NAME_LEN);
    printf("Enter last name for Player %d: ", number);
    readName("", p->last, NAME_LEN);
    p->age = readAge();
}
int readIntInRange(const char *prompt, int min, int max){
    char buf[100];
    while(1){
        printf("%s", prompt);
        if(!readLine(buf, sizeof buf)){
            printf("\nInput closed. Exiting program.\n");
            exit(0);
        }

        int len = strlen(buf);
        if(len == 0 || len > 9){
            printf("Invalid input. Enter a number from %d to %d.\n", min, max);
            continue;
        }

        int allDigits = 1;
        for(int i = 0; i < len; i++){
            if(!isdigit(buf[i])) allDigits = 0;
        }
        if(!allDigits){
            printf("Invalid input. Enter a number from %d to %d.\n", min, max);
            continue;
        }

        int value = atoi(buf);
        if(value < min || value > max){
            printf("Out of range. Enter a number from %d to %d.\n", min, max);
            continue;
        }
        return value;
    }
}