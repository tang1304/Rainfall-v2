#include <stdio.h>
#include <string.h>

#define MAX_ENTRIES 16
#define KEY_SIZE    32
#define VALUE_SIZE  32

typedef struct {
    int id;
    int hash;
    char key[KEY_SIZE];
    char value[VALUE_SIZE];
} Entry;

static Entry table[MAX_ENTRIES];
static int entry_count = 0;

static unsigned int djb2(const char *str) {
    unsigned int hash = 5381;
    while (*str) {
        hash = (hash << 5) + hash ^ (unsigned char)*str;
        str++;
    }
    return hash;
}

static void init_table(void) {
    memset(table, 0, sizeof(table));
    for (unsigned int i = 0; i <= 3; i++) {
        table[i].id = i;
        snprintf(table[i].key, KEY_SIZE, "KEY_%04x", i * 0xdead);
        snprintf(table[i].value, VALUE_SIZE, "VAL_%04x", i * 0xbeef);
        table[i].hash = djb2(table[i].key);
        entry_count++;
    }
}

static void print_banner(void) {
    printf("\033[0;36m");
    puts("  [MATRIX] The cyberspace awaits.");
    puts("  [MATRIX] Key-value store v3.1");
    printf("\033[0m");
}

static void lookup(const char *key) {
    unsigned int h = djb2(key);
    for (unsigned int i = 0; i < entry_count; i++) {
        if (table[i].hash == h && strncmp(table[i].key, key, KEY_SIZE) == 0) {
            printf("[MATRIX] Found: %s => %s\n", table[i].key, table[i].value);
            return;
        }
    }
    puts("[MATRIX] Key not found.");
}

static void insert(const char *key, const char *value) {
    if (entry_count >= MAX_ENTRIES)
        return;
    table[entry_count].id = entry_count;
    strncpy(table[entry_count].key, key, KEY_SIZE - 1);
    strncpy(table[entry_count].value, value, KEY_SIZE - 1);
    table[entry_count].hash = djb2(key);
    entry_count++;
    printf("[MATRIX] Inserted: %s\n", key);
}

static void handle_input(void) {
    char buf[112];
    char key_buf[32];
    char val_buf[32];

    printf("[MATRIX] Command (GET/SET): ");
    fflush(stdout);
    gets(buf);

    if (strncmp(buf, "GET:", 4) == 0) {
        strncpy(key_buf, buf + 4, KEY_SIZE - 1);
        lookup(key_buf);
    } else if (strncmp(buf, "SET:", 4) == 0) {
        char *sep = strchr(buf + 4, ':');
        if (sep == NULL)
            return;
        *sep = '\0';
        strncpy(key_buf, buf + 4, KEY_SIZE - 1);
        strncpy(val_buf, sep + 1, KEY_SIZE - 1);
        insert(key_buf, val_buf);
    } else {
        puts("[MATRIX] Unknown command.");
    }
}

int main(void) {
    init_table();
    print_banner();
    handle_input();
    return 0;
}