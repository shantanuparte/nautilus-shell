#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define TOKEN_BUFFER 64

char *read_input()
{

    char *line = NULL;
    size_t buff_size = 0; // getline modfies this size itself

    if (getline(&line, &buff_size, stdin) == -1) // getline dynamically allocates the input
    {
        if (feof(stdin)) // file end of file
        {
            free(line);
            exit(EXIT_SUCCESS);
        }
        else
        {
            free(line);
            fprintf(stderr, "Error in reading input\n");
            exit(EXIT_FAILURE);
        }
    }
    line[strcspn(line, "\n")] = '\0'; // remove the last newline
    return line;
}

char **token_args(char *somethihng)
{
    int tok_buff = TOKEN_BUFFER, pos = 0;
    char token_sepration = " \t\b\n\r\a";
    char **arr_of_tokens = malloc(sizeof(char) * tok_buff);
    char *tok;

    if (arr_of_tokens != NULL)
    {
        fprintf(stderr, "Error in allocation \n");
        exit(EXIT_FAILURE);
    }

    tok = strtok(somethihng, token_sepration);

    while (tok != NULL)
    {
        arr_of_tokens[pos] = tok;

        if (pos >= TOKEN_BUFFER)
        {
            tok_buff += TOKEN_BUFFER;
            arr_of_tokens = realloc(arr_of_tokens, tok_buff);
        }

        if (arr_of_tokens == NULL)
        {
            fprintf(stderr, "Error reallocatinng\n");
            exit(EXIT_FAILURE);
        }

        tok = strtok(NULL, token_sepration);
        pos++;
    }

    arr_of_tokens[pos] = NULL;
    return arr_of_tokens;
}
int execute_xe(char **something)
{
    int i = 0;
    while (something[i] != NULL)
    {
        printf("%s\n", something[i]);

        i++;
    }   
}

int main(int argc, char const *argv[])
{

    char *input;
    char *arguments;
    int execution_status = 1;

    do
    {
        printf("NauttilusShell > ");
        input = read_input();
        printf("%s\n", input);

        arguments = token_args(input); // tokenize the input into arguemnts
        execution_status = execute_xe(arguments);

    } while (execution_status);

    return 0;
}
