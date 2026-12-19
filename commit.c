#include "minigit.h"

void commit_create(char msg[]) {
    if (stagedCount == 0) {
        printf("Nothing to commit.\n");
        return;
    }
    if (commitCount == MAX_COMMITS) {
        printf("Commit limit reached.\n");
        return;
    }

    // 1. Start as a full copy of the previous commit
    int parent = branches[current].head;
    struct Commit c = commits[parent];

    // 2. Apply staged files, first to last (FIFO)
    for (int i = 0; i < stagedCount; i++) {
        int position = find_file(c.files, c.fileCount, staged[i].name);
        if (position == -1) {              // new file: it goes at the end
            if (c.fileCount == MAX_FILES) {
                printf("Too many files in one commit.\n");
                return;
            }
            position = c.fileCount;
            c.fileCount++;
        }
        c.files[position] = staged[i];
    }

    // 3. PUSH: save it and make it the top of the stack
    strcpy(c.message, msg);
    c.parent = parent;
    commitCount++;
    commits[commitCount] = c;
    branches[current].head = commitCount;
    stagedCount = 0;                       // queue is now empty
    printf("[%s #%d] %s\n", branches[current].name, commitCount, msg);
}

// POP: step back to the older commit
void commit_undo(void) {
    int top = branches[current].head;
    if (top == 0) {
        printf("Nothing to undo on '%s'.\n", branches[current].name);
        return;
    }
    branches[current].head = commits[top].parent;
    printf("Undid commit #%d (%s) on '%s'.\n", top, commits[top].message, branches[current].name);
}

void history_log(void) {
    int id = branches[current].head;
    if (id == 0) printf("No commits yet.\n");
    while (id != 0) {
        printf("* #%d : %s\n", id, commits[id].message);
        id = commits[id].parent;
    }
}

void diff_commits(int id1, int id2) {
    if (id1 < 1 || id1 > commitCount || id2 < 1 || id2 > commitCount) {
        printf("Commit ID not found.\n");
        return;
    }
    struct Commit older = commits[id1];
    struct Commit newer = commits[id2];
    int changes = 0;

    // Look at each OLD file: is it gone, or different?
    for (int i = 0; i < older.fileCount; i++) {
        int j = find_file(newer.files, newer.fileCount, older.files[i].name);
        if (j == -1) {
            printf("- Removed: %s\n", older.files[i].name);
            changes = 1;
            continue;
        }
        if (!same(older.files[i].text, newer.files[j].text)) {
            printf("~ Modified %s: '%s' -> '%s'\n", older.files[i].name, older.files[i].text, newer.files[j].text);
            changes = 1;
        }
    }

    // Look at each NEW file: did it not exist before?
    for (int j = 0; j < newer.fileCount; j++) {
        int i = find_file(older.files, older.fileCount, newer.files[j].name);
        if (i == -1) {
            printf("+ Added: %s (%s)\n", newer.files[j].name, newer.files[j].text);
            changes = 1;
        }
    }

    if (changes == 0) printf("No differences.\n");
}
