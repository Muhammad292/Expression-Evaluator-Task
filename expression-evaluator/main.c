#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "parser.tab.h"
#include "symtab.h"

typedef struct yy_buffer_state *YY_BUFFER_STATE;
extern YY_BUFFER_STATE yy_scan_string(const char *str);
extern void yy_delete_buffer(YY_BUFFER_STATE buffer);
extern int yyparse(void);

int current_line_number = 1;
int line_has_error = 0;

static void print_tokens(const char *line)
{
    const char *cursor = line;
    int first_token = 1;

    printf("Tokens: [");

    while (*cursor != '\0') {
        while (isspace((unsigned char)*cursor)) {
            cursor += 1;
        }

        if (*cursor == '\0') {
            break;
        }

        if (!first_token) {
            printf(", ");
        }

        if (isdigit((unsigned char)*cursor)) {
            char *end_pointer = NULL;
            double value = strtod(cursor, &end_pointer);
            printf("NUMBER:%g", value);
            cursor = end_pointer;
        } else if (isalpha((unsigned char)*cursor) || *cursor == '_') {
            const char *start = cursor;
            cursor += 1;
            while (isalnum((unsigned char)*cursor) || *cursor == '_') {
                cursor += 1;
            }
            printf("IDENTIFIER:%.*s", (int)(cursor - start), start);
        } else {
            switch (*cursor) {
                case '+': printf("PLUS"); break;
                case '-': printf("MINUS"); break;
                case '*': printf("MULTIPLY"); break;
                case '/': printf("DIVIDE"); break;
                case '(': printf("LPAREN"); break;
                case ')': printf("RPAREN"); break;
                case '=': printf("ASSIGN"); break;
                default: printf("UNKNOWN"); break;
            }
            cursor += 1;
        }

        first_token = 0;
    }

    printf("]\n");
}

static void trim_line_endings(char *line)
{
    size_t length = strlen(line);
    while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
        line[length - 1] = '\0';
        length -= 1;
    }
}

static int process_line(const char *line_text)
{
    size_t length = strlen(line_text);
    char *buffer = malloc(length + 2);
    if (buffer == NULL) {
        fprintf(stderr, "Error: out of memory\n");
        return 1;
    }

    memcpy(buffer, line_text, length);
    buffer[length] = '\n';
    buffer[length + 1] = '\0';

    line_has_error = 0;
    YY_BUFFER_STATE buffer_state = yy_scan_string(buffer);
    int parse_result = yyparse();
    yy_delete_buffer(buffer_state);
    free(buffer);
    return parse_result;
}

static int run_stream(FILE *input)
{
    char line[4096];
    int line_number = 0;
    int printed_any_output = 0;

    while (fgets(line, sizeof(line), input) != NULL) {
        line_number += 1;
        trim_line_endings(line);

        if (line[0] == '\0') {
            continue;
        }

        current_line_number = line_number;
        if (printed_any_output) {
            printf("\n");
        }
        printf("Expression: %s\n", line);
        print_tokens(line);
        process_line(line);
        printed_any_output = 1;
    }

    return 0;
}

int main(int argc, char **argv)
{
    const char *input_path = argc > 1 ? argv[1] : "sample_input.txt";
    FILE *input = fopen(input_path, "r");
    if (input == NULL) {
        fprintf(stderr, "Error: unable to open input file '%s'\n", input_path);
        return EXIT_FAILURE;
    }

    int result = run_stream(input);
    fclose(input);
    reset_symbol_table();
    return result;
}
