#include "common.h"
#include "readline.h"


static char *READ(char *input)
{
        return input;
}

static char *EVAL(char *input)
{
        return input;
}

static char *PRINT(char *input)
{
        printf("%s\n", input);
        return input;
}

static void rep(char *input)
{
        char *read_str = READ(input);
        char *eval_str = EVAL(read_str);
        PRINT(eval_str);
}

static void repl(void)
{
        char *line;
        for (;;) {
                line = mal_readline("user> ");
                if (!line) return;
                if (*line) mal_add_history(line);
                rep(line);
        }
}


int main(int argv, char *argc[])
{
        repl();
        return 0;
}
