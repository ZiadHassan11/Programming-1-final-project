
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "input.h"
#include "records.h"
#include "types.h"

/* Check if two names are the same */
static int sameName(const char a[], const char b[])
{
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i]))
            return 0;
        i++;
    }

    if (a[i] == '\0' && b[i] == '\0')
        return 1;

    return 0;
}

static void makeFullName(const Player *p, char full[])
{
    strcpy(full, p->first);

    if (p->middle[0] != '\0') {
        strcat(full, " ");
        strcat(full, p->middle);
    }

    strcat(full, " ");
    strcat(full, p->last);
}

/* Read players from the file */
static int loadPlayers(Profile list[])
{
    FILE *file;
    char line[REC_LINE];
    int n = 0;

    file = fopen("players.txt", "r");

    if (file == NULL)
        return 0;

    while (fgets(line, sizeof(line), file) != NULL && n < MAX_PLAYERS) {
        if (sscanf(line, "%89[^|]|%d|%d|%d|%d|%d|%d",
                   list[n].name, &list[n].age,
                   &list[n].matches, &list[n].wins,
                   &list[n].losses, &list[n].draws,
                   &list[n].highest) == 7) {
            n++;
        }
    }

    fclose(file);
    return n;
}

/* Read match history */
static int loadMatches(Result list[])
{
    FILE *file;
    char line[REC_LINE];
    Result m;
    int n = 0, i;

    file = fopen("match_history.txt", "r");

    if (file == NULL)
        return 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        if (sscanf(line, "%d|%19[^|]|%3[^|]|%89[^|]|%d|%89[^|]|%d",
                   &m.id, m.when, m.mode, m.p1, &m.score1,
                   m.p2, &m.score2) == 7) {

            if (n >= MAX_MATCHES) {
                for (i = 0; i < n - 1; i++)
                    list[i] = list[i + 1];

                n--;
            }

            list[n] = m;
            n++;
        }
    }

    fclose(file);
    return n;
}

/* Check which player has the better rank */
static int ranksBefore(const Profile *a, const Profile *b)
{
    if (a->highest > b->highest)
        return 1;

    if (a->highest == b->highest && a->wins > b->wins)
        return 1;

    return 0;
}

/* Sort players */
static void sortPlayers(Profile list[], int n)
{
    int i, j;
    Profile temp;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (ranksBefore(&list[j], &list[i])) {
                temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }
}

/* Sort matches by date */
static void sortMatches(Result list[], int n, int oldestFirst)
{
    int i, j;
    Result temp;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {

            if (oldestFirst == 1) {
                if (strcmp(list[i].when, list[j].when) > 0) {
                    temp = list[i];
                    list[i] = list[j];
                    list[j] = temp;
                }
            }
            else {
                if (strcmp(list[i].when, list[j].when) < 0) {
                    temp = list[i];
                    list[i] = list[j];
                    list[j] = temp;
                }
            }
        }
    }
}

/* Print one match */
static void printMatch(const Result *m)
{
    char outcome[20];

    if (m->score1 > m->score2)
        strcpy(outcome, "Player 1 Win");
    else if (m->score2 > m->score1)
        strcpy(outcome, "Player 2 Win");
    else
        strcpy(outcome, "Draw");

    printf("#%d | %s | %s | %s (%d) vs %s (%d) | %s\n",
           m->id, m->when, m->mode, m->p1, m->score1,
           m->p2, m->score2, outcome);
}

/* Find a player */
static int findPlayer(const Profile list[], int n, const char name[])
{
    int i;

    for (i = 0; i < n; i++) {
        if (sameName(list[i].name, name))
            return i;
    }

    return -1;
}

void showLeaderboard(void)
{
    Profile list[MAX_PLAYERS];
    int n, i;

    n = loadPlayers(list);

    if (n == 0) {
        printf("No players recorded yet.\n");
        return;
    }

    sortPlayers(list, n);

    printf("\n%-5s %-30s %-8s %-10s %s\n",
           "Rank", "Player", "Highest", "W-L-D", "Played");

    for (i = 0; i < n; i++) {
        printf("%-5d %-30s %-8d %d-%d-%-6d %d\n",
               i + 1, list[i].name, list[i].highest,
               list[i].wins, list[i].losses,
               list[i].draws, list[i].matches);
    }
}

void searchPlayer(void)
{
    Profile players[MAX_PLAYERS];
    static Result matches[MAX_MATCHES];
    char name[FULL_LEN];
    int np, nm, i, found;

    printf("Enter player full name: ");

    if (!readLine(name, sizeof(name)))
        return;

    np = loadPlayers(players);
    found = findPlayer(players, np, name);

    if (found == -1) {
        printf("Player not found.\n");
        return;
    }

    printf("\n%s (Age %d)\nHighest: %d | Played: %d | W-L-D: %d-%d-%d\n",
           players[found].name, players[found].age,
           players[found].highest, players[found].matches,
           players[found].wins, players[found].losses,
           players[found].draws);

    nm = loadMatches(matches);
    sortMatches(matches, nm, 1);

    for (i = 0; i < nm; i++) {
        if (sameName(matches[i].p1, name) ||
            sameName(matches[i].p2, name)) {
            printMatch(&matches[i]);
        }
    }
}

void showHighestScore(void)
{
    static Result list[MAX_MATCHES];
    int n, best = 0, i;

    n = loadMatches(list);

    if (n == 0) {
        printf("No matches recorded yet.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        if (list[i].score1 > best)
            best = list[i].score1;

        if (list[i].score2 > best)
            best = list[i].score2;
    }

    printf("\nHighest score: %d\n", best);

    for (i = 0; i < n; i++) {
        if (list[i].score1 == best) {
            printf("%s | Game #%d | Opponent: %s | %s\n",
                   list[i].p1, list[i].id,
                   list[i].p2, list[i].when);
        }

        if (list[i].score2 == best) {
            printf("%s | Game #%d | Opponent: %s | %s\n",
                   list[i].p2, list[i].id,
                   list[i].p1, list[i].when);
        }
    }
}

/* Convert the date to a format that can be compared */
static int makeDateKey(const char input[], char key[])
{
    int d, m, y;
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (sscanf(input, "%d/%d/%d", &d, &m, &y) != 3)
        return 0;

    if (m < 1 || m > 12 || y < 1 || y > 9999)
        return 0;

    if (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0))
        days[1] = 29;

    if (d < 1 || d > days[m - 1])
        return 0;

    sprintf(key, "%04d-%02d-%02d", y, m, d);

    return 1;
}

void showRecentMatches(void)
{
    static Result list[MAX_MATCHES];
    char input[32], key[32];
    int n, found = 0, i;

    n = loadMatches(list);

    if (n == 0) {
        printf("No matches recorded yet.\n");
        return;
    }

    sortMatches(list, n, 0);

    printf("\nLast 5 matches:\n");

    for (i = 0; i < n && i < 5; i++)
        printMatch(&list[i]);

    printf("\nFilter by date (DD/MM/YYYY), or press Enter to go back: ");

    if (!readLine(input, sizeof(input)) || input[0] == '\0')
        return;

    if (!makeDateKey(input, key)) {
        printf("Invalid date.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        if (strncmp(list[i].when, key, 10) == 0) {
            printMatch(&list[i]);
            found = 1;
        }
    }

    if (found == 0)
        printf("No matches on this date.\n");
}

/* Update player information after a match */
static void updatePlayer(Profile list[], int *n, const char name[],
                         int age, int score, int otherScore)
{
    int i;
    Profile p = {0};

    i = findPlayer(list, *n, name);

    if (i == -1) {
        if (*n >= MAX_PLAYERS) {
            printf("Player list is full.\n");
            return;
        }

        i = *n;
        list[i] = p;
        strcpy(list[i].name, name);
        (*n)++;
    }

    list[i].age = age;
    list[i].matches++;

    if (score > otherScore)
        list[i].wins++;
    else if (score < otherScore)
        list[i].losses++;
    else
        list[i].draws++;

    if (score > list[i].highest)
        list[i].highest = score;
}

/* Save players to file */
static void savePlayers(const Profile list[], int n)
{
    FILE *file;
    int i;

    file = fopen("players.txt", "w");

    if (file == NULL) {
        printf("Could not save players.txt.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        fprintf(file, "%s|%d|%d|%d|%d|%d|%d\n",
                list[i].name, list[i].age,
                list[i].matches, list[i].wins,
                list[i].losses, list[i].draws,
                list[i].highest);
    }

    fclose(file);
}

/* Add match to history file */
static void appendMatch(const Result *m)
{
    FILE *file;

    file = fopen("match_history.txt", "a");

    if (file == NULL) {
        printf("Could not save match_history.txt.\n");
        return;
    }

    fprintf(file, "%d|%s|%s|%s|%d|%s|%d\n",
            m->id, m->when, m->mode,
            m->p1, m->score1, m->p2, m->score2);

    fclose(file);
}

void recordMatch(const Game *g)
{
    Profile list[MAX_PLAYERS];
    Result m = {0};
    time_t now;
    int n;

    now = time(NULL);

    m.id = g->id;
    m.score1 = g->players[0].score;
    m.score2 = g->players[1].score;

    strftime(m.when, sizeof(m.when), "%Y-%m-%d %H:%M:%S",
             localtime(&now));

    if (g->vsComputer)
        strcpy(m.mode, "PvC");
    else
        strcpy(m.mode, "PvP");

    makeFullName(&g->players[0], m.p1);

    if (g->vsComputer)
        strcpy(m.p2, "Computer");
    else
        makeFullName(&g->players[1], m.p2);

    n = loadPlayers(list);

    updatePlayer(list, &n, m.p1, g->players[0].age,
                 m.score1, m.score2);

    if (!g->vsComputer) {
        updatePlayer(list, &n, m.p2, g->players[1].age,
                     m.score2, m.score1);
    }

    savePlayers(list, n);
    appendMatch(&m);
}
