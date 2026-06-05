#pragma once

#include "common.h"
#include <termios.h>
#include <unistd.h>

char *mal_readline(const char *prompt);
void  mal_add_history(const char *line);
