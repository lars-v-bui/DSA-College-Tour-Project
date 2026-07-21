#ifndef TRIP_H_
#define TRIP_H_

#include "Table.h"
#include <vector>

using namespace std;

// Trip object keeps a vector of Entries; the .to of one Entry is the .from of the next Entry;
// The colleges on the trip are in sequence of .from'ss of the Entries in the vector; 
// the distances between two subsequent colleges A and B is the .distance of B; distances
// are added to compute total distance of Trip;

struct college
{
	string schoolName;
};


class Trip
{
public:
	Trip()
	{}

	Trip(const Table&, const vector<string>&);

	Trip(const Trip&);

	~Trip()
	{
	}

	Trip& operator =(const Trip&); // NEW 3/3

	void add_to_trip(Entry);
	void allstops(vector<string>&) const;
	int total_stops() const { return thetrip.size(); }
	int total_distance() const;
	bool in_trip(string) const;
	bool in_custom(string) const;
	
	void print_trip() const;

	void plan_trip(int, string);
	void plan_trip_rec(int, string); // RECURSIVE TRIP MAKING ...

	void COLLEGES_OF_TRIP(vector<college>&) const; 

private:

	vector<Entry> thetrip;
	vector<Entry> college_map;
	vector<string> custom;
	
};

// TRIP PLANNING FUNCTION

Trip COLLEGE_TRIP_PLANNER(string, vector<college>&); // NEW 3/3

#endif

