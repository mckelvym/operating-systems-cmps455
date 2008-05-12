// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 3 - File Protection via ACLs
// May 11, 2008

#ifndef SYSTEM_H
#define SYSTEM_H

#include <vector>
#include "user.H"
#include "file.H"
#include "right.H"

class system_t
{
public:
	// Easy string-based representation of a right
	class system_info_t
	{
	public:
		system_info_t ();
		system_info_t (std::string username_, std::string right_);
		void clear ();
		void set (std::string username_, std::string right_);
		std::string username ();
		std::string right ();
	private:
		std::string m_username;
		std::string m_right;
	};

	// Create a new system
	system_t ();
	system_t (const system_t &system_);

	// Add a new user to the system
	bool create (std::string username_);
	bool create (user_t user_);
	// Add a new file to the system
	bool create (user_t user_, std::string filename_);
	bool create (user_t user_, file_t file_);

	// Give rights from one user (owner) to another based on file
	bool confer_own (user_t owner_, user_t friend_, file_t file_);
	bool confer_read (user_t owner_, user_t friend_, file_t file_);
	bool confer_write (user_t owner_, user_t friend_, file_t file_);
	bool confer_all (user_t owner_, user_t friend_, file_t file_);

	// Revoke rights from one user (owner) from another based on file
	bool revoke_own (user_t owner_, user_t xfriend_, file_t file_);
	bool revoke_read (user_t owner_, user_t xfriend_, file_t file_);
	bool revoke_write (user_t owner_, user_t xfriend_, file_t file_);
	bool revoke_all (user_t owner_, user_t xfriend_, file_t file_);

	// Remove a user from the system
	bool destroy (user_t user_);
	// Remove a file from the system
	bool destroy (user_t user_, file_t file_);

	// Check if a user exists
	bool user_exists (std::string username_);
	// lookup username by uid
	bool username (unsigned uid_, std::string &username_);
	// lookup uid by username
	bool uid (std::string username_, unsigned &uid_);
	// lookup user by uid
	bool user (unsigned uid_, user_t &user_);
	// lookup user by username
	bool user (std::string username_, user_t &user_);
	// Find the number of users in the system
	unsigned num_users ();
	// Access the nth user in the system
	user_t const &user (unsigned u_);

	// Check if a file exists
	bool file_exists (std::string filename_);
	// lookup filename by fid
	bool filename (unsigned fid_, std::string &filename_);
	// lookup fid by filename
	bool fid (std::string filename_, unsigned &fid_);
	// lookup file by fid
	bool file (unsigned fid_, file_t &file_);
	// lookup file by filename
	bool file (std::string filename_, file_t &file_);
	// Find the number of files in the system
	unsigned num_files ();
	// Access the nth file in the system
	file_t const &file (unsigned f_);

	// Check if a user has right associated with a file
	bool is_owner (user_t &user_, file_t &file_);
	bool is_reader (user_t &user_, file_t &file_);
	bool is_writer (user_t &user_, file_t &file_);

	// Get string-based list of files owned/readable/writeable by username
	std::vector<std::string> get_files_owned (std::string username_);
	std::vector<std::string> get_files_readable (std::string username_);
	std::vector<std::string> get_files_writable (std::string username_);

	// Get a copy of the access control list associated with a filename
	std::vector<system_t::system_info_t> get_access_control_list (
		std::string filename_);
private:
	// Revoke all rights based on a file, used only when deleting a user
	void revoke_all (unsigned uid_, file_t &file_);

	// List of users and files in the system
	std::vector<user_t> m_users;
	std::vector<file_t> m_files;
};

#endif
