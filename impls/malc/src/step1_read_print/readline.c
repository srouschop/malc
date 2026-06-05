#include "readline.h"

#define BUF_SIZE    2048
#define HISTORY_MAX 100

static char *history[HISTORY_MAX];
static int   history_len = 0;

void mal_add_history(const char *line) {
    if (!line || !*line) return;
    if (history_len == HISTORY_MAX) {
        free(history[0]);
        memmove(history, history + 1, (HISTORY_MAX - 1) * sizeof(char *));
        history_len--;
    }
    history[history_len++] = strdup(line);
}

char *mal_readline(const char *prompt) {
    struct termios orig, raw;
    tcgetattr(STDIN_FILENO, &orig);
    raw = orig;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 1; raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);

    static char buf[BUF_SIZE];
    int len    = 0;
    int hist_i = history_len;

    fputs(prompt, stdout);
    fflush(stdout);

    for (;;) {
        unsigned char c;
        read(STDIN_FILENO, &c, 1);

        if (c == '\r' || c == '\n') {
            buf[len] = '\0';
            write(STDOUT_FILENO, "\r\n", 2);
            break;

        } else if (c == 127 || c == 8) {           /* backspace */
            if (len > 0) { len--; write(STDOUT_FILENO, "\b \b", 3); }

        } else if (c == '\x1b') {                  /* escape: read arrow key */
            unsigned char seq[2];
            read(STDIN_FILENO, &seq[0], 1);
            read(STDIN_FILENO, &seq[1], 1);
            if (seq[0] != '[') continue;

            if      (seq[1] == 'A' && hist_i > 0)           hist_i--;
            else if (seq[1] == 'B' && hist_i < history_len) hist_i++;
            else continue;

            /* erase current input and replace with history entry */
            for (int i = 0; i < len; i++) write(STDOUT_FILENO, "\b \b", 3);
            len = hist_i < history_len ? strlen(history[hist_i]) : 0;
            if (len) memcpy(buf, history[hist_i], len);
            write(STDOUT_FILENO, buf, len);

        } else if (c >= 32 && c < 127 && len < BUF_SIZE - 1) {
            buf[len++] = c;
            write(STDOUT_FILENO, &c, 1);
        }
    }

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig);
    return buf;
}
