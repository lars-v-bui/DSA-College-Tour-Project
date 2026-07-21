#include "Table.h"
#include <iostream>
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>
using namespace std;

Table::Table(const Table& tab)
{
	entries.clear();
	for (int i = 0; i < tab.entries.size(); ++i)
	{
		Entry* newe = new Entry(tab.entries[i].get_from(),
			tab.entries[i].get_to(),
			tab.entries[i].get_distance());
		entries.push_back(*newe);
	}
}

Table& Table::operator = (const Table& tab)
{
	entries.clear();
	for (int i = 0; i < tab.entries.size(); ++i)
	{
		Entry* newe = new Entry(tab.entries[i].get_from(),
			tab.entries[i].get_to(),
			tab.entries[i].get_distance());
		entries.push_back(*newe);
	}
	return *this;
}

void Table::add_entry(Entry e)
{
	entries.push_back(e);
}

void Table::remove_entry(string college)
{
	vector<Entry>::const_iterator itr = entries.begin();
	while (true)
	{
		if (itr == entries.end())
			break;

		cout << "checking to erase ";
		(*itr).print();

		if ((*itr).get_from() == college ||
			(*itr).get_to() == college)
		{
			
			entries.erase(itr);
			cout << "erased " << college << endl;
		}
		else
			++itr;
		cout << " ..." << endl;
		entries.end();
		cout << " ......." << endl;
	}
}

void Table::print() const
{
		cout << "Table of Colleges and their Distances:" << endl << endl;
		for (int i = 0; i < entries.size(); ++i)
			entries[i].print();
		cout << endl;
}

void Table::all_destinations(vector<string>& alldest)
{
	string next;
	alldest.clear();
	for (int i = 0; i < entries.size(); ++i)
	{
		next = entries[i].get_from();
		if (find(alldest.begin(), alldest.end(), next) != alldest.end())
			continue; // item already included in alldest;
		alldest.push_back(next);
	}
}

bool less_distance(Entry e1 , Entry e2)
{
	int d1 = e1.get_distance();
	int d2 = e2.get_distance();
	return d1 < d2;
}

void Table::sort_by_distance()
{
	sort(entries.begin(), entries.end(), less_distance);
}

void read_colleges(string filename, Table& distances)
{
	ifstream inp;
	inp.open(filename);
	if (!inp.is_open())
	{
		cout << "Failure to open file" << endl;
		return;
	}

	string nextline;
	string word1, word2, word3;
	getline(inp, nextline); // read off first line of file (just header, no data)

	getline(inp, word1, ',');   // word1 is the from-college (first read)
	while (!inp.fail())
	{
		if (word1 == "\"University of California")
		{
			word1 = word1.substr(1, word1.length() - 1);  // special handling for UC strings ..."
			string rest;
			getline(inp, rest, ',');
			rest = rest.substr(0, rest.length() - 1);
			word1 = word1 +"," + rest;
		}

		getline(inp, word2, ',');   // word2 is to-collee 

		if (word2 == "\"University of California")
		{
			word2 = word2.substr(1, word2.length() - 1);  // special handling for UC strings ..."
			string rest;
			getline(inp, rest, ',');
			rest = rest.substr(0, rest.length() - 1);
			word2 = word2 + "," + rest;

			//cout << "redone word2: " << word2 << endl;
		}

		getline(inp, word3); // word3 is the distance as string of digits

		//cout << word1 << " *** " << word2 << " *** " << word3 << endl;

		int dist;
		stringstream sst(word3);
		sst >> dist;             // converting string of digits to integer

		Entry* newentry = new Entry(word1, word2, dist);

		//newentry->print();

		distances.add_entry(*newentry);

		getline(inp, word1, ','); // back to reading next from-college 
	}
	inp.close();
	return;
}