#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONNS 8

typedef struct {
    unsigned int id;        // offset 0x00
    unsigned int port;      // offset 0x04 (+ 4)
    unsigned int active;    // offset 0x08 (+ 8)
    char hostname[32];      // offset 0x0c (+ 12)
    void (*disconnect)(unsigned int); // offset 0x30 (+ 48)
} connection_t;             // total size: 0x38 (56 bytes)

connection_t conns[MAX_CONNS];
unsigned int conn_count;

void disconnect_default(unsigned int id) {
    printf("[SENDAI] Connection %u closed.\n", id);
}

void init_connections(void) {
    for (unsigned int i = 0; i < 8; i++) {
        conns[i].id = i;
        conns[i].active = 0;
        conns[i].disconnect = disconnect_default;
        snprintf(conns[i].hostname, 32, "node-%04x.sprawl.net", i * 0x1337);
        conns[i].port = i * 13 + 0x400;
    }
}

void print_banner(void) {
    printf("\033[0;34m");
    puts("  [SENDAI] Connection broker online.");
    puts("  [SENDAI] Ono-Sendai routing layer v5.0");
    printf("\033[0m");
}

void info_leak(void) {
    printf("[SENDAI] disconnect@binary: %p\n", disconnect_default);
}

void handle_command(void) {
    char cmd[64];
    char data[128];
    unsigned int idx;

    while (1) {
        info_leak();

        printf("[SENDAI] Command: ");
        fflush(stdout);

        if (fgets(cmd, 64, stdin) == NULL)
            break;

        cmd[strcspn(cmd, "\n")] = '\0';

        if (strncmp(cmd, "CONNECT:", 8) == 0) {
            idx = (unsigned int)strtoul(cmd + 8, NULL, 10);
            if (idx > 7)
                continue;
            conns[idx].active = 1;
            printf("[SENDAI] Connected to %s:%u\n", conns[idx].hostname, conns[idx].port);

        } else if (strncmp(cmd, "SEND:", 5) == 0) {
            idx = (unsigned int)strtoul(cmd + 5, NULL, 10);
            if (idx > 7)
                continue;
            if (conns[idx].active == 0)
                continue;
            printf("[SENDAI] Data for conn %u: ", idx);
            fflush(stdout);
            gets(data);
            printf("[SENDAI] Sent: ");
            printf(data);
            putchar('\n');

        } else if (strncmp(cmd, "DISCONNECT:", 11) == 0) {
            idx = (unsigned int)strtoul(cmd + 11, NULL, 10);
            if (idx > 7)
                continue;
            conns[idx].disconnect(idx);

        } else if (strncmp(cmd, "QUIT", 4) == 0) {
            break;

        } else {
            puts("[SENDAI] Unknown command.");
        }
    }
}

int main(void) {
    init_connections();
    print_banner();
    handle_command();
    return 0;
}