#ifndef ENTRY_H_
#define ENTRY_H_ 
#include <iostream>
using namespace std;

// Entry is from-college, to-college, distance from/to
class Entry
{
public:
	Entry()
	{}

	Entry(string x, string y, int z)
		: from(x), to(y), distance(z)
	{}

	Entry(const Entry& e)
		: from(e.from), to(e.to), distance(e.distance)
	{}

	~Entry() {}

	Entry& operator =(const Entry& e) // NEW 3/3
	{
		from = e.from;
		to = e.to;
		distance = e.distance;
		return *this;
	}

	string get_from() const { return from; }
	string get_to() const { return to; }
	int get_distance() const { return distance; }

	void print() const
	{
		cout << from << " --> " << to << "(" << distance << ")" << endl;
	}
private:
	string from;
	string to;
	int distance;
};


#endif