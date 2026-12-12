#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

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
    const char *token_sepration = " \t\b\n\r\a"; // strtok need a const char
    char **arr_of_tokens = malloc(sizeof(char *) * tok_buff);
    char *tok;

    if (arr_of_tokens == NULL)
    {
        fprintf(stderr, "Error in allocation \n");
        exit(EXIT_FAILURE);
    }

    tok = strtok(somethihng, token_sepration);

    while (tok != NULL)
    {
        arr_of_tokens[pos] = tok;

        if (pos >= (tok_buff - 1))
        {
            tok_buff += TOKEN_BUFFER;
            arr_of_tokens = realloc(arr_of_tokens, sizeof(char *) * tok_buff);
        }

        if (arr_of_tokens == NULL)
        {
            fprintf(stderr, "Error reallocatinng\n");
            free(arr_of_tokens);
            exit(EXIT_FAILURE);
        }

        tok = strtok(NULL, token_sepration);
        pos++;
    }

    arr_of_tokens[pos] = NULL; // problem is if the array is full we'll write outta bounds
    return arr_of_tokens;
}

int execute_xe(char **args)
{
    pid_t child_id = fork();

    if (child_id < 0)
    {
        fprintf(stderr, "Fork stopped working");
        return 1;
    }

        if (child_id == 0)
    {
        // The clone process
        execvp(args[0], args);

        fprintf(stderr, "Coulnd't run the command:%s\n", args[0]);
        exit(EXIT_FAILURE);
    }

    // In parent wait till the child is finished or gives error

    int status = 0;
    while (1)
    {
        pid_t done_pid = waitpid(child_id, &status, WUNTRACED);
        if (done_pid < 0)
        {
            fprintf(stderr, "erro rin child");
            break;
        }

        if (WIFEXITED(status))
        {
            printf("Child wrapped up with code %d\n", WEXITSTATUS(status));
            break;
        }

        if (WIFSIGNALED(status))
        {
            printf("Child get taken out by signal %d\n", WTERMSIG(status));
            break;
        }

        if (WIFSTOPPED(status))
        {
            printf("Child paused on signal %d, still hanging around....\n", WSTOPSIG(status));
        }
    }

    return 1;
}

int main(int argc, char const *argv[])
{

    char *input;
    char **arguments;
    int execution_status = 1;

    do
    {
        printf("Nauttilus$hell > ");
        input = read_input();
        printf("%s\n", input);

        arguments = token_args(input); // tokenize the input into arguemnts
        execution_status = execute_xe(arguments);
        free(input);
        free(arguments);

    } while (execution_status);

    return 0;
}
