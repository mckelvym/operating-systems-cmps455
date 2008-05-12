// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 3 - File Protection via ACLs
// May 11, 2008

#ifndef SYSTEM_UTIL_H
#define SYSTEM_UTIL_H

#include <string>
#include <vector>
#include "system.H"
#include "disk_info.H"

class system_util_t
{
public:
	~system_util_t ();
	// Create a new blank system
	system_util_t ();

	// Create a new system and load information from file_
	system_util_t (std::string file_);

	// Save state of program to disk
	void save_disk (std::string file_);

	// Add a new user
	bool adduser (std::string username_);
	// Delete a user
	void deluser (std::string username_);
	// Change current user
	bool chuser (std::string username_);
	// Get current user
	std::string user ();
	// Add a new file
	void addfile (std::string filename_);
	// Delete a file
	void delfile (std::string filename_);
	// List files owned by current user
	void list ();
	// List files owned by username_
	void list (std::string username_);
	// Show access list for filename_
	void show (std::string filename_);
	// Add a new access right to a file
	void addright (std::string friend_username_,
		       std::string right_, std::string filename_);
	// Remove an access right from a file
	void delright (std::string xfriend_username_,
		       std::string right_, std::string filename_);
	// Print user and or file information in the system
	void print (std::string what_);

private:
	// Check if string is zero size
	bool username_sizecheck (std::string username_);
	bool filename_sizecheck (std::string filename_);

	// Current user of the system
	std::string m_user;

	// Current system
	system_t *m_system;

	// Disk reader/writer
	disk_info_t *m_disk;
};

#endif
