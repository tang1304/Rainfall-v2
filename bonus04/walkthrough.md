## Infos on the binary

```shell
bonus04@rainfall:~$ checksec matrix
[*] '/home/bonus04/matrix'
    Arch:       amd64-64-little
    RELRO:      No RELRO
    Stack:      No canary found
    NX:         NX enabled
    PIE:        No PIE (0x400000)
    SHSTK:      Enabled
    IBT:        Enabled
    Stripped:   No
```

Here, almost every protections we've had since the first levels are gone.

There is an unprotected `gets()` in `handle_input`, with a buffer of 112 bytes.
No canary to leak

```c
static void handle_input(void) {
    char buf[112];
    char key_buf[32];
    char val_buf[32];

    printf("[MATRIX] Command (GET/SET): ");
    fflush(stdout);
    gets(buf);
```

This is the simpliest case, we can just overflow to send our ROP chain
