// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 3 - File Protection via ACLs
// May 11, 2008

#include <cassert>
#include "system_util.H"

system_util_t::~system_util_t ()
{
	delete m_disk;
	delete m_system;
}

system_util_t::system_util_t ()
{
	// Create a new system and associate
	// disk reader/writer with it for saving state.
	m_system = new system_t ();
	m_disk = new disk_info_t (m_system);
}

system_util_t::system_util_t (std::string file_)
{
	// Create a new system and associate
	// disk reader/writer with it for saving state
	// and load information from text file for state.
	assert (file_.size () > 0);
	m_system = new system_t ();
	m_disk = new disk_info_t (m_system);
	m_disk->read (file_);
	if (m_system->num_users () == 0)
	{
		fprintf (stderr, "There were no users in the disk file or it was invalid.\nQuitting.\n");
		exit (0);
	}
	printf ("Loaded the following:\n");
	m_disk->print_all ();
}

void system_util_t::save_disk (std::string file_)
{
	// save state of system
	if (file_.size () > 0)
		m_disk->write (file_);
	else
		fprintf (stderr, "Error, filename size must be greater than 0.\n");
}

bool system_util_t::adduser (std::string username_)
{
	if (username_sizecheck (username_)) return false;
	if (m_system->user_exists (username_))
	{
		fprintf (stderr, "Error, username '%s' already exists.\n",
			 username_.c_str ());
		return false;
	}
	if (m_system->create (username_))
	{
		printf ("User created successfully.\n");
		return false;
	}
	else
	{
		printf ("User couldn't be created.\n");
		return false;
	}
}

void system_util_t::deluser (std::string username_)
{
	if (username_sizecheck (username_)) return;
	if (!m_system->user_exists (username_))
	{
		fprintf (stderr, "Error, username '%s' does not exist.\n",
			 username_.c_str ());
		return;
	}
	user_t user_ ("dummy", 1);
	m_system->user (username_, user_);
	if (m_system->destroy (user_))
		printf ("User deleted successfully.\n");
	else
		printf ("User couldn't be deleted.\n");
}

bool system_util_t::chuser (std::string username_)
{
	if (username_sizecheck (username_)) return false;
	if (!m_system->user_exists (username_))
	{
		fprintf (stderr, "Error, username '%s' does not exist.\n",
			 username_.c_str ());
		return false;
	}
	else
	{
		m_user = username_;
		return true;
	}
}

std::string system_util_t::user ()
{
	return m_user;
}

void system_util_t::addfile (std::string filename_)
{
	assert (m_user.size() > 0);
	if (filename_sizecheck (filename_)) return;
	if (m_system->file_exists (filename_))
	{
		fprintf (stderr, "Error, filename '%s' already exists.\n",
			 filename_.c_str ());
		return;
	}
	user_t user_ ("dummy", 1);
	m_system->user (m_user, user_);
	if (m_system->create (user_, filename_))
	{
		printf ("File created successfully.\n");
		return;
	}
	else
	{
		printf ("File couldn't be created.\n");
		return;
	}
}

void system_util_t::delfile (std::string filename_)
{
	// current user must be owner of file
	assert (m_user.size() > 0);
	if (filename_sizecheck (filename_)) return;
	if (!m_system->file_exists (filename_))
	{
		fprintf (stderr, "Error, filename '%s' does not exist.\n",
			 filename_.c_str ());
		return;
	}
	user_t user_ ("dummy", 1);
	file_t file_ ("dummy", 1);
	m_system->user (m_user, user_);
	m_system->file (filename_, file_);
	if (m_system->destroy (user_, file_))
		printf ("File deleted successfully.\n");
	else
		printf ("File couldn't be deleted.\n");
}

void system_util_t::list ()
{
	// list files owned by current user
	assert (m_user.size() > 0);
	list (m_user);
}

void system_util_t::list (std::string username_)
{
	// list files owned by username_
	if (username_sizecheck (username_)) return;
	std::vector<std::string> info;
	if (!m_system->user_exists (username_))
		fprintf (stderr,
			 "Error, user '%s' doesn't exist.\n",
			username_.c_str ());
	info = m_system->get_files_owned (username_);
	printf ("Files owned by %s\n", username_.c_str ());
	if (info.size () > 0)
	{
		for (unsigned i = 0; i < info.size (); i++)
			printf ("\t%u. %s\n", i+1, info[i].c_str ());
	}
	else
		printf ("\tNone.\n");
}

void system_util_t::show (std::string filename_)
{
	// show acl information for filename_
	if (filename_sizecheck (filename_)) return;
	std::vector<system_t::system_info_t> info;
	if (!m_system->file_exists (filename_))
		fprintf (stderr,
			 "Error, file '%s' doesn't exist.\n",
			filename_.c_str ());
	info = m_system->get_access_control_list (filename_);
	printf ("Access control list for file '%s'\n", filename_.c_str ());
	if (info.size () > 0)
	{
		for (unsigned i = 0; i < info.size (); i++)
			printf ("\t%u. %s:%s\n",
				i+1,
				info[i].username ().c_str (),
				info[i].right ().c_str ());
	}
	else
		printf ("\tEmpty.\n");
}

void system_util_t::addright (std::string friend_username_,
			      std::string right_, std::string filename_)
{
	// add a new right to filename_
	if (username_sizecheck (friend_username_)) return;
	if (right_.size () == 0)
	{
		fprintf (stderr, "Error, right must be specified.\n");
		return;
	}
	if (filename_sizecheck (filename_)) return;
	if (!m_system->user_exists (friend_username_))
	{
		fprintf (stderr, "Error, username '%s' does not exist.\n",
			 friend_username_.c_str ());
		return;
	}
	if (!m_system->file_exists (filename_))
	{
		fprintf (stderr, "Error, file '%s' does not exist.\n",
			 filename_.c_str ());
		return;
	}
	user_t owner_ ("dummy", 1);
	user_t friend_ ("dummy", 1);
	file_t file_ ("dummy", 1);
	m_system->user (m_user, owner_);
	m_system->user (friend_username_, friend_);
	m_system->file (filename_, file_);
	if (right_.compare ("own") == 0)
	{
		if (m_system->confer_own (owner_, friend_, file_))
			printf ("Success adding right.\n");
		else
			fprintf (stderr, "Error, couldn't add right.\n");
	}
	else if (right_.compare ("read") == 0)
	{
		if (m_system->confer_read (owner_, friend_, file_))
			printf ("Success adding right.\n");
		else
			fprintf (stderr, "Error, couldn't add right.\n");
	}
	else if (right_.compare ("write") == 0)
	{
		if (m_system->confer_write (owner_, friend_, file_))
			printf ("Success adding right.\n");
		else
			fprintf (stderr, "Error, couldn't add right.\n");
	}
	else
	{
		fprintf (stderr, "Error, invalid right name.\n");
	}
}

void system_util_t::delright (std::string xfriend_username_,
			      std::string right_, std::string filename_)
{
	// delete right from filename_
	if (username_sizecheck (xfriend_username_)) return;
	if (right_.size () == 0)
	{
		fprintf (stderr, "Error, right must be specified.\n");
		return;
	}
	if (filename_sizecheck (filename_)) return;
	if (!m_system->user_exists (xfriend_username_))
	{
		fprintf (stderr, "Error, username '%s' does not exist.\n",
			 xfriend_username_.c_str ());
		return;
	}
	if (!m_system->file_exists (filename_))
	{
		fprintf (stderr, "Error, file '%s' does not exist.\n",
			 filename_.c_str ());
		return;
	}
	user_t owner_ ("dummy", 1);
	user_t friend_ ("dummy", 1);
	file_t file_ ("dummy", 1);
	m_system->user (m_user, owner_);
	m_system->user (xfriend_username_, friend_);
	m_system->file (filename_, file_);
	if (right_.compare ("own") == 0)
	{
		if (m_system->revoke_own (owner_, friend_, file_))
			printf ("Success deleting right.\n");
		else
			fprintf (stderr, "Error, couldn't delete right.\n");
	}
	else if (right_.compare ("read") == 0)
	{
		if (m_system->revoke_read (owner_, friend_, file_))
			printf ("Success deleting right.\n");
		else
			fprintf (stderr, "Error, couldn't delete right.\n");
	}
	else if (right_.compare ("write") == 0)
	{
		if (m_system->revoke_write (owner_, friend_, file_))
			printf ("Success deleting right.\n");
		else
			fprintf (stderr, "Error, couldn't delete right.\n");
	}
	else
	{
		fprintf (stderr, "Error, invalid right name.\n");
	}
}

void system_util_t::print (std::string what_)
{
	// print user and or file information from system
	unsigned i,j;
	if (what_.compare ("users") == 0 ||
	    what_.compare ("all") == 0)
	{
		printf ("Users:\t");
		if (m_system->num_users () == 0)
			printf ("None.\n");
		else
		{
			for (i=0; i < m_system->num_users (); i++)
				printf ("%s:%u ",
					m_system->user (i).username ().c_str (),
					m_system->user (i).uid ());
			printf ("\n");
		}
	}
	if (what_.compare ("files") == 0 ||
	    what_.compare ("all") == 0)
	{
		printf ("Files:\n");
		if (m_system->num_files () == 0)
			printf ("None.\n");
		else
		{
			for (i=0; i < m_system->num_files (); i++)
			{
				file_t file = m_system->file (i);
				printf ("%s:%u --- ",
					file.name ().c_str (),
					file.id ());
				for (j=0; j < m_system->file (i).num_rights (); j++)
				{
					right_t right = file.right (j);
					user_t user ("tmp", 0);
					m_system->user (right.uid (), user);
					printf ("%s:%s ",
						user.username ().c_str (),
						right.right_as_string ().c_str ());
				}
				printf ("\n");
			}
		}
	}
}

bool system_util_t::username_sizecheck (std::string username_)
{
	if (username_.size () == 0)
	{
		fprintf (stderr, "Error, username length must be greater than 0.\n");
		return true;
	}
	return false;
}

bool system_util_t::filename_sizecheck (std::string filename_)
{
	if (filename_.size () == 0)
	{
		fprintf (stderr, "Error, filename length must be greater than 0.\n");
		return true;
	}
	return false;
}
