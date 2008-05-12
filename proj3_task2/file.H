// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 3 - File Protection via ACLs
// May 11, 2008

#ifndef FILE_H
#define FILE_H

#include <string>
#include <vector>
#include "right.H"

class file_t
{
public:
	// Create a new file
	file_t (char *name__, unsigned id_);
	file_t (std::string name_, unsigned id_);
	file_t (const file_t &file_);

	// Get the filename of this file
	std::string name () const;

	// Get the inode number of this file
	unsigned id () const;

	// Find the number of rights associated with this file
	unsigned num_rights () const;

	// Find the number of owners on this file
	unsigned num_owner_rights () const;

	// Get a specific numbered right in the chain
	right_t const &right (unsigned r_);

	// See if a right has already been added
	bool right_exists (right_t &right_) const;

	// Add a new right to this file
	bool add_right (right_t right_);

	// Remove a right from this file
	bool remove_right (right_t right_);

	// Clear the set of rights associated with this file
	void clear_rights ();

	// Return user id of first found owner
	unsigned get_first_owner_uid () const;

	// Compare files
	bool operator==(const file_t &file_) const;
	bool operator<(const file_t &file_) const;

	// Compare files based on inode number
	static bool fid_compare (file_t &f1_, file_t &f2_);

	// Compare files based on filename
	static bool filename_compare (file_t &f1_, file_t &f2_);
private:
	// The name associated with this file
	std::string m_name;

	// The inode number associated with this file
	unsigned m_id;

	// This list of rights associated with this file
	std::vector<right_t> m_acl;
};
#endif
