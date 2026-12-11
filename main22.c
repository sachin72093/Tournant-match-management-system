/*
 * main.c
 * Tournament Match Management System  (DSA Project in C)
 * Concept : Binary Tree (BST) - Insertion & Traversals
 *
 * Menu driven program. All tree logic lives in tournament.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "tournament.h"

/* ====================================================================
 *  Safe input helpers
 * ==================================================================== */

static void readLine(const char *prompt, char *buf, size_t size)
{
    printf("%s", prompt);
    if (!fgets(buf, (int)size, stdin)) {
        printf("\nInput closed. Exiting...\n");
        exit(0);
    }
    if (strchr(buf, '\n') == NULL) {           /* line was too long: flush */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
    buf[strcspn(buf, "\r\n")] = '\0';
}

static void trim(char *s)
{
    char *start = s;
    size_t n;

    while (isspace((unsigned char)*start)) start++;
    if (start != s) memmove(s, start, strlen(start) + 1);

    n = strlen(s);
    while (n > 0 && isspace((unsigned char)s[n - 1])) s[--n] = '\0';
}

static int readInt(const char *prompt, int min, int max)
{
    char buf[32], *end;
    long v;

    while (1) {
        readLine(prompt, buf, sizeof(buf));
        trim(buf);
        if (buf[0] == '\0') {
            printf("  Input cannot be empty.\n");
            continue;
        }
        v = strtol(buf, &end, 10);
        if (*end != '\0' || v < min || v > max) {
            printf("  Please enter a number between %d and %d.\n", min, max);
            continue;
        }
        return (int)v;
    }
}

static void readText(const char *prompt, char *buf, size_t size, int allowEmpty)
{
    while (1) {
        readLine(prompt, buf, size);
        trim(buf);
        if (buf[0] != '\0' || allowEmpty) return;
        printf("  This field cannot be empty.\n");
    }
}

static int readYesNo(const char *prompt)
{
    char buf[8];
    while (1) {
        readLine(prompt, buf, sizeof(buf));
        trim(buf);
        if (tolower((unsigned char)buf[0]) == 'y') return 1;
        if (tolower((unsigned char)buf[0]) == 'n') return 0;
        printf("  Please type y or n.\n");
    }
}

/* ====================================================================
 *  Menu actions
 * ==================================================================== */

static Match *addMatch(Match *root)
{
    char teamA[NAME_LEN], teamB[NAME_LEN], date[DATE_LEN], venue[NAME_LEN];
    int id, inserted;
    Match *node;

    id = readInt("Enter Match ID (1-9999): ", 1, 9999);
    if (searchMatch(root, id) != NULL) {
        printf("  Match ID %d already exists!\n", id);
        return root;
    }

    readText("Team A name        : ", teamA, sizeof(teamA), 0);
    do {
        readText("Team B name        : ", teamB, sizeof(teamB), 0);
        if (strcmp(teamA, teamB) == 0)
            printf("  A team cannot play against itself!\n");
    } while (strcmp(teamA, teamB) == 0);
    readText("Date (DD-MM-YYYY)  : ", date,  sizeof(date),  1);
    readText("Venue              : ", venue, sizeof(venue), 1);

    node = createMatch(id, teamA, teamB, date, venue);
    if (node == NULL) return root;

    root = insertMatch(root, node, &inserted);
    if (inserted)
        printf("  Match %d added successfully.\n", id);
    else {
        free(node);
        printf("  Could not add the match.\n");
    }
    return root;
}

static void enterResult(Match *root)
{
    int id, sa, sb;
    Match *m;

    id = readInt("Enter Match ID: ", 1, 9999);
    m = searchMatch(root, id);
    if (m == NULL) {
        printf("  Match %d not found.\n", id);
        return;
    }
    printf("  %s vs %s\n", m->teamA, m->teamB);
    sa = readInt("  Score of first team  : ", 0, 999);
    sb = readInt("  Score of second team : ", 0, 999);
    updateResult(root, id, sa, sb);
    printf("  Result saved.\n");
}

static void findById(Match *root)
{
    int id = readInt("Enter Match ID to search: ", 1, 9999);
    Match *m = searchMatch(root, id);

    if (m == NULL) {
        printf("  Match %d not found.\n", id);
        return;
    }
    printf("\n  Match found!\n");
    printf("  ID     : %d\n", m->matchId);
    printf("  Teams  : %s vs %s\n", m->teamA, m->teamB);
    printf("  Date   : %s\n", m->date);
    printf("  Venue  : %s\n", m->venue);
    if (m->played)
        printf("  Score  : %d - %d\n", m->scoreA, m->scoreB);
    else
        printf("  Status : Not played yet\n");
}

static void findByTeam(Match *root)
{
    char team[NAME_LEN];
    int found;

    readText("Enter team name: ", team, sizeof(team), 0);
    searchByTeam(root, team, &found);
    if (found == 0)
        printf("  No match found for team \"%s\".\n", team);
    else
        printf("  %d match(es) found.\n", found);
}

static Match *removeMatch(Match *root)
{
    int id = readInt("Enter Match ID to delete: ", 1, 9999);
    int deleted = 0;

    if (!readYesNo("  Are you sure? (y/n): ")) {
        printf("  Cancelled.\n");
        return root;
    }
    root = deleteMatch(root, id, &deleted);
    if (deleted) printf("  Match %d deleted.\n", id);
    else         printf("  Match %d not found.\n", id);
    return root;
}

static void showStatistics(Match *root)
{
    int total = countMatches(root);
    int played = countPlayed(root);
    Match *lo = minMatch(root), *hi = maxMatch(root);

    printf("\n  ----- Tournament Statistics -----\n");
    printf("  Total matches    : %d\n", total);
    printf("  Matches played   : %d\n", played);
    printf("  Matches pending  : %d\n", total - played);
    printf("  Height of tree   : %d\n", treeHeight(root));
    if (lo && hi) {
        printf("  Smallest Match ID: %d (leftmost node)\n", lo->matchId);
        printf("  Largest Match ID : %d (rightmost node)\n", hi->matchId);
    }
}

static Match *loadDemoData(Match *root)
{
    struct { int id; const char *a, *b, *date, *venue; int sa, sb, played; }
    demo[] = {
        {50, "India",   "Australia", "05-01-2027", "Mumbai", 2, 1, 1},
        {30, "England", "Pakistan",  "06-01-2027", "London", 1, 1, 1},
        {70, "Brazil",  "Argentina", "07-01-2027", "Rio",    0, 2, 1},
        {20, "Germany", "France",    "08-01-2027", "Berlin", 3, 2, 1},
        {40, "Spain",   "Italy",     "09-01-2027", "Madrid", 0, 0, 0},
        {60, "Japan",   "Korea",     "10-01-2027", "Tokyo",  0, 0, 0},
        {80, "India",   "England",   "11-01-2027", "Delhi",  0, 0, 0}
    };
    int i, ok, n = (int)(sizeof(demo) / sizeof(demo[0]));

    if (root != NULL) {
        if (!readYesNo("  This will replace current data. Continue? (y/n): "))
            return root;
        freeTree(root);
        root = NULL;
    }

    for (i = 0; i < n; i++) {
        Match *m = createMatch(demo[i].id, demo[i].a, demo[i].b,
                               demo[i].date, demo[i].venue);
        if (m == NULL) continue;
        root = insertMatch(root, m, &ok);
        if (!ok) { free(m); continue; }
        if (demo[i].played)
            updateResult(root, demo[i].id, demo[i].sa, demo[i].sb);
    }
    printf("  %d demo matches loaded.\n", n);
    return root;
}

static void printMenu(void)
{
    printf("\n==========================================================\n");
    printf("      TOURNAMENT MATCH MANAGEMENT SYSTEM  (Binary Tree)\n");
    printf("==========================================================\n");
    printf("  1.  Add (insert) a match\n");
    printf("  2.  Enter / update match result\n");
    printf("  3.  Search match by ID\n");
    printf("  4.  Search matches by team\n");
    printf("  5.  Delete a match\n");
    printf("  ---------------- Traversals ----------------\n");
    printf("  6.  Inorder     (sorted by Match ID)\n");
    printf("  7.  Preorder    (Root-Left-Right)\n");
    printf("  8.  Postorder   (Left-Right-Root)\n");
    printf("  9.  Level order (BFS)\n");
    printf("  ---------------- Reports ------------------\n");
    printf("  10. Points table\n");
    printf("  11. Tournament statistics\n");
    printf("  12. Show tree structure\n");
    printf("  ---------------- Data ---------------------\n");
    printf("  13. Save to file\n");
    printf("  14. Load from file\n");
    printf("  15. Load demo data\n");
    printf("  0.  Exit\n");
    printf("----------------------------------------------------------\n");
}

/* ====================================================================
 *  main
 * ==================================================================== */

int main(void)
{
    Match *root = NULL;
    int choice;

    /* Auto-load previous data if the file exists */
    root = loadMatches(DATA_FILE);
    if (root != NULL)
        printf("Previous data loaded: %d match(es) from %s\n",
               countMatches(root), DATA_FILE);

    do {
        printMenu();
        choice = readInt("Enter your choice: ", 0, 15);
        printf("\n");

        switch (choice) {
        case 1:  root = addMatch(root);              break;
        case 2:  enterResult(root);                  break;
        case 3:  findById(root);                     break;
        case 4:  findByTeam(root);                   break;
        case 5:  root = removeMatch(root);           break;
        case 6:  inorder(root);                      break;
        case 7:  preorder(root);                     break;
        case 8:  postorder(root);                    break;
        case 9:  levelOrder(root);                   break;
        case 10: showStandings(root);                break;
        case 11: showStatistics(root);               break;
        case 12: printTreeShape(root);               break;
        case 13:
            if (saveMatches(root, DATA_FILE))
                printf("  Saved %d match(es) to %s\n",
                       countMatches(root), DATA_FILE);
            else
                printf("  Error: could not write %s\n", DATA_FILE);
            break;
        case 14: {
            Match *loaded = loadMatches(DATA_FILE);
            if (loaded == NULL) {
                printf("  No saved data found in %s\n", DATA_FILE);
            } else {
                freeTree(root);
                root = loaded;
                printf("  Loaded %d match(es).\n", countMatches(root));
            }
            break;
        }
        case 15: root = loadDemoData(root);          break;
        case 0:
            if (readYesNo("Save data before exit? (y/n): ")) {
                if (saveMatches(root, DATA_FILE))
                    printf("  Data saved to %s\n", DATA_FILE);
                else
                    printf("  Error: could not write %s\n", DATA_FILE);
            }
            printf("Thank you for using the system. Goodbye!\n");
            break;
        }
    } while (choice != 0);

    freeTree(root);        /* release all allocated memory */
    return 0;
}
