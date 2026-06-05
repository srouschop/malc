#include "common.h"


static char* read(char *input)
{
        return input;
}

static char* eval(char *input)
{
        return input;
}

static char* print(char *input)
{
        printf("%s",input);
        return input;
}

static void rep(char *input)
{
        char *read_str = read(input);
        char *eval_str = eval(read_str);
        print(eval_str);
        return;
}

static void repl(void)
{
        char *buf;
        size_t len = 2048;
        for(;;) {
                printf("user> ");
                getline(&buf, &len, stdin);
                rep(buf);
        }

        return;
}


int main(int argv, char *argc[])
{
        repl();
        return 0;
}
