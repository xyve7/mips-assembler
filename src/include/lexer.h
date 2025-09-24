typedef struct {
    char *current;
    char *end;
} lexer;

lexer lexer_new(char *source);
char *lexer_next(lexer *self);
