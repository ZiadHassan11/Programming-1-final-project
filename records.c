#include <stdio.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "board.h"
#include "score.h"
#include "input.h"
#include "types.h"
#include "records.h"
#include <time.h>


static int sameName(const char *a, const char *b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == *b;
}

static Player *loadPlayers(int *count)
{
    FILE *f = fopen("players.txt", "r");
    Player *list = NULL, *tmp, p;
    char line[LINE_LEN];
    int cap = 0;

    *count = 0;
    if (f == NULL)
        return NULL;
    while (fgets(line, sizeof line, f)) {
        if (sscanf(line, "%159[^|]|%159[^|]|%159[^|]|%d|%d|%d|%d|%d|%d", p.first, p.middle, p.last, &p.age, &p.matches,
                   &p.wins, &p.losses, &p.draws, &p.highest) != 9)
            continue;
        if (*count == cap) {
            cap = cap ? cap * 2 : 16;
            tmp = realloc(list, cap * sizeof *list);
            if (tmp == NULL)
                break;
            list = tmp;
        }
        list[(*count)++] = p;
    }
    fclose(f);
    return list;
}

static Match *loadMatches(int *count)
{
    FILE *f = fopen("match_history.txt", "r");
    Match *list = NULL, *tmp, m;
    char line[LINE_LEN];
    int cap = 0;

    *count = 0;
    if (f == NULL)
        return NULL;
    while (fgets(line, sizeof line, f)) {
        if (sscanf(line, "%d|%19[^|]|%3[^|]|%159[^|]|%d|%159[^|]|%d|%d", &m.id, m.when,
                   m.mode, m.p1, &m.score1, m.p2, &m.score2, &m.outcome) != 8)
            continue;
        if (*count == cap) {
            cap = cap ? cap * 2 : 16;
            tmp = realloc(list, cap * sizeof *list);
            if (tmp == NULL)
                break;
            list = tmp;
        }
        list[(*count)++] = m;
    }
    fclose(f);
    return list;
}

static int ranksBefore(const Player *a, const Player *b)
{
    if (a->highest != b->highest)
        return a->highest > b->highest;
    return a->wins > b->wins;
}

static void sortPlayers(Player *list, int n)
{
    for (int i = 1; i < n; i++) {
        Player key = list[i];
        int j = i - 1;
        while (j >= 0 && ranksBefore(&key, &list[j])) {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = key;
    }
}

static void sortMatches(Match *list, int n, int oldestFirst)
{
    for (int i = 1; i < n; i++) {
        Match key = list[i];
        int j = i - 1;
        while (j >= 0 && (oldestFirst ? strcmp(key.when, list[j].when) < 0
                                      : strcmp(key.when, list[j].when) > 0)) {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = key;
    }
}

static void printMatch(const Match *m)
{
    const char *result = m->outcome == 1 ? "Player 1 Win"
                       : m->outcome == 2 ? "Player 2 Win" : "Draw";
    printf("#%d | %s | %s | %s (%d) vs %s (%d) | %s\n", m->id, m->when, m->mode,
           m->p1, m->score1, m->p2, m->score2, result);
}

void showLeaderboard(void)
{
    int n;
    Player *list = loadPlayers(&n);

    if (n == 0) {
        printf("No players recorded yet.\n");
    } else {
        sortPlayers(list, n);
        printf("\n%-5s %-30s %-8s %-12s %s\n", "Rank", "Player", "Highest", "W-L-D", "Played");
        for (int i = 0; i < n; i++) {
            char wld[40];
            snprintf(wld, sizeof wld, "%d-%d-%d", list[i].wins, list[i].losses, list[i].draws);
            printf("%-5d %-30s %-8d %-12s %d\n", i + 1, list[i].first,
                   list[i].highest, wld, list[i].matches);
        }
    }
    free(list);
}

void searchPlayer(void)
{
    char name[NAME_LEN];
    int np, nm, i, found = 0;
    Player *players;
    Match *matches;

    printf("Enter player full name: ");
    if (!readLine(name, sizeof name) || name[0] == '\0') {
        printf("Name cannot be empty.\n");
        return;
    }
    players = loadPlayers(&np);
    for (i = 0; i < np && !sameName(players[i].first, name); i++)
        ;
    if (i == np) {
        printf("Player not found.\n");
        free(players);
        return;
    }
    printf("\n%s (Age %d)\nHighest: %d | Played: %d | W-L-D: %d-%d-%d\n",
           players[i].first, players[i].age, players[i].highest, players[i].matches,
           players[i].wins, players[i].losses, players[i].draws);

    matches = loadMatches(&nm);
    sortMatches(matches, nm, 1);
    for (i = 0; i < nm; i++)
        if (sameName(matches[i].p1, name) || sameName(matches[i].p2, name)) {
            printMatch(&matches[i]);
            found = 1;
        }
    if (!found)
        printf("No matches recorded.\n");
    free(players);
    free(matches);
}

void showHighestScore(void)
{
    int n, best = 0;
    Match *list = loadMatches(&n);

    if (n == 0) {
        printf("No matches recorded yet.\n");
        free(list);
        return;
    }
    for (int i = 0; i < n; i++) {
        if (list[i].score1 > best)
            best = list[i].score1;
        if (list[i].score2 > best)
            best = list[i].score2;
    }
    printf("\nHighest score: %d\n", best);
    for (int i = 0; i < n; i++) {
        if (list[i].score1 == best)
            printf("%s | Game #%d | Opponent: %s | %s\n",
                   list[i].p1, list[i].id, list[i].p2, list[i].when);
        if (list[i].score2 == best)
            printf("%s | Game #%d | Opponent: %s | %s\n",
                   list[i].p2, list[i].id, list[i].p1, list[i].when);
    }
    free(list);
}

static int makeDateKey(const char *input, char *key, int size)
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
    snprintf(key, size, "%04d-%02d-%02d", y, m, d);
    return 1;
}

void showRecentMatches(void)
{
    int n, found = 0;
    char input[32], key[32];
    Match *list = loadMatches(&n);

    if (n == 0) {
        printf("No matches recorded yet.\n");
        free(list);
        return;
    }
    sortMatches(list, n, 0);
    printf("\nLast 5 matches:\n");
    for (int i = 0; i < n && i < 5; i++)
        printMatch(&list[i]);

    printf("\nFilter by date (DD/MM/YYYY), or press Enter to go back: ");
    if (readLine(input, sizeof input) && input[0] != '\0') {
        if (!makeDateKey(input, key, sizeof key)) {
            printf("Invalid date.\n");
        } else {
            for (int i = 0; i < n; i++)
                if (strncmp(list[i].when, key, 10) == 0) {
                    printMatch(&list[i]);
                    found = 1;
                }
            if (!found)
                printf("No matches on this date.\n");
        }
    }
    free(list);
}

static int findPlayer(const Player *list, int n, const char *name)
{
    for (int i = 0; i < n; i++)
        if (sameName(list[i].first, name))
            return i;
    return -1;
}

static int updatePlayer(Player **list, int *n, const char *name, int age,
                        int score, int result)
{
    int i = findPlayer(*list, *n, name);
    Player *p;

    if (i < 0) {
        Player *tmp = realloc(*list, (*n + 1) * sizeof **list);
        if (tmp == NULL)
            return 0;
        *list = tmp;
        i = (*n)++;
        memset(&tmp[i], 0, sizeof tmp[i]);
        snprintf(tmp[i].first, NAME_LEN, "%s", name);
    }
    p = &(*list)[i];
    p->age = age;
    p->matches++;
    p->wins += result > 0;
    p->losses += result < 0;
    p->draws += result == 0;
    if (score > p->highest)
        p->highest = score;
    return 1;
}

static int savePlayers(const Player *list, int n)
{
    FILE *f = fopen("players.txt", "w");
    if (f == NULL)
        return 0;
    for (int i = 0; i < n; i++)
        fprintf(f, "%s|%s|%s|%d|%d|%d|%d|%d|%d\n", list[i].first, list[i].middle, list[i].last, list[i].age,
                list[i].matches, list[i].wins, list[i].losses, list[i].draws,
                list[i].highest);
    return fclose(f) == 0;
}

static int appendMatch(const Match *m)
{
    FILE *f = fopen("match_history.txt", "a");
    if (f == NULL)
        return 0;
    fprintf(f, "%d|%s|%s|%s|%d|%s|%d|%d\n", m->id, m->when, m->mode, m->p1,
            m->score1, m->p2, m->score2, m->outcome);
    return fclose(f) == 0;
}

int recordMatch(int id, const char *mode, const char *p1, int age1, int score1,
                const char *p2, int age2, int score2)
{
    Match m = {0};
    Player *list;
    time_t now = time(NULL);
    int n, ok, result = (score1 > score2) - (score1 < score2);

    m.id = id;
    m.score1 = score1;
    m.score2 = score2;
    m.outcome = result > 0 ? 1 : result < 0 ? 2 : 0;
    strftime(m.when, sizeof m.when, "%Y-%m-%d %H:%M:%S", localtime(&now));
    snprintf(m.mode, sizeof m.mode, "%s", mode);
    snprintf(m.p1, sizeof m.p1, "%s", p1);
    snprintf(m.p2, sizeof m.p2, "%s", p2);

    list = loadPlayers(&n);
    ok = updatePlayer(&list, &n, m.p1, age1, score1, result)
         && updatePlayer(&list, &n, m.p2, age2, score2, -result)
         && appendMatch(&m)
         && savePlayers(list, n);
    free(list);
    return ok;
}

void queriesMenu(void)
{
    char choice[8];

    for (;;) {
        printf("\n1) Leaderboard\n2) Search player\n3) Highest score\n"
               "4) Recent matches\n0) Back\nChoice: ");
        if (!readLine(choice, sizeof choice) || strcmp(choice, "0") == 0)
            return;
        if (strcmp(choice, "1") == 0)
            showLeaderboard();
        else if (strcmp(choice, "2") == 0)
            searchPlayer();
        else if (strcmp(choice, "3") == 0)
            showHighestScore();
        else if (strcmp(choice, "4") == 0)
            showRecentMatches();
        else
            printf("Invalid choice.\n");
    }
}

