// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 3 - File Protection via ACLs
// May 11, 2008

#include <iostream>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <vector>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#include "system_util.H"

using namespace std;

// handle input strings and pass to system
void handle_input (system_util_t *sys, string in);
// prompt user for input
string prompt (string text);
// display command help menu
void help_menu ();
// display welcome menu
void welcome_menu ();
// get first user in system
void first_user ();
// clear the screen
void clear_screen ();

const string cmd_help = "help";
const string cmd_adduser = "adduser";
const string cmd_deluser = "deluser";
const string cmd_chuser = "chuser";
const string cmd_addfile = "addfile";
const string cmd_delfile = "delfile";
const string cmd_list = "list";
const string cmd_show = "show";
const string cmd_confer = "addright";
const string cmd_revoke = "delright";
const string cmd_right_read = "read";
const string cmd_right_write = "write";
const string cmd_right_own = "own";
const string cmd_print = "print";
const string cmd_save_quit = "sq";
const string cmd_quit = "q";

system_util_t * sys;
string user;

int main (int argc, char **args)
{
	string input;
	pid_t pid;
	do
	{
		// determine if user wants to start fresh or load from disk
		welcome_menu ();
		cin >> input;
		if (!(input[0] != '1' && input[0] != '2'))
			fprintf (stderr,
				 "Error, invalid choice.\n");
	}
	while (input[0] != '1' && input[0] != '2');
	clear_screen ();
	switch (input[0])
	{
	case '1':
		// if load from disk, display files in current directory
		printf ("Files in current directory:\n");
		pid = fork ();
		if (pid == 0)
			execlp ("/bin/ls", "ls", NULL);
		else
			wait (&pid);
		printf ("\nFilename to load:\n");
		cin >> input;
		if (input.size () > 0)
		{
			sys = new system_util_t (input);
			sys->print ("users");
			printf ("Login:\n");
			cin >> user;
			while (!sys->chuser (user))
			{
				printf ("Login:\n");
				cin >> user;
			}
		}
		else
		{
			sys = new system_util_t ();
			first_user ();
		}
		break;
	case '2':
		// if not load from disk, create new, blank system
		sys = new system_util_t ();
		first_user ();
		break;
	}

	// display initial help menu
	help_menu ();
	unsigned i = 0;
	while (true)
	{
		if (user.size () > 0 && i != 0)
			printf ("\n[%s]:\n", user.c_str ());
		else if (i != 0)
			printf ("\n:\n");
		getline (cin, input);
		if (i != 0)
			handle_input (sys, input);
		i++;
	}

	return 0;
}

void handle_input (system_util_t *sys, string in)
{
	char input[999];
	char *tmp_str;

	const char delim[] = " ";
	vector<string> str;

	strcpy (input, in.c_str ());
	tmp_str = strtok (input, delim);
	while (tmp_str)
	{
		str.push_back (tmp_str);
		tmp_str = strtok (NULL, delim);
	}
	if (str.size () == 0) return;
	if (cmd_help.compare (str[0]) == 0)
		help_menu ();
	else if (cmd_adduser.compare (str[0]) == 0)
	{
		if (str.size () > 1)
			sys->adduser (str[1]);
		else fprintf (stderr, "Error, missing <username>.\n");
	}
	else if (cmd_deluser.compare (str[0]) == 0)
	{
		if (str.size () > 1)
			sys->deluser (str[1]);
		else fprintf (stderr, "Error, missing <username>.\n");
	}
	else if (cmd_chuser.compare (str[0]) == 0)
	{
		if (str.size () > 1)
		{
			if (sys->chuser (str[1]))
				user = str[1];
		}
		else fprintf (stderr, "Error, missing <username>.\n");
	}
	else if (cmd_addfile.compare (str[0]) == 0)
	{
		if (str.size () > 1)
			sys->addfile (str[1]);
		else fprintf (stderr, "Error, missing <filename>.\n");
	}
	else if (cmd_delfile.compare (str[0]) == 0)
	{
		if (str.size () > 1)
			sys->delfile (str[1]);
		else fprintf (stderr, "Error, missing <filename>.\n");
	}
	else if (cmd_list.compare (str[0]) == 0)
	{
		if (str.size () > 1 && str[1].size () > 0)
			sys->list (str[1]);
		else
			sys->list ();
	}
	else if (cmd_show.compare (str[0]) == 0)
	{
		if (str.size () > 1)
			sys->show (str[1]);
		else fprintf (stderr, "Error, missing <filename>.\n");
	}
	else if (cmd_confer.compare (str[0]) == 0)
	{
		if (str.size () > 3)
			sys->addright (str[2], str[1], str[3]);
		else fprintf (stderr, "Error, missing one or more parameters.\n");
	}
	else if (cmd_revoke.compare (str[0]) == 0)
	{
		if (str.size () > 3)
			sys->delright (str[2], str[1], str[3]);
		else fprintf (stderr, "Error, missing one or more parameters.\n");
	}
	else if (cmd_print.compare (str[0]) == 0)
	{
		if (str.size () > 1)
			sys->print (str[1]);
		else fprintf (stderr, "Error, missing parameter (users|files).\n");
	}
	else if (cmd_save_quit.compare (str[0]) == 0)
	{
		string filename;
		while ((filename = prompt ("Filename")).size () == 0);
		sys->save_disk (filename);
		printf ("Quitting.\n");
		delete sys;
		exit (0);
	}
	else if (cmd_quit.compare (str[0]) == 0)
	{
		printf ("Quitting.\n");
		delete sys;
		exit (0);
	}
	else
		printf ("Command '%s' is invalid. Type 'help' for a list of commands.\n",
			str[0].c_str ());
}

string prompt (string text)
{
	string input;
	printf ("%s :\n", text.c_str ());
	getline (cin, input);
	return input;
}

void help_menu ()
{
	printf ("\n\nCommand Help Menu\n");
	printf ("%s\n\t-Show (this) help menu.\n", cmd_help.c_str ());
	printf ("%s <username>\n\t-Add a new user.\n", cmd_adduser.c_str ());
	printf ("%s <username>\n\t-Delete a current user.\n", cmd_deluser.c_str ());
	printf ("%s <username>\n\t-Change to new user (user must exist).\n",
		cmd_chuser.c_str ());
	printf ("%s <filename>\n\t-Add a new file.\n", cmd_addfile.c_str ());
	printf ("%s <filename>\n\t-Delete a current file.\n", cmd_delfile.c_str ());
	printf ("%s\n\t-List files owned by current user.\n", cmd_list.c_str ());
	printf ("%s <username>\n\t-List files owned by a user.\n", cmd_list.c_str ());
	printf ("%s <filename>\n\t-List access control information for a file.\n",
		cmd_show.c_str ());
	printf ("%s %s|%s|%s <username> <filename>\n\t-Add specified right for a user and file.\n",
		cmd_confer.c_str (), cmd_right_own.c_str (),
		cmd_right_read.c_str (), cmd_right_write.c_str ());
	printf ("%s %s|%s|%s <username> <filename>\n\t-Delete specified right for a user and file.\n",
		cmd_revoke.c_str (), cmd_right_own.c_str (),
		cmd_right_read.c_str (), cmd_right_write.c_str ());
	printf ("%s %s|%s|%s\n\t-Print information about users, files, or everything.\n",
		cmd_print.c_str (), "users", "files", "all");
	printf ("%s\n\t-Save data to file and quit.\n", cmd_save_quit.c_str ());
	printf ("%s\n\t-Quit without save.\n", cmd_quit.c_str ());
}


void welcome_menu ()
{
	unsigned x = 1;
	clear_screen ();
	printf ("Welcome! Which would you like to do?\n");
	printf ("%u. Load stored information from file.\n", x++);
	printf ("%u. Start fresh with a new user.\n", x++);
	printf ("\nChoice:\n");
}

void first_user ()
{
	do
	{
		printf ("First user:\n");
		cin >> user;
		if (user.size () > 0)
		{
			sys->adduser (user);
			sys->chuser (user);
		}
		else
			fprintf (stderr,
				 "Error, username can't be blank.\n");
	}
	while (user.size () == 0);
}

void clear_screen ()
{
	system ("clear");
}
