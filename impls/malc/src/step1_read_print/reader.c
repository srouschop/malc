#include "reader.h"

void init_reader(Reader *reader)
{
        reader->tokens = NULL;
        reader->pos = 0;
}

static MalToken next(Reader *reader)
{
        return reader->tokens[reader->pos++];
}

static MalToken peek(Reader *reader)
{
        return reader->tokens[reader->pos];
}

static size_t skip_whitespace(char *src, size_t index)
{
        for(;;) {
                switch(src[index]) {
                        case '\n':
                        case '\t':
                        case ' ':
                        case ',':
                                index++;
                                break;
                        default:
                                return index;
                }
        }
}

static MalToken make_token(TOK_TYPE token_type)
{
        return (MalToken) {
                .token_type = token_type
        };
}

static MalToken *tokenize(char *src, size_t srclen)
{
        MalToken *tokens = malloc((sizeof *tokens) * MAX_TOKENS);
        size_t token_index = 0;
        if(tokens == NULL) {
                fprintf(stderr, "Unable to allocate token stream.");
                exit(EXIT_FAILURE);
        }

        for(size_t i = 0; i < srclen; i++) {
                if(token_index == MAX_TOKENS) return tokens;
                i = skip_whitespace(src, i);
                if(src[i] == '\0') return tokens;

                switch(src[i]) {
                case '~': {
                        if(src[i+1] == '@') {
                                tokens[token_index++] = make_token(TOKEN_TILDEAT);
                        } else {
                                tokens[token_index++] = make_token(TOKEN_TILDE);
                        }
                        break;
                }
                case '(': 
                        tokens[token_index++] = make_token(TOKEN_OPEN_PAREN);
                        break;
                case ')': 
                        tokens[token_index++] = make_token(TOKEN_CLOSE_PAREN);
                        break;
                case '[': 
                        tokens[token_index++] = make_token(TOKEN_OPEN_BRACK);
                        break;
                case ']': 
                        tokens[token_index++] = make_token(TOKEN_CLOSE_BRACK);
                        break;
                case '{': 
                        tokens[token_index++] = make_token(TOKEN_OPEN_CUR);
                        break;
                case '}': 
                        tokens[token_index++] = make_token(TOKEN_CLOSE_CUR);
                        break;
                case '`': 
                        tokens[token_index++] = make_token(TOKEN_BACKTICK);
                        break;
                case '\'': 
                        tokens[token_index++] = make_token(TOKEN_QUOTE);
                        break;
                case '^': 
                        tokens[token_index++] = make_token(TOKEN_CARET);
                        break;
                case '@': 
                        tokens[token_index++] = make_token(TOKEN_AT);
                        break;
                }
        }
        return tokens;
}

static void read_form(Reader *reader, MalToken *tokens) {
        return;
}

static void read_str(void)
{

        Reader reader;
        
        init_reader(&reader);
        MalToken *tokens = tokenize();
        read_form(&reader, tokens);
}
