#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define C "\033[96m"
#define G "\033[92m"
#define Y "\033[93m"
#define R "\033[91m"
#define X "\033[0m"

/* reads a line of any length; returns NULL at end of input */
static char *read_line(void) {
    size_t cap = 64, n = 0;
    char *s = malloc(cap);
    int c;
    while (s && (c = getchar()) != EOF && c != '\n') {
        if (c == '\r' || c == ' ') continue;
        if (n + 1 >= cap) {
            char *t = realloc(s, cap *= 2);
            if (!t) { free(s); return NULL; }
            s = t;
        }
        s[n++] = (char)c;
    }
    if (!s || (c == EOF && n == 0)) { free(s); return NULL; }
    s[n] = '\0';
    return s;
}

int main(void) {
    for (;;) {
        printf("\n" C "== XOR TRUTH CONVERTER ==" X "\n");
        printf(" 1) Binary -> Gray\n 2) Gray -> Binary\n 3) XOR truth table\n 0) Exit\n" Y "Choose: " X);
        char *m = read_line();
        if (!m) break;
        char mode = strlen(m) == 1 ? m[0] : '?';
        free(m);
        if (mode == '0') break;
        if (mode == '3') { puts(" A B | A^B\n 0 0 |  0\n 0 1 |  1\n 1 0 |  1\n 1 1 |  0"); continue; }
        if (mode != '1' && mode != '2') { puts(R "Invalid choice" X); continue; }

        printf("Enter bits: ");
        char *s = read_line();
        if (!s) break;
        size_t len = strlen(s);
        if (!len || strspn(s, "01") != len) { puts(R "Use only 0 and 1" X); free(s); continue; }

        printf(G "Result (%zu bits): ", len);
        int prev = 0;
        for (size_t i = 0; i < len; i++) {
            int bit = s[i] - '0', res = prev ^ bit;
            prev = mode == '1' ? bit : res;
            putchar('0' + res);
        }
        puts(X);
        free(s);
    }
    return 0;
}
