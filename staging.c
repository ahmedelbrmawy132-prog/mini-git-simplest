#include "minigit.h"

int initialized = 0;
struct File staged[MAX_FILES];
int stagedCount = 0;
struct Commit commits[MAX_COMMITS + 1];
int commitCount = 0;
struct Branch branches[MAX_BRANCHES];
int branchCount = 0;
int current = 0;

// Are two strings equal?
int same(char a[], char b[]) {
    return strcmp(a, b) == 0;
}

// Position of the file in the array, or -1 if it isn't there
int find_file(struct File list[], int count, char name[]) {
    for (int i = 0; i < count; i++) {
        if (same(list[i].name, name)) return i;
    }
    return -1;
}

// ENQUEUE: put the file at the end of the array
void staging_add(char name[], char text[]) {
    int i = find_file(staged, stagedCount, name);
    if (i != -1) {
        strcpy(staged[i].text, text);
        printf("Updated '%s' in staging.\n", name);
        return;
    }
    if (stagedCount == MAX_FILES) {
        printf("Staging is full.\n");
        return;
    }
    strcpy(staged[stagedCount].name, name);
    strcpy(staged[stagedCount].text, text);
    stagedCount++;
    printf("Added '%s' to staging.\n", name);
}

void staging_unstage(char name[]) {
    int position = find_file(staged, stagedCount, name);
    if (position == -1) {
        printf("File '%s' not found in staging.\n", name);
        return;
    }
    // Slide every later file one step left to close the gap
    for (int i = position; i < stagedCount - 1; i++) {
        staged[i] = staged[i + 1];
    }
    stagedCount--;
    printf("Unstaged '%s'.\n", name);
}

void repo_init(void) {
    if (initialized) {
        printf("Already initialized.\n");
        return;
    }
    strcpy(branches[0].name, "main");
    branches[0].head = 0;
    branchCount = 1;
    current = 0;
    initialized = 1;
    printf("Initialized repository on branch 'main'.\n");
}

void repo_status(void) {
    int head = branches[current].head;
    printf("On branch: %s\n", branches[current].name);
    if (head == 0) printf("HEAD: (no commits yet)\n");
    else           printf("HEAD: #%d (%s)\n", head, commits[head].message);

    printf("Staged files:\n");
    if (stagedCount == 0) printf("  (none)\n");
    for (int i = 0; i < stagedCount; i++) {
        printf("  - %s\n", staged[i].name);
    }
}
