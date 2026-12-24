// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 1 - Shell
// February 13, 2008

#include <cstring>
#include <libgen.h> // basename
#include <iostream>
#include <sys/wait.h> // wait
#include <sys/types.h> // pid_t
#include <unistd.h> // fork, exec, exit

#define MAX_LINE 80 // max characters on a line

using namespace std;

bool done = false;
char const *progname;

int get_input(char input[], char *fork_args[], bool *bg, bool *exec);
void check_exit (int argc, char *fork_args[]);
bool change_dir (int argc, char *fork_args[]);
void signal_handler (int signal_val);
const char *get_path ();
void print_usage ();

int main (int argc, char **args)
{
	bool bg = false;
	bool exec = false;
	int num_args = 0;
	int counter = 0;
	pid_t pid;
	pid_t child_pid;
	char input[MAX_LINE];
	char *fork_args[MAX_LINE/2 + 1];
	const char *current_path;

	signal (SIGINT, signal_handler);
	signal (SIGTERM, signal_handler);

	progname = basename (args[0]);

/* 	int opt; */
/* 	bool usage_error = false; */
/* 	while ((opt = getopt(argc, args, "h?")) != -1 && !usage_error) // get command line arguments */
/* 	{ */
/* 		switch (opt) */
/* 		{ */
/* 		case 'h': */
/* 			usage_error = true; */
/* 			break; */
/* 		case '?': */
/* 			usage_error = true; */
/* 			break; */
/* 		} */
/* 	} */
/* 	if (usage_error) */
/* 		print_usage (); */

	system ("clear");
	while (!done)
	{
		bg = false;
		current_path = get_path ();
		fprintf (stdout, "[%s:%s] %s$ ", getenv ("USER"), current_path, progname);
		cin.getline (input, MAX_LINE, '\n');
		num_args = get_input (input, fork_args, &bg, &exec);

		check_exit (num_args, fork_args);
		exec = (exec)? !change_dir (num_args, fork_args) : false;

		if (exec)
		{
			pid = fork ();
		}
		if (pid == 0 && exec)
		{
			fprintf (stdout, "--- [child] executing ", progname);
			for (counter = 0; counter < num_args; counter++)
			{
				if (fork_args[counter] != NULL)
					fprintf (stdout, "%s ", fork_args[counter]);
			}
			fprintf (stdout, "---\n");

			child_pid = fork ();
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
			if (!bg)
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

int get_input (char input[], char *fork_args[], bool *bg, bool *exec)
{
	unsigned int input_length; 		// # of characters in the command line
        unsigned int input_index;      		// loop index for accessing input array
        unsigned int command_start_index;  	// index where beginning of next command parameter is
        unsigned int fork_args_index;     	// index of where to place the next parameter into fork_args[]

	fork_args_index = 0;
	input_length = (new string (input))->length () + 1;
	input[input_length-1] = '\n';
	command_start_index = -1;
	(*exec) = false;

	if (input_length == 1)
	{
		fprintf (stdout, "--- safe exit ---\n");
		exit (EXIT_SUCCESS);            /* ^d was entered, end of user command stream */
	}
	else if (input_length <= 0)
	{
		fprintf (stderr, "--- error getting command! ---\n");
		exit (EXIT_FAILURE);
	}

	/* examine every character in the input */
	for (input_index = 0; input_index < input_length; input_index++)
	{
		if (input[input_index] == ' ' || input[input_index] == '\t')
		{
			if (command_start_index != -1)
			{
				fork_args[fork_args_index++] = &input[command_start_index];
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
				(*bg) = true;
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
				(*exec) = true;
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

bool change_dir (int argc, char *fork_args[])
{
	if (argc == 2 && strcmp (fork_args[0], "cd") == 0)
	{
		if (chdir (fork_args[1]) != 0)
			fprintf (stderr, "--- no such directory ---\n", progname);
		return true;
	}
	return false;
}

void signal_handler (int signal_val)
{
	fprintf (stdout, "\n--- received signal %d, shutting down ---\n", signal_val);
	done = true;
	exit (EXIT_SUCCESS);
}

const char *get_path ()
{
	char current_path[PATH_MAX];
	getcwd (current_path, sizeof (current_path));

	string path (current_path);
	string home (getenv ("HOME"));
	size_t position;

	position = path.find (home);

	if (position != string::npos && position == 0)
		path.replace (position, home.length (), "~");

	return (path.c_str ());
}

void print_usage ()
{
	fprintf (stdout, "Usage for %s:\n\n", progname);
	fprintf (stdout, "\t[-h] Display help.\n");
	fprintf (stdout, "\n\n");

	exit (EXIT_SUCCESS);
}

