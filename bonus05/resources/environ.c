#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

extern char **environ;

#define MAX_ENTRIES 8
#define KEY_SIZE    32
#define VALUE_SIZE  64

typedef struct {
    int id;
    int flags;
    char key[KEY_SIZE];
    char value[VALUE_SIZE];
} vault_entry_t;

static vault_entry_t vault[MAX_ENTRIES];
static unsigned int vault_count = 0;

static void print_banner(void) {
    printf("\033[0;36m");
    puts("  [MATRIX] The environment holds secrets.");
    puts("  [ENVIRON] Variable vault v1.0");
    printf("\033[0m");
}

static void store_var(const char *key, const char *value) {
    if (vault_count > MAX_ENTRIES - 1)
        return;

    vault[vault_count].id = vault_count;
    vault[vault_count].flags = 0;
    strncpy(vault[vault_count].key, key, KEY_SIZE - 1);
    strncpy(vault[vault_count].value, value, VALUE_SIZE - 1);
    vault_count++;
}

static void init_vault(void) {
    char *val;

    val = getenv("PATH");
    store_var("PATH", val ? getenv("PATH") : "/usr/bin");

    val = getenv("HOME");
    store_var("HOME", val ? getenv("HOME") : "/root");

    val = getenv("TERM");
    store_var("TERM", val ? getenv("TERM") : "xterm");
}

static void info_leak(void) {
    printf("[ENVIRON] environ@: %p\n", (void *)environ);
    printf("[ENVIRON] vault@:   %p\n", (void *)vault);
}

static void lookup(const char *key) {
    unsigned int i;

    for (i = 0; i < vault_count; i++) {
        if (strncmp(vault[i].key, key, KEY_SIZE) == 0) {
            printf("[ENVIRON] %s=%s\n", vault[i].key, vault[i].value);
            return;
        }
    }
    puts("[ENVIRON] Key not found.");
}

static void trace_query(void) {
    char tag[64];

    printf("[ENVIRON] Trace tag: ");
    fflush(stdout);
    if (fgets(tag, 64, stdin) != NULL) {
        printf("[ENVIRON] Resolving ");
        printf(tag);
        fflush(stdout);
    }
}

static void handle_input(void) {
    char buf[88];
    unsigned int i;

    info_leak();

    printf("[ENVIRON] Query: ");
    fflush(stdout);
    gets(buf);

    if (strncmp(buf, "GET:", 4) == 0) {
        lookup(buf + 4);
    } else if (strncmp(buf, "LIST", 4) == 0) {
        for (i = 0; i < vault_count; i++) {
            printf("[ENVIRON] [%u] %s=%s\n", vault[i].id, vault[i].key, vault[i].value);
        }
    } else {
        puts("[ENVIRON] Unknown command.");
    }
}

int main(void) {
    init_vault();
    print_banner();
    trace_query();
    handle_input();
    return 0;
}