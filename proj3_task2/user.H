// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 3 - File Protection via ACLs
// May 11, 2008

#ifndef USER_H
#define USER_H

#include <string>

class user_t
{
public:
	// Create a new user
	user_t (char *username_, unsigned uid_);
	user_t (std::string username_, unsigned uid_);
	user_t (const user_t &user_);

	// Get username
	std::string username () const;

	// Get user id
	unsigned uid () const;

	// Compare users
	bool operator==(const user_t &user_) const;
	bool operator!=(const user_t &user_) const;
	bool operator<(const user_t &user_) const;

	// Compare users based on user id
	static bool uid_compare (user_t &u1_, user_t &u2_);

	// Compare users based on username
	static bool username_compare (user_t &u1_, user_t &u2_);
private:
	// This user's username
	std::string m_username;

	// This user's user id
	unsigned m_uid;
};

#endif
