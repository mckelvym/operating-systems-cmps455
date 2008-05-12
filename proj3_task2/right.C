// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 3 - File Protection via ACLs
// May 11, 2008

#include <cassert>
#include "right.H"

right_t::right_t (unsigned uid_, right_type_t right_type_)
{
	assert (uid_ >= 0);
	m_uid = uid_;
	m_right_type = right_type_;
}

right_t::right_t (user_t user_, right_type_t right_type_)
{
	assert (user_.uid () >= 0);
	assert (user_.username ().size () > 0);
	m_uid = user_.uid ();
	m_right_type = right_type_;
}

right_t::right_t (const right_t &right_)
{
	assert (right_.uid () >= 0);
	m_uid = right_.uid ();
	m_right_type = right_.right_type ();
}

unsigned right_t::uid () const
{
	return m_uid;
}

right_t::right_type_t right_t::right_type () const
{
	return m_right_type;
}

std::string right_t::right_as_string () const
{
	if (is_owner ())
		return "owner";
	if (is_read ())
		return "read";
	if (is_write ())
		return "write";
	return "unknown";
}

bool right_t::is_owner () const
{
	return m_right_type == OWNER;
}

bool right_t::is_read () const
{
	return m_right_type == READ;
}

bool right_t::is_write () const
{
	return m_right_type == WRITE;
}

bool right_t::operator==(const right_t &right_) const
{
	return ((m_uid == right_.m_uid) &&
		(m_right_type == right_.m_right_type));
}

bool right_t::operator<(const right_t &right_) const
{
	if (m_uid < right_.m_uid)
		return true;
	if (m_uid == right_.m_uid &&
	    m_right_type < right_.m_right_type)
		return true;
	return false;
}

bool right_t::is_owner_right (right_t u_)
{
	return u_.is_owner ();
}

bool right_t::is_read_right (right_t u_)
{
	return u_.is_read ();
}

bool right_t::is_write_right (right_t u_)
{
	return u_.is_write ();
}
