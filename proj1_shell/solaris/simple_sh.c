// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 1 - Shell
// February 13, 2008

#include <libgen.h> // basename
#include <signal.h> // catching signals
#include <stdio.h> // printf
#include <unistd.h> // fork

#define MAX_LINE 80 // max characters to parse
#define PATH_MAX 256 // max pathname
#define EXIT_SUCCESS 0 // return status
#define EXIT_FAILURE 1 // return status

int get_input (char input[], char *fork_args[], int *bg, int *exec); // parse input
void check_exit (int argc, char *fork_args[]); // check for "exit" command
int change_dir (int argc, char *fork_args[]); // check for "cd" command
void signal_handler (); // handle signals

int done = 0;
char const *progname; // program name

int main (int argc, char **args)
{
	int bg = 0; // background process or not
	int exec = 0; // execute command or not
	int num_args = 0; // number of arguments parsed
	int counter = 0;
	int pid = 0; // pid of forked process
	int child_pid = 0; // pid of grandchild
	char input[MAX_LINE]; // then input string
	char *fork_args[MAX_LINE/2 + 1]; // the parsed arguments
	char current_path[PATH_MAX]; // current working directory

	// set up to catch SIGINT and SIGTERM
	struct sigaction handler;
	handler.sa_handler = signal_handler;
	sigaction (SIGINT, &handler, NULL);
	sigaction (SIGTERM, &handler, NULL);

	progname = basename (args[0]); // get program name

	system ("clear");
	while (!done)
	{
		bg = 0;
		getcwd (current_path, sizeof (current_path)); // get working dir
		fprintf (stdout, "[%s:%s] %s$ ", getenv ("USER"), basename (current_path), progname); // print prompt
		fflush (stdout); // flush output
        	num_args = get_input (input, fork_args, &bg, &exec); // parse input

		check_exit (num_args, fork_args); // check for "exit" command
		exec = (exec)? !change_dir (num_args, fork_args) : 0; // check if "cd" was used

		if (exec)
		{
			pid = fork (); // fork a new process
		}
		if (pid == 0 && exec) // is child
		{
			fprintf (stdout, "--- [child] executing ");
			for (counter = 0; counter < num_args; counter++)
			{
				if (fork_args[counter] != NULL)
					fprintf (stdout, "%s ", fork_args[counter]);
			}
			fprintf (stdout, "---\n");

			child_pid = fork (); // fork a child so will know when command is done being executed
			if (child_pid == 0)
			{
				execvp (fork_args[0], fork_args);
				exit (EXIT_SUCCESS);
			}
			else if (child_pid > 0)
			{
				wait (&child_pid);
				fprintf (stdout, "--- [child] finished ---\n");
			}
			exit (EXIT_SUCCESS);
		}
		else if (pid < 0 && exec)
		{
			fprintf (stderr, "--- Can't execute command! ---\n");
		}
		else if (pid > 0 && exec)
		{
			fprintf (stdout, "--- [parent] delegated to [child] ---\n");
			if (!bg) // if not a background process, wait
			{
				fprintf (stdout, "--- [parent] waiting ---\n");
				wait (&pid);
			}
		}
		if (exec)
			fprintf (stdout, "--- completed execution ---\n\n");
	}

	return 0;
}

int get_input (char input[], char *fork_args[], int *bg, int *exec)
{
	unsigned int input_length; 		// # of characters in the command line
        unsigned int input_index;      		// loop index for accessing input array
        unsigned int command_start_index;  	// index where beginning of next command parameter is
        unsigned int fork_args_index;     	// index of where to place the next parameter into fork_args[]

	fork_args_index = 0;
	input_length = read (STDIN_FILENO, input, MAX_LINE); // read input
	command_start_index = -1;
	(*exec) = 0;

	if (input_length == 1 || input_length == 0)
	{
		fprintf (stdout, "--- safe exit ---\n");
		exit (EXIT_SUCCESS);            /* ^d was entered, or enter was pressed */
	}
	else if (input_length < 0)
	{
		fprintf (stderr, "--- error getting command! ---");
		exit (EXIT_FAILURE);
	}

	/* examine every character in the input */
	for (input_index = 0; input_index < input_length; input_index++)
	{
		if (input[input_index] == ' ' || input[input_index] == '\t')
		{
			if (command_start_index != -1)
			{
				fork_args[fork_args_index++] = &input[command_start_index];    /* set up pointer */
			}
			input[input_index] = '\0'; /* add a null char; make a C string */
			command_start_index = -1;
		}

		else if (input[input_index] == '\n')
		{
			if (command_start_index != -1)
			{
				fork_args[fork_args_index++] = &input[command_start_index];
			}
			input[input_index] = '\0';
			fork_args[fork_args_index] = NULL; /* no more arguments to this command */
		}
		else
		{
			command_start_index = (command_start_index == -1)? input_index : command_start_index;
			if (input[input_index] == '&' && input_index != 0)
			{
				(*bg)  = 1;
				input[input_index] = '\0';
				fork_args[fork_args_index] = NULL;
				if (input[input_index - 1] == '\0')
				{
					fork_args_index++;
				}

			}
			else if (input[input_index] == '&' && input_index == 0)
			{
				break;
			}
			else if (! (*exec))
			{
				(*exec) = 1;
			}
		}
	}
	fork_args[fork_args_index] = NULL; /* just in case the input line was > 80 */
	return fork_args_index;
}

void check_exit (int argc, char *fork_args[])
{
	if (argc == 1 && strcmp (fork_args[0], "exit") == 0)
	{
		fprintf (stdout, "--- safe exit ---\n");
		exit (EXIT_SUCCESS);
	}
}

int change_dir (int argc, char *fork_args[])
{
	if (argc == 2 && strcmp (fork_args[0], "cd") == 0)
	{
		if (chdir (fork_args[1]) != 0)
			fprintf (stderr, "--- no such directory ---\n", progname);
		return 1;
	}
	return 0;
}

void signal_handler ()
{
	fprintf (stdout, "\n--- received signal, shutting down ---\n");
	done = 1;
	exit (EXIT_SUCCESS);
}

