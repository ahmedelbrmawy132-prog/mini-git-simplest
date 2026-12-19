#include "minigit.h"

int find_branch(char name[]) {
    for (int i = 0; i < branchCount; i++) {
        if (same(branches[i].name, name)) return i;
    }
    return -1;
}

void branch_create(char name[]) {
    if (find_branch(name) != -1) {
        printf("Branch '%s' already exists.\n", name);
        return;
    }
    if (branchCount == MAX_BRANCHES) {
        printf("Branch limit reached.\n");
        return;
    }
    strcpy(branches[branchCount].name, name);
    branches[branchCount].head = branches[current].head;
    branchCount++;
    printf("Created branch '%s'.\n", name);
}

void branch_list(void) {
    for (int i = 0; i < branchCount; i++) {
        if (i == current) printf("* %s\n", branches[i].name);
        else              printf("  %s\n", branches[i].name);
    }
}

void checkout_branch(char name[]) {
    int i = find_branch(name);
    if (i == -1) {
        printf("Branch '%s' not found.\n", name);
        return;
    }
    current = i;
    printf("Switched to branch '%s'.\n", name);
}
