#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024
#define TOKEN_BUFFER 64

int command_cd(char **args);
int command_help(char **args);
int command_exit(char **args);

char *build_in_command[] = {"cd", "help", "exit"};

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
            char **temp = realloc(arr_of_tokens, sizeof(char *) * tok_buff);
            if (temp == NULL)
            {
                fprintf(stderr, "Error realloc\n");
                free(arr_of_tokens);
                exit(EXIT_FAILURE);
            }

            arr_of_tokens = temp;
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
            break;
        }

        if (WIFSIGNALED(status))
        {
            printf("Child get taken out by signal %d\n", WTERMSIG(status));
            break;
        }
    }

    return 1;
}

int (*build_fnc[])(char **) = {
    &command_cd,
    &command_help,
    &command_exit};

int array_size()
{
    return sizeof(build_fnc) / sizeof(build_fnc[0]); // array is pointer so no need for []
}

int execute_both(char **args)
{
    int i;

    // if not arguments is empty then continue the loop
    if (args[0] == NULL)
    {
        return 1;
    }

    for (int i = 0; i < array_size(); i++)
    {
        if (strcmp(args[0], build_in_command[i]) == 0)
        {
            return (*build_fnc[i])(args);
        }
    }

    return execute_xe(args);
}

int command_cd(char **args)
{
    if (args[1] == NULL)
    {
        fprintf(stderr, "Expected a path argument \n");
    }
    else
    {
        if (chdir(args[1]) != 0)
        {
            fprintf(stderr, "No such directory present\n");
        }
    }
    return 1;
}

int command_exit(char **args)
{

    return 0;
}

int command_help(char **args)
{
    int i;
    printf("|=== NAUTILUS SHELL ===|\n");
    printf("A Simple Shell by Shan\n");
    printf("These are some build in ones");

    printf("cd: (Change directory) Used to change director by adding the file path as argument\n");
    printf("help: You're heere darling ¯\\_(ツ)_/¯ \n");
    printf("exit: to exit the Shell\n");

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

        arguments = token_args(input); // tokenize the input into arguemnts
        execution_status = execute_both(arguments);
        free(input);
        free(arguments);

    } while (execution_status);

    return 0;
}
