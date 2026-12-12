#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(int argc, char const *argv[])
{

    char *input;
    char *arguments;
    int execution_status = 1;

    do
    {
        printf("NauttilusShell > ");
        input = read_input();
        arguments = token_args(input); // tokenize the input into arguemnts
        execution_status = execute_xe(arguments);

    } while (execution_status);

    return 0;
}

char *read_input()
{

    char *line = NULL;
    size_t *buff_size = BUFFER_SIZE; // a new var cause te getline needs a modifiale value

    if (getline(&line, &buff_size, stdin) == -1) //getline dynamically allocates the input
    {
        if (feof(stdin)) //file end of file 
        {
            free(line);
            exit(EXIT_SUCCESS); // Handle Ctrl+D (EOF) cleanly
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