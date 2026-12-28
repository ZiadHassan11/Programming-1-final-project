#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "input.h"
#include "records.h"
#include "types.h"
 

/* Compares two names, ignoring capital letters */
static int sameName(const char *a, const char *b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i]))
            return 0;
        i++;
    }
    return a[i] == b[i];
}

static void makeFullName(const Player *p, char full[])
{
    if (p->middle[0] != '\0')
        sprintf(full, "%s %s %s", p->first, p->middle, p->last);
    else
        sprintf(full, "%s %s", p->first, p->last);
}

/* Fills the array from players.txt and returns how many were read */
static int loadPlayers(Profile list[])
{
    char line[REC_LINE];
    int n = 0;
    FILE *file = fopen("players.txt", "r");

    if (file == NULL)
        return 0;
    while (n < MAX_PLAYERS && fgets(line, sizeof line, file) != NULL) {
        Profile *p = &list[n];
        if (sscanf(line, "%89[^|]|%d|%d|%d|%d|%d|%d", p->name, &p->age,
                   &p->matches, &p->wins, &p->losses, &p->draws,
                   &p->highest) == 7)
            n++;
    }
    fclose(file);
    return n;
}

/* Fills the array from match_history.txt, keeping the newest ones */
static int loadMatches(Result list[])
{
    char line[REC_LINE];
    int n = 0, i;
    Result m;
    FILE *file = fopen("match_history.txt", "r");

    if (file == NULL)
        return 0;
    while (fgets(line, sizeof line, file) != NULL) {
        if (sscanf(line, "%d|%19[^|]|%3[^|]|%89[^|]|%d|%89[^|]|%d",
                   &m.id, m.when, m.mode, m.p1, &m.score1,
                   m.p2, &m.score2) != 7)
            continue;
        if (n == MAX_MATCHES) {          /* full: drop the oldest */
            for (i = 1; i < n; i++)
                list[i - 1] = list[i];
            n--;
        }
        list[n] = m;
        n++;
    }
    fclose(file);
    return n;
}

static int ranksBefore(const Profile *a, const Profile *b)
{
    if (a->highest != b->highest)
        return a->highest > b->highest;
    return a->wins > b->wins;
}

/* Insertion sort */
static void sortPlayers(Profile list[], int n)
{
    int i, j;
    for (i = 1; i < n; i++) {
        Profile key = list[i];
        j = i - 1;
        while (j >= 0 && ranksBefore(&key, &list[j])) {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = key;
    }
}

/* Insertion sort by date and time */
static void sortMatches(Result list[], int n, int oldestFirst)
{
    int i, j;
    for (i = 1; i < n; i++) {
        Result key = list[i];
        j = i - 1;
        while (j >= 0 && (oldestFirst ? strcmp(key.when, list[j].when) < 0
                                      : strcmp(key.when, list[j].when) > 0)) {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = key;
    }
}

static void printMatch(const Result *m)
{
    const char *outcome = "Draw";

    if (m->score1 > m->score2)
        outcome = "Player 1 Win";
    else if (m->score2 > m->score1)
        outcome = "Player 2 Win";

    printf("#%d | %s | %s | %s (%d) vs %s (%d) | %s\n", m->id, m->when,
           m->mode, m->p1, m->score1, m->p2, m->score2, outcome);
}

/* Linear search: returns the position of the player, or -1 */
static int findPlayer(const Profile list[], int n, const char name[])
{
    int i;
    for (i = 0; i < n; i++)
        if (sameName(list[i].name, name))
            return i;
    return -1;
}

void showLeaderboard(void)
{
    Profile list[MAX_PLAYERS];
    int n = loadPlayers(list), i;

    if (n == 0) {
        printf("No players recorded yet.\n");
        return;
    }
    sortPlayers(list, n);
    printf("\n%-5s %-30s %-8s %-10s %s\n",
           "Rank", "Player", "Highest", "W-L-D", "Played");
    for (i = 0; i < n; i++)
        printf("%-5d %-30s %-8d %d-%d-%-6d %d\n", i + 1, list[i].name,
               list[i].highest, list[i].wins, list[i].losses,
               list[i].draws, list[i].matches);
}

void searchPlayer(void)
{
    Profile players[MAX_PLAYERS];
    static Result matches[MAX_MATCHES];
    char name[FULL_LEN];
    int np, nm, i, found;

    printf("Enter player full name: ");
    if (!readLine(name, sizeof name))
        return;
    np = loadPlayers(players);
    found = findPlayer(players, np, name);
    if (found == -1) {
        printf("Player not found.\n");
        return;
    }
    printf("\n%s (Age %d)\nHighest: %d | Played: %d | W-L-D: %d-%d-%d\n",
           players[found].name, players[found].age, players[found].highest,
           players[found].matches, players[found].wins,
           players[found].losses, players[found].draws);

    nm = loadMatches(matches);
    sortMatches(matches, nm, 1);
    for (i = 0; i < nm; i++)
        if (sameName(matches[i].p1, name) || sameName(matches[i].p2, name))
            printMatch(&matches[i]);
}

void showHighestScore(void)
{
    static Result list[MAX_MATCHES];
    int n = loadMatches(list), best = 0, i;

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
        if (list[i].score1 == best)
            printf("%s | Game #%d | Opponent: %s | %s\n",
                   list[i].p1, list[i].id, list[i].p2, list[i].when);
        if (list[i].score2 == best)
            printf("%s | Game #%d | Opponent: %s | %s\n",
                   list[i].p2, list[i].id, list[i].p1, list[i].when);
    }
}

/* Turns DD/MM/YYYY into YYYY-MM-DD. Returns 0 if the date is wrong */
static int makeDateKey(const char input[], char key[])
{
    int d, m, y;
    char extra;
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (sscanf(input, "%d/%d/%d %c", &d, &m, &y, &extra) != 3)
        return 0;
    if (y < 1 || y > 9999 || m < 1 || m > 12)
        return 0;
    if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)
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
    int n = loadMatches(list), found = 0, i;

    if (n == 0) {
        printf("No matches recorded yet.\n");
        return;
    }
    sortMatches(list, n, 0);
    printf("\nLast 5 matches:\n");
    for (i = 0; i < n && i < 5; i++)
        printMatch(&list[i]);

    printf("\nFilter by date (DD/MM/YYYY), or press Enter to go back: ");
    if (!readLine(input, sizeof input) || input[0] == '\0')
        return;
    if (!makeDateKey(input, key)) {
        printf("Invalid date.\n");
        return;
    }
    for (i = 0; i < n; i++)
        if (strncmp(list[i].when, key, 10) == 0) {
            printMatch(&list[i]);
            found = 1;
        }
    if (!found)
        printf("No matches on this date.\n");
}

/* Adds one finished match to a player's totals */
static void updatePlayer(Profile list[], int *n, const char name[],
                          int age, int score, int otherScore)
{
    int i = findPlayer(list, *n, name);

    if (i == -1) {
        Profile empty = {0};
        if (*n == MAX_PLAYERS) {
            printf("Player list is full.\n");
            return;
        }
        i = *n;
        list[i] = empty;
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

static void savePlayers(const Profile list[], int n)
{
    int i;
    FILE *file = fopen("players.txt", "w");

    if (file == NULL) {
        printf("Could not save players.txt.\n");
        return;
    }
    for (i = 0; i < n; i++)
        fprintf(file, "%s|%d|%d|%d|%d|%d|%d\n", list[i].name, list[i].age,
                list[i].matches, list[i].wins, list[i].losses,
                list[i].draws, list[i].highest);
    fclose(file);
}

static void appendMatch(const Result *m)
{
    FILE *file = fopen("match_history.txt", "a");

    if (file == NULL) {
        printf("Could not save match_history.txt.\n");
        return;
    }
    fprintf(file, "%d|%s|%s|%s|%d|%s|%d\n", m->id, m->when, m->mode,
            m->p1, m->score1, m->p2, m->score2);
    fclose(file);
}
void recordMatch(const Game *g)
{
    Profile list[MAX_PLAYERS];
    Result m = {0};
    time_t now = time(NULL);
    int n;

    m.id = g->id;
    m.score1 = g->players[0].score;
    m.score2 = g->players[1].score;
    strftime(m.when, sizeof m.when, "%Y-%m-%d %H:%M:%S", localtime(&now));
    strcpy(m.mode, g->vsComputer ? "PvC" : "PvP");
    makeFullName(&g->players[0], m.p1);
    if (g->vsComputer)
        strcpy(m.p2, "Computer");
    else
        makeFullName(&g->players[1], m.p2);

    n = loadPlayers(list);
    updatePlayer(list, &n, m.p1, g->players[0].age, m.score1, m.score2);
    if (!g->vsComputer)      /* the computer has no profile */
        updatePlayer(list, &n, m.p2, g->players[1].age, m.score2, m.score1);
    savePlayers(list, n);
    appendMatch(&m);
}
