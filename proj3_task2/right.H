// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 3 - File Protection via ACLs
// May 11, 2008

#ifndef RIGHT_H
#define RIGHT_H

#include "user.H"

class right_t
{
public:
	// The collection of rights in the system
	enum right_type_t
	{
		OWNER, READ, WRITE
	};

	// Create a new right
	right_t (unsigned uid_, right_type_t right_type_);
	right_t (user_t user_, right_type_t right_type_);
	right_t (const right_t &right_);

	// Get the user id associated with this right
	unsigned uid () const;

	// Get the type of right 
	right_type_t right_type () const;

	// Get string representation of right
	std::string right_as_string () const;

	// Quick is this owner type right
	bool is_owner () const;

	// Quick is this read type right
	bool is_read () const;

	// Quick is this write type right
	bool is_write () const;

	// Compare rights
	bool operator==(const right_t &right_) const;
	bool operator<(const right_t &right_) const;

	// For searches, what type of right
	static bool is_owner_right (right_t u_);
	static bool is_read_right (right_t u_);
	static bool is_write_right (right_t u_);
private:
	// User id associated with this right
	unsigned m_uid;

	// What type of right this is
	right_type_t m_right_type;
};

#endif
