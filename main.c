#include "minigit.h"

static void print_help(void) {
    printf("Commands:\n"
           "  init                    Initialize repo on 'main'\n"
           "  add <file> <content>    Stage a file (Queue enqueue)\n"
           "  unstage <file>          Remove a file from staging\n"
           "  status                  Show branch, HEAD, and staged files\n"
           "  commit -m <message>     Save snapshot (Queue dequeue + Stack push)\n"
           "  undo                    Undo latest commit (Stack pop)\n"
           "  branch <name>           Create a new branch\n"
           "  branches                List all branches\n"
           "  checkout <name>         Switch to a branch\n"
           "  log                     Show commit history\n"
           "  diff <id1> <id2>        Compare two commits (e.g. diff 1 2)\n"
           "  help                    Show this list\n"
           "  exit                    Free memory and quit\n");
}

int main(void) {
    char line[512];

    printf("Mini-Git ready. Type 'help' for commands.\n");
    while (1) {
        printf("minigit > ");
        if (fgets(line, 512, stdin) == NULL) break;

        // Split "add notes.txt hello world" into: add | notes.txt | hello world
        char cmd[LEN] = "", first[LEN] = "", rest[LEN] = "";
        int parts = sscanf(line, "%99s %99s %99[^\r\n]", cmd, first, rest);
        if (parts < 1) continue;

        if (same(cmd, "exit")) break;
        else if (same(cmd, "help"))     print_help();
        else if (same(cmd, "init"))     repo_init();
        else if (!initialized)          printf("Run 'init' first.\n");
        else if (same(cmd, "status"))   repo_status();
        else if (same(cmd, "undo"))     commit_undo();
        else if (same(cmd, "log"))      history_log();
        else if (same(cmd, "branches")) branch_list();
        else if (same(cmd, "add")) {
            if (parts < 2) printf("Usage: add <file> <content>\n");
            else staging_add(first, rest);
        }
        else if (same(cmd, "unstage")) {
            if (parts < 2) printf("Usage: unstage <file>\n");
            else staging_unstage(first);
        }
        else if (same(cmd, "branch")) {
            if (parts < 2) printf("Usage: branch <name>\n");
            else branch_create(first);
        }
        else if (same(cmd, "checkout")) {
            if (parts < 2) printf("Usage: checkout <name>\n");
            else checkout_branch(first);
        }
        else if (same(cmd, "commit")) {
            if (parts < 3 || !same(first, "-m")) printf("Usage: commit -m <message>\n");
            else commit_create(rest);
        }
        else if (same(cmd, "diff")) {
            if (parts < 3) printf("Usage: diff <id1> <id2>\n");
            else diff_commits(atoi(first), atoi(rest));
        }
        else printf("Unknown command. Type 'help' for commands.\n");
    }
    return 0;
}
