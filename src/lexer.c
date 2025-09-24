#include <ctype.h>
#include <lexer.h>
#include <string.h>

lexer lexer_new(char *source) {
    lexer self;
    self.current = source;
    self.end = source + strlen(source);
    return self;
}
char *lexer_next(lexer *self) {
    while (self->current < self->end) {
        if (isspace(*self->current) || *self->current == ',') {
            *self->current = '\0';
            self->current++;
        } else if (isalnum(*self->current) || *self->current == '$') {
            char *token = self->current;
            do {
                self->current++;
            } while (isalnum(*self->current) || *self->current == '$');
            *self->current = '\0';
            self->current++;

            return token;
        }
    }
    return NULL;
}
