// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 3 - File Protection via ACLs
// May 11, 2008

#include <cassert>
#include "file.H"

file_t::file_t (char *name_, unsigned id_)
{
	assert (m_id >= 0);
	assert (name_ != NULL);
	std::string tmp (name_);
	m_name = tmp;
	m_id = id_;
}

file_t::file_t (std::string name_, unsigned id_)
{
	assert (id_ >= 0);
	assert (name_.size () > 0);
	m_name = name_;
	m_id = id_;
}

file_t::file_t (const file_t &file_)
{
	assert (file_.id () >= 0);
	assert (file_.name ().size () > 0);
	m_name = file_.name ();
	m_id = file_.id ();
	m_acl = file_.m_acl;
}

std::string file_t::name () const
{
	return m_name;
}

unsigned file_t::id () const
{
	return m_id;
}

unsigned file_t::num_rights () const
{
	return m_acl.size ();
}

unsigned file_t::num_owner_rights () const
{
	// find the number of owners on a file
	return std::count_if (m_acl.begin (), m_acl.end (),
			      right_t::is_owner_right);
}

right_t const &file_t::right (unsigned r_)
{
	assert (r_ >= 0 && r_ < num_rights ());
	return m_acl[r_];
}

bool file_t::right_exists (right_t &right_) const
{
	// test if a right exists in the system already
	return (std::search (m_acl.begin (), m_acl.end (),
			     &right_, &right_+1) !=
		m_acl.end ());
}

bool file_t::add_right (right_t right_)
{
	// check if right exits
	std::vector<right_t>::iterator it;
	it = std::search (m_acl.begin (), m_acl.end (),
			  &right_, &right_+1);
	if (it != m_acl.end ()) return true;

	// if not, add it
	m_acl.push_back (right_);
	std::sort (m_acl.begin (), m_acl.end ());
	return true;
}

bool file_t::remove_right (right_t right_)
{
	// check if right exits
	std::vector<right_t>::iterator it;
	it = std::search (m_acl.begin (), m_acl.end (),
			  &right_, &right_+1);
	if (it == m_acl.end ()) return true;

	// if so, remove it
	m_acl.erase (it);
	return true;
}

void file_t::clear_rights ()
{
	// remove right list
	m_acl.clear ();
}

unsigned file_t::get_first_owner_uid () const
{
	// get the uid of the first owner in the list
	assert (num_owner_rights () >= 1);
	return (std::find_if (m_acl.begin (), m_acl.end (), right_t::is_owner_right))->uid ();
}

bool file_t::operator==(const file_t &file_) const
{
	return (m_id == file_.m_id) ||
		(m_name.compare (file_.m_name) == 0);
}

bool file_t::operator<(const file_t &file_) const
{
	return m_id < file_.m_id;
}

bool file_t::fid_compare (file_t &f1_, file_t &f2_)
{
	return (f1_.id () == f2_.id ());
}

bool file_t::filename_compare (file_t &f1_, file_t &f2_)
{
	return (f1_.name ().compare (f2_.name ()) == 0);
}
