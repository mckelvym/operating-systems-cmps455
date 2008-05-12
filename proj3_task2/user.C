// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 3 - File Protection via ACLs
// May 11, 2008

#include <cassert>
#include "user.H"

user_t::user_t (char *username_, unsigned uid_)
{
	assert (uid_ >= 0);
	assert (username_ != NULL);
	std::string tmp (username_);
	m_username = tmp;
	m_uid = uid_;
}

user_t::user_t (std::string username_, unsigned uid_)
{
	assert (uid_ >= 0);
	assert (username_.size () > 0);
	m_username = username_;
	m_uid = uid_;
}

user_t::user_t (const user_t &user_)
{
	assert (user_.uid () >= 0);
	assert (user_.username ().size () > 0);
	m_username = user_.username ();
	m_uid = user_.uid ();
}

std::string user_t::username () const
{
	return m_username;
}

unsigned user_t::uid () const
{
	return m_uid;
}

bool user_t::operator==(const user_t &user_) const
{
	return (m_uid == user_.m_uid) ||
		(m_username.compare (user_.m_username) == 0);
}

bool user_t::operator!=(const user_t &user_) const
{
	return !(*this == user_);
}

bool user_t::operator<(const user_t &user_) const
{
	return m_uid < user_.m_uid;
}

bool user_t::uid_compare (user_t &u1_, user_t &u2_)
{
	return (u1_.uid () == u2_.uid ());
}

bool user_t::username_compare (user_t &u1_, user_t &u2_)
{
	return (u1_.username ().compare (u2_.username ()) == 0);
}
