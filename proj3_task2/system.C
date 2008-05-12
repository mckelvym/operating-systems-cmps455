// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 3 - File Protection via ACLs
// May 11, 2008

#include <cassert>
#include "system.H"

system_t::system_t ()
{
}

system_t::system_t (const system_t &system_)
{
	m_users = system_.m_users;
	m_files = system_.m_files;
}

bool system_t::create (std::string username_)
{
	// add new user to system
	if (m_users.size () == 0)
	{
		// first user has uid 0
		user_t firstuser (username_, 0);
		m_users.push_back (firstuser);
		return true;
	}
	else
	{
		user_t search (username_, 0);
		std::vector<user_t>::iterator it;

		it = std::search (m_users.begin (), m_users.end (),
				  &search, &search+1,
				  user_t::username_compare);

		if (it != m_users.end ())
			return false;
		user_t user_ (username_, user (m_users.size ()-1).uid () + 1);
		m_users.push_back (user_);
		std::sort (m_users.begin (), m_users.end ());
		return true;
	}
}

bool system_t::create (user_t user_)
{
	assert (user_.uid () >= 0);
	assert (user_.username ().size() > 0);
	if (std::search (m_users.begin (), m_users.end (),
			 &user_, &user_+1) ==
	    m_users.end ())
	{
		m_users.push_back (user_);
		std::sort (m_users.begin (), m_users.end ());
		return true;
	}
	return false;
}

bool system_t::create (user_t user_, std::string filename_)
{
	// create a new file and make user_ the owner of it
	bool user_found;
	user_found = (std::search (m_users.begin (), m_users.end (),
				   &user_, &user_+1) !=
		      m_users.end ());
	if (!user_found) return false;

	unsigned id = (num_files () > 0)? m_files[m_files.size ()-1].id ()+1 : 1;
	file_t file_ (filename_, id);
	if (std::search (m_files.begin (), m_files.end (),
			 &file_, &file_+1,
			 file_t::filename_compare) ==
	    m_files.end ())
	{
		file_.clear_rights ();
		right_t right (user_, right_t::OWNER);
		if (!file_.add_right (right))
			return false;
		m_files.push_back (file_);
		std::sort (m_files.begin (), m_files.end ());
		return true;
	}
	return false;
}

bool system_t::create (user_t user_, file_t file_)
{
	// create a new file and make user_ the owner of it
	bool user_found;
	user_found = (std::search (m_users.begin (), m_users.end (),
				   &user_, &user_+1) !=
		      m_users.end ());
	if (!user_found) return false;

	if (std::search (m_files.begin (), m_files.end (),
			 &file_, &file_+1) ==
	    m_files.end ())
	{
		file_.clear_rights ();
		right_t right (user_, right_t::OWNER);
		if (!file_.add_right (right))
			return false;
		m_files.push_back (file_);
		std::sort (m_files.begin (), m_files.end ());
		return true;
	}
	return false;
}

bool system_t::confer_own (user_t owner_, user_t friend_, file_t file_)
{
	// confer rights for file
	// owner_ must own file_
	// owner_ and friend_ must exist in system
	// file_ must exist in system
	bool user_found;
	user_found = (std::search (m_users.begin (), m_users.end (),
				   &friend_, &friend_+1) !=
		      m_users.end ());
	if (!user_found) return false;
	if (!is_owner (owner_, file_)) return false;
	right_t right (friend_, right_t::OWNER);
	std::vector<file_t>::iterator it;
	it = std::search (m_files.begin (), m_files.end (),
			  &file_, &file_+1);
	if (!it->add_right (right))
		return false;
	return true;
}

bool system_t::confer_read (user_t owner_, user_t friend_, file_t file_)
{
	// confer rights for file
	// owner_ must own file_
	// owner_ and friend_ must exist in system
	// file_ must exist in system
	bool user_found;
	user_found = (std::search (m_users.begin (), m_users.end (),
				   &friend_, &friend_+1) !=
		      m_users.end ());
	if (!user_found) return false;
	if (!is_owner (owner_, file_)) return false;
	right_t right (friend_, right_t::READ);
	std::vector<file_t>::iterator it;
	it = std::search (m_files.begin (), m_files.end (),
			  &file_, &file_+1);
	if (!it->add_right (right))
		return false;
	return true;
}

bool system_t::confer_write (user_t owner_, user_t friend_, file_t file_)
{
	// confer rights for file
	// owner_ must own file_
	// owner_ and friend_ must exist in system
	// file_ must exist in system
	bool user_found;
	user_found = (std::search (m_users.begin (), m_users.end (),
				   &friend_, &friend_+1) !=
		      m_users.end ());
	if (!user_found) return false;
	if (!is_owner (owner_, file_)) return false;
	right_t right (friend_, right_t::WRITE);
	std::vector<file_t>::iterator it;
	it = std::search (m_files.begin (), m_files.end (),
			  &file_, &file_+1);
	if (!it->add_right (right))
		return false;
	return true;
}

bool system_t::confer_all (user_t owner_, user_t friend_, file_t file_)
{
	// confer all rights for file
	// owner_ must own file_
	// owner_ and friend_ must exist in system
	// file_ must exist in system
	bool user_found;
	user_found = (std::search (m_users.begin (), m_users.end (),
				   &friend_, &friend_+1) !=
		      m_users.end ());
	if (!user_found) return false;
	if (!is_owner (owner_, file_)) return false;
	if (!confer_own (owner_, friend_, file_)) return false;
	if (!confer_read (owner_, friend_, file_)) return false;
	if (!confer_write (owner_, friend_, file_)) return false;
	return true;
}

bool system_t::revoke_own (user_t owner_, user_t xfriend_, file_t file_)
{
	// revoke rights for file
	// owner_ must own file_
	// owner_ and xfriend_ must exist in system
	// file_ must exist in system
	// do not revoke last owner's rights
	if (!is_owner (owner_, file_)) return false;
	if (file_.num_owner_rights () == 1) return false;

	right_t right (xfriend_, right_t::OWNER);
	std::vector<file_t>::iterator it;
	it = std::search (m_files.begin (), m_files.end (),
			  &file_, &file_+1);
	if (!it->remove_right (right))
		return false;
	return true;
}

bool system_t::revoke_read (user_t owner_, user_t xfriend_, file_t file_)
{
	// revoke rights for file
	// owner_ must own file_
	// owner_ and xfriend_ must exist in system
	// file_ must exist in system
	if (!is_owner (owner_, file_)) return false;

	right_t right (xfriend_, right_t::READ);
	std::vector<file_t>::iterator it;
	it = std::search (m_files.begin (), m_files.end (),
			  &file_, &file_+1);
	if (!it->remove_right (right))
		return false;
	return true;
}

bool system_t::revoke_write (user_t owner_, user_t xfriend_, file_t file_)
{
	// revoke rights for file
	// owner_ must own file_
	// owner_ and xfriend_ must exist in system
	// file_ must exist in system
	if (!is_owner (owner_, file_)) return false;

	right_t right (xfriend_, right_t::WRITE);
	std::vector<file_t>::iterator it;
	it = std::search (m_files.begin (), m_files.end (),
			  &file_, &file_+1);
	if (!it->remove_right (right))
		return false;
	return true;
}

bool system_t::revoke_all (user_t owner_, user_t xfriend_, file_t file_)
{
	// revoke all rights for file
	// owner_ must own file_
	// owner_ and xfriend_ must exist in system
	// file_ must exist in system
	if (!is_owner (owner_, file_)) return false;
	if (!revoke_write (owner_, xfriend_, file_)) return false;
	if (!revoke_read (owner_, xfriend_, file_)) return false;
	right_t right (xfriend_, right_t::OWNER);
	if (!file_.remove_right (right))
		return false;
	return true;
}

void system_t::revoke_all (unsigned uid_, file_t &file_)
{
	// revoke all rights for file based on uid_
	// file could be orphaned without own rights
	right_t own (uid_, right_t::OWNER);
	right_t read (uid_, right_t::READ);
	right_t write (uid_, right_t::WRITE);
	file_.remove_right (write);
	file_.remove_right (read);
	file_.remove_right (own);
}

bool system_t::destroy (user_t user_)
{
	// delete a user from system and associated rights
	std::vector<user_t>::iterator it;
	it = std::search (m_users.begin (), m_users.end (),
			  &user_, &user_+1);
	if (it == m_users.end ())
		return false;
	else
	{
		m_users.erase (it);
		for (unsigned i = 0; i < m_files.size (); i++)
			revoke_all (user_.uid (), m_files[i]);
		return true;
	}
}

bool system_t::destroy (user_t user_, file_t file_)
{
	// delete file from system
	std::vector<file_t>::iterator it;
	it = std::search (m_files.begin (), m_files.end (),
			  &file_, &file_+1);
	if (it == m_files.end ())
		return false;
	else if (!is_owner (user_, file_)) return false;
	else
		m_files.erase (it);
	return true;
}

// lookup username by uid
bool system_t::username (unsigned uid_, std::string &username_)
{
	assert (uid_ >= 0);
	username_.clear ();
	user_t search ("dummy", uid_);
	std::vector<user_t>::iterator it;

	it = std::search (m_users.begin (), m_users.end (),
			  &search, &search+1,
			  user_t::uid_compare);

	if (it != m_users.end ())
	{
		username_ = it->username ();
		return true;
	}
	else return false;
}

// lookup uid by username
bool system_t::uid (std::string username_, unsigned &uid_)
{
	assert (username_.size () > 0);
	uid_ = 1;
	user_t search (username_, uid_);
	std::vector<user_t>::iterator it;

	it = std::search (m_users.begin (), m_users.end (),
			  &search, &search+1,
			  user_t::username_compare);

	if (it != m_users.end ())
	{
		uid_ = it->uid ();
		return true;
	}
	else return false;
}


// lookup user by uid
bool system_t::user (unsigned uid_, user_t &user_)
{
	assert (uid_ >= 0);
	user_t search ("dummy", uid_);
	std::vector<user_t>::iterator it;

	it = std::search (m_users.begin (), m_users.end (),
			  &search, &search+1,
			  user_t::uid_compare);

	if (it != m_users.end ())
	{
		user_ = *it;
		return true;
	}
	else return false;
}

// lookup user by username
bool system_t::user (std::string username_, user_t &user_)
{
	assert (username_.size () > 0);
	user_t search (username_, 1);
	std::vector<user_t>::iterator it;

	it = std::search (m_users.begin (), m_users.end (),
			  &search, &search+1,
			  user_t::username_compare);

	if (it != m_users.end ())
	{
		user_ = *it;
		return true;
	}
	else return false;
}

// get num users
unsigned system_t::num_users ()
{
	return m_users.size ();
}

// get nth user
user_t const &system_t::user (unsigned u_)
{
	assert (u_ >= 0 && u_ < num_users ());
	return m_users[u_];
}

// check if user exists
bool system_t::user_exists (std::string username_)
{
	unsigned tmp_uid;
	return (uid (username_, tmp_uid));
}

// lookup filename by fid
bool system_t::filename (unsigned fid_, std::string &filename_)
{
	assert (fid_ >= 0);
	filename_.clear ();
	file_t search ("dummy", fid_);
	std::vector<file_t>::iterator it;

	it = std::search (m_files.begin (), m_files.end (),
			  &search, &search+1,
			  file_t::fid_compare);

	if (it != m_files.end ())
	{
		filename_ = it->name ();
		return true;
	}
	else return false;
}

// lookup fid by filename
bool system_t::fid (std::string filename_, unsigned &fid_)
{
	assert (filename_.size () > 0);
	fid_ = 1;
	file_t search (filename_, fid_);
	std::vector<file_t>::iterator it;

	it = std::search (m_files.begin (), m_files.end (),
			  &search, &search+1,
			  file_t::filename_compare);

	if (it != m_files.end ())
	{
		fid_ = it->id ();
		return true;
	}
	else return false;
}

// lookup file by fid
bool system_t::file (unsigned fid_, file_t &file_)
{
	assert (fid_ >= 0);
	file_t search ("dummy", fid_);
	std::vector<file_t>::iterator it;

	it = std::search (m_files.begin (), m_files.end (),
			  &search, &search+1,
			  file_t::fid_compare);

	if (it != m_files.end ())
	{
		file_ = *it;
		return true;
	}
	else return false;
}

// lookup file by filename
bool system_t::file (std::string filename_, file_t &file_)
{
	assert (filename_.size () > 0);
	file_t search (filename_, 1);
	std::vector<file_t>::iterator it;

	it = std::search (m_files.begin (), m_files.end (),
			  &search, &search+1,
			  file_t::filename_compare);

	if (it != m_files.end ())
	{
		file_ = *it;
		return true;
	}
	else return false;
}

// get num files
unsigned system_t::num_files ()
{
	return m_files.size ();
}

// get nth file
file_t const &system_t::file (unsigned f_)
{
	assert (f_ >= 0 && f_ < num_files ());
	return m_files[f_];
}

// check if file exists
bool system_t::file_exists (std::string filename_)
{
	unsigned tmp_fid;
	return (fid (filename_, tmp_fid));
}

// check if user is owner of file
bool system_t::is_owner (user_t &user_, file_t &file_)
{
	right_t search (user_, right_t::OWNER);
	return (file_.right_exists (search));
}

// check if user is reader of file
bool system_t::is_reader (user_t &user_, file_t &file_)
{
	right_t search (user_, right_t::READ);
	return (file_.right_exists (search));
}

// check if user is writer of file
bool system_t::is_writer (user_t &user_, file_t &file_)
{
	right_t search (user_, right_t::WRITE);
	return (file_.right_exists (search));
}

std::vector<std::string> system_t::get_files_owned (std::string username_)
{
	user_t user ("dummy", 1);
	std::vector<std::string> return_;
	if (this->user (username_, user))
	{
		for (unsigned i = 0; i < num_files (); i++)
		{
			file_t file (this->file (i));
			if (is_owner (user, file))
				return_.push_back (file.name ());
		}
	}
	return return_;
}

std::vector<std::string> system_t::get_files_readable (std::string username_)
{
	user_t user ("dummy", 1);
	std::vector<std::string> return_;
	if (this->user (username_, user))
	{
		for (unsigned i = 0; i < num_files (); i++)
		{
			file_t file (this->file (i));
			if (is_reader (user, file))
				return_.push_back (file.name ());
		}
	}
	return return_;
}

std::vector<std::string> system_t::get_files_writable (std::string username_)
{
	user_t user ("dummy", 1);
	std::vector<std::string> return_;
	if (this->user (username_, user))
	{
		for (unsigned i = 0; i < num_files (); i++)
		{
			file_t file (this->file (i));
			if (is_writer (user, file))
				return_.push_back (file.name ());
		}
	}
	return return_;
}

std::vector<system_t::system_info_t> system_t::get_access_control_list (
	std::string filename_)
{
	file_t file ("dummy", 1);
	system_info_t system_info;
	std::string username;
	std::vector<system_t::system_info_t> return_;
	if (this->file (filename_, file))
	{
		for (unsigned i = 0; i < file.num_rights (); i++)
		{
			right_t right (file.right (i));
			assert (this->username (right.uid (), username));
			system_info.set (username, right.right_as_string ());
			return_.push_back (system_info);
		}
	}
	return return_;
}


system_t::system_info_t::system_info_t ()
{
	m_username.clear ();
	m_right.clear ();
}

system_t::system_info_t::system_info_t (std::string username_,
				    std::string right_)
{
	assert (username_.size () > 0);
	assert (right_.size () > 0);
	m_username = username_;
	m_right = right_;
}

void system_t::system_info_t::clear ()
{
	m_username.clear ();
	m_right.clear ();
}

void system_t::system_info_t::set (std::string username_,
				    std::string right_)
{
	assert (username_.size () > 0);
	assert (right_.size () > 0);
	m_username = username_;
	m_right = right_;
}

std::string system_t::system_info_t::username ()
{
	return m_username;
}

std::string system_t::system_info_t::right ()
{
	return m_right;
}
