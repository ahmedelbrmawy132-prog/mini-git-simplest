#ifndef MINIGIT_H
#define MINIGIT_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LEN          100
#define MAX_FILES    10
#define MAX_BRANCHES 10
#define MAX_COMMITS  50

struct File {
    char name[LEN];
    char text[LEN];
};

struct Commit {
    char message[LEN];
    int parent;                    // ID of the older commit (0 = none)
    struct File files[MAX_FILES];
    int fileCount;
};

struct Branch {
    char name[LEN];
    int head;                      // ID of the newest commit (0 = none)
};

// "extern" = shared by all files. They are created once, in staging.c
extern int initialized;
extern struct File staged[MAX_FILES];               // QUEUE
extern int stagedCount;
extern struct Commit commits[MAX_COMMITS + 1];      // commit #3 is commits[3]
extern int commitCount;
extern struct Branch branches[MAX_BRANCHES];
extern int branchCount;
extern int current;                                 // index of active branch

int  same(char a[], char b[]);
int  find_file(struct File list[], int count, char name[]);
int  find_branch(char name[]);

void repo_init(void);
void repo_status(void);
void staging_add(char name[], char text[]);
void staging_unstage(char name[]);

void commit_create(char msg[]);
void commit_undo(void);
void history_log(void);
void diff_commits(int id1, int id2);

void branch_create(char name[]);
void branch_list(void);
void checkout_branch(char name[]);

#endif
