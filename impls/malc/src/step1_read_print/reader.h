#pragma once

#include "common.h"

#define MAX_TOKENS 4096

typedef struct Reader {
        MalToken *tokens;
        size_t pos;
} Reader;
