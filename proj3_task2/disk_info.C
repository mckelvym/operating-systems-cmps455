// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 3 - File Protection via ACLs
// May 11, 2008

#include <fstream>
#include "disk_info.H"

disk_info_t::disk_info_t (system_t *system_)
{
	m_system = system_;
}

void disk_info_t::read (std::string input_)
{
	// read state information from a file
	const std::string users = "users";
	const std::string files = "files";
	const std::string rights = "rights";

	const std::string owner_right = "owner";
	const std::string read_right = "read";
	const std::string write_right = "write";

	std::string curr_type;
	std::ifstream fin (input_.c_str ());
	std::string read;
	char read_str[999];
	const char delimiters[] = ":";
	std::vector<char *> str (4, (char *)NULL);
	bool users_done = false;
	bool files_done = false;
	bool rights_done = false;

	if (!fin.good ())
	{
		fprintf (stderr, "Error loading file '%s'\n",
			 input_.c_str ());
		exit (1);
	}
	else
	{
		while (getline (fin, read))
		{
			// skip these lines (comment lines, blank lines, etc)
			if (read.empty () || read[0] == ';' || read[0] == '#' ||
			    read[0] == '\0' || read[0] == ' ')
				continue;

			// Modes
			if (read.compare (users) == 0)
			{
				if (!users_done)
				{
					users_done = true;
					curr_type = read;
					continue;
				}
				else
				{
					fprintf (stderr, "Error, users must be specified first and only once in file.\n");
					exit (1);
				}
			}
			if (read.compare (files) == 0)
			{
				if (users_done && !files_done)
				{
					files_done = true;
					curr_type = read;
					continue;
				}
				else
				{
					fprintf (stderr, "Error, files must be specified after users and only once in file.\n");
					exit (1);
				}
			}
			if (read.compare (rights) == 0)
			{
				if (users_done && files_done && !rights_done)
				{
					rights_done = true;
					curr_type = read;
					continue;
				}
				else
				{
					fprintf (stderr, "Error, rights must be specified after files and only once in file.\n");
					exit (1);
				}
			}

			strcpy (read_str, read.c_str ());

			if (curr_type.compare (users) == 0)
			{
				// username:uid
				str[0] = strtok (read_str, delimiters);
				str[1] = strtok (NULL, delimiters);
				user_t tmp_user (str[0], atoi (str[1]));
				if (!m_system->create (tmp_user))
					fprintf (stderr, "Warning, user '%s' or uid '%u' already added.\n",
						 tmp_user.username ().c_str (),
						 tmp_user.uid ());
				continue;
			}
			if (curr_type.compare (files) == 0)
			{
				// filename:fid:uid
				str[0] = strtok (read_str, delimiters);
				str[1] = strtok (NULL, delimiters);
				str[2] = strtok (NULL, delimiters);
				std::string tmp_username;
				if (!m_system->username (atoi (str[2]), tmp_username))
				{
					fprintf (stderr, "Error, incorrect uid for file '%s'\n",
						 str[0]);
					exit (0);
				}
				user_t tmp_user (tmp_username, atoi (str[2]));
				file_t tmp_file (str[0], atoi (str[1]));
				if (!m_system->create (tmp_user, tmp_file))
					fprintf (stderr, "Warning, couldn't add file '%s' with initial owner '%s'\n",
						 tmp_file.name ().c_str (),
						 tmp_user.username ().c_str ());

				continue;
			}
			if (curr_type.compare (rights) == 0)
			{
				// fid:uid:right
				str[0] = strtok (read_str, delimiters);
				str[1] = strtok (NULL, delimiters);
				str[2] = strtok (NULL, delimiters);
				file_t file_ ("tmp", 0);
				user_t friend_ ("tmp", 0);
				if (!m_system->file (atoi (str[0]), file_) ||
				    !m_system->user (atoi (str[1]), friend_))
				{
					fprintf (stderr, "Warning, couldn't add right '%s' for file id '%s', uid '%s'\n",
						 str[2], str[0], str[1]);
					continue;
				}
				user_t owner_ ("dummy", 1);
				if (!m_system->user (file_.get_first_owner_uid (), owner_))
				{
					fprintf (stderr,
						 "Error, couldn't load file '%s'.\n",
						 file_.name ().c_str ());
					continue;
				}

				if (owner_right.compare (str[2]) == 0)
					m_system->confer_own (owner_, friend_, file_);
				else if (read_right.compare (str[2]) == 0)
					m_system->confer_read (owner_, friend_, file_);
				else if (write_right.compare (str[2]) == 0)
					m_system->confer_write (owner_, friend_, file_);
				else
					fprintf (stderr, "Warning, couldn't add right '%s' for file id '%s', uid '%s'\n",
						 str[2], str[0], str[1]);

				continue;
			}

		}
		fin.close ();
	}
}

void disk_info_t::write (std::string output_)
{
	// write state information to file
	FILE *fp;
	unsigned i,j;
	fp = fopen (output_.c_str (), "w");
	if (!fp)
	{
		fprintf (stderr, "Error, couldn't write to output file.\n");
	}
	else
	{
		fprintf (fp, "users\n");
		for (i=0; i < m_system->num_users (); i++)
			fprintf (fp, "%s:%u\n",
				 m_system->user (i).username ().c_str (),
				 m_system->user (i).uid ());
		fprintf (fp, "\nfiles\n");
		for (i=0; i < m_system->num_files (); i++)
			fprintf (fp, "%s:%u:%u\n",
				 m_system->file (i).name ().c_str (),
				 m_system->file (i).id (),
				 m_system->file (i).get_first_owner_uid ());
		fprintf (fp, "\nrights\n");
		for (i=0; i < m_system->num_files (); i++)
		{
			for (j=0; j < m_system->file (i).num_rights (); j++)
			{
				file_t file = m_system->file (i);
				right_t right = file.right (j);
				fprintf (fp, "%u:%u:%s\n",
					 m_system->file (i).id (),
					 right.uid (),
					 right.right_as_string ().c_str ());
			}
		}

		fclose (fp);
	}
}

void disk_info_t::print_all ()
{
	// print state information
	unsigned i,j;
	if (m_system->num_users () == 0) return;
	printf ("%8s\t%4s\n%8s\t%4s\n",
		"Username", "UID ",
		"--------", "----");
	for (i=0; i < m_system->num_users (); i++)
		printf ("%8s\t%4u\n",
			m_system->user (i).username ().c_str (),
			m_system->user (i).uid ());

	if (m_system->num_files () == 0) return;
	printf ("\n%25s\t%4s\t%16s\n%25s\t%4s\t%16s\n",
		"Filename"," ID ", "Rights",
		"--------","----", "------");
	for (i=0; i < m_system->num_files (); i++)
	{
		file_t file = m_system->file (i);
		printf ("%25s\t%4u\t",
			file.name ().c_str (),
			file.id ());
		for (j=0; j < m_system->file (i).num_rights (); j++)
		{
			right_t right = file.right (j);
			user_t user ("tmp", 0);
			m_system->user (right.uid (), user);
			printf ("%10s:%5s ",
				user.username ().c_str (),
				right.right_as_string ().c_str ());
		}
		printf ("\n");
	}
}
