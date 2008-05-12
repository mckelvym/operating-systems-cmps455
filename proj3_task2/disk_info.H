// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 3 - File Protection via ACLs
// May 11, 2008

#ifndef DISK_INFO_H
#define DISK_INFO_H

#include <string>
#include <vector>
#include "system.H"
#include "user.H"
#include "file.H"

class disk_info_t
{
public:
	// Create a new disk reader/writer associated with system_
	disk_info_t (system_t *system_);
	
	// Load system state from file input_
	void read (std::string input_);

	// Save system state to file output_
	void write (std::string output_);

	// Print current system state
	void print_all ();
private:
	// The system associated with this disk reader/writer
	system_t * m_system;
};

#endif

