#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum ERROR_CODES {
        ERROR_READ,
        ERROR_EVAL,
        ERROR_PRINT,
        ERROR_UNKNOWN
} ERROR_CODES;

typedef enum TOK_TYPE {
        TOKEN_SYMBOL,
        TOKEN_ATOM,
        TOKEN_PLUS,
        TOKEN_MINUS,
        TOKEN_MUL,
        TOKEN_DIV,

        // ~@
        TOKEN_TILDEAT,

        // (), [], {}, `, ', ~, ^,  @
        TOKEN_OPEN_PAREN,
        TOKEN_CLOSE_PAREN,
        TOKEN_OPEN_BRACK,
        TOKEN_CLOSE_BRACK,
        TOKEN_OPEN_CUR,
        TOKEN_CLOSE_CUR,
        TOKEN_BACKTICK,
        TOKEN_QUOTE,
        TOKEN_TILDE,
        TOKEN_CARET,
        TOKEN_AT,

        TOKEN_ERROR
} TOK_TYPE;

typedef struct MalToken {
        TOK_TYPE token_type;
} MalToken;
