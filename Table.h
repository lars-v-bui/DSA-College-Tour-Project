#ifndef TABLE_H_
#define TABLE_H_

#include "Entry.h"
#include <vector>
using namespace std;

// Table is a vector of pointers to Entry Objects
class Table
{
public:
	Table()
	{}

	Table(const Table&);
	
	~Table()
	{
	}
	
	Table& operator =(const Table&);

	void add_entry(Entry e);
	void remove_entry(string);

	void print() const;
	void all_destinations(vector<string>&);

	void sort_by_distance();
	
	friend class Trip; // class Trip can access class Table directly

private:
	vector<Entry> entries;

};

void read_colleges(string, Table&);
bool less_distance(Entry e1, Entry e2);

#endif