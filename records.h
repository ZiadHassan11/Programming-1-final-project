#ifndef RECORDS_H
#define RECORDS_H

#include "types.h"
static int sameName(const char *a, const char *b);
static Player *loadPlayers(int *count);
static Match *loadMatches(int *count);
static int ranksBefore(const Player *a, const Player *b);
static void sortPlayers(Player *list, int n);
static void sortMatches(Match *list, int n, int oldestFirst);
static void printMatch(const Match *m);
void showLeaderboard(void);
void searchPlayer(void);
void showHighestScore(void);
static int makeDateKey(const char *input, char *key, int size);
void showRecentMatches(void);
static int findPlayer(const Player *list, int n, const char *name);
static int updatePlayer(Player **list, int *n, const char *name, int age,int score, int result);
static int savePlayers(const Player *list, int n);
static int appendMatch(const Match *m);
int recordMatch(int id, const char *mode, const char *p1, int age1, int score1,const char *p2, int age2, int score2);
void queriesMenu(void);
#endif
