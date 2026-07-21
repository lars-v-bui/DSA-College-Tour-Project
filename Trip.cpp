#include "Trip.h"
#include <vector>
#include <iomanip>
using namespace std;


Trip::Trip(const Table& table, const vector<string>& cust)
{
	college_map.clear();
	
	for (int i = 0; i < table.entries.size(); ++i)
	{
		Entry* e = new Entry(table.entries[i].get_from(), table.entries[i].get_to(),
			table.entries[i].get_distance());
		college_map.push_back(*e);
	}
	custom.clear();
	for (int i = 0; i < cust.size(); ++i)
		custom.push_back(cust[i]);

}

Trip::Trip(const Trip& t)
{
	thetrip.clear();
	college_map.clear();
	custom.clear();

	for (int i = 0; i < t.thetrip.size(); ++i)
	{
		Entry* e = new Entry(t.thetrip[i].get_from(), t.thetrip[i].get_to(),
			t.thetrip[i].get_distance());
		thetrip.push_back(*e);
	}

	for (int i = 0; i < t.college_map.size(); ++i)
	{
		Entry* e = new Entry(t.college_map[i].get_from(), t.college_map[i].get_to(),
					t.college_map[i].get_distance());
		college_map.push_back(*e);
	}

	for (int i = 0; i < t.custom.size(); ++i)
		custom.push_back(t.custom[i]);
}

Trip& Trip::operator =(const Trip& t) // NEW 3/3
{
	thetrip.clear();
	college_map.clear();
	custom.clear();

	for (int i = 0; i < t.thetrip.size(); ++i)
	{
		Entry* e = new Entry(t.thetrip[i].get_from(), t.thetrip[i].get_to(),
			t.thetrip[i].get_distance());
		thetrip.push_back(*e);
	}

	for (int i = 0; i < t.college_map.size(); ++i)
	{
		Entry* e = new Entry(t.college_map[i].get_from(), t.college_map[i].get_to(),
					t.college_map[i].get_distance());
		college_map.push_back(*e);
	}

	for (int i = 0; i < t.custom.size(); ++i)
		custom.push_back(t.custom[i]);

	return *this;
}


void Trip::add_to_trip(Entry e)
{
	thetrip.push_back(e);
}

int Trip::total_distance() const
{
	int total = 0;
	for (int i = 0; i < thetrip.size(); ++i)
		total += thetrip[i].get_distance();
	return total;
}

void Trip::allstops(vector<string>& stops) const
{
	stops.clear();
	for (int i = 0; i < thetrip.size(); ++i)
		stops.push_back(thetrip[i].get_from());
}

void Trip::print_trip() const
{ 
	cout << endl << endl;
	cout << "ITINERARY OF YOUR COLLEGE TRIP" << endl << endl;
	for (int i = 0; i < thetrip.size(); ++i)
	{
		//thetrip[i].print();
		cout << "[" << setw(2) << left << i + 1 << "] " << thetrip[i].get_from()
			<< " --- " << thetrip[i].get_distance() << " miles --> "
			<< thetrip[i].get_to() << endl;
	}
	cout << endl;
	cout << "This trip will take " << total_distance() << " miles in total"
		<< endl << endl;
}

// is college part of the trip?
bool Trip::in_trip(string college) const
{
	for (int i = 0; i < thetrip.size(); ++i)
	{
		if (college == thetrip[i].get_from() ||
			college == thetrip[i].get_to())
			return true;
	}
	return false;
}

// is college is in custom selection (if one exists)
bool Trip::in_custom(string college) const
{
	for (int i = 0; i < custom.size(); ++i)
	{
		if (college == custom[i])
			return true;
	}
	return false;
}

// top-level plan_trip function; makes call to recursive 
// plan_trip_rec function
void Trip::plan_trip(int triplength, string start)
{
	thetrip.clear(); // reset thetrip to empty

	plan_trip_rec(triplength, start);
}

// recursively plans trip, adding next closest college
// up to trip to length triplength
void Trip::plan_trip_rec(int triplength, string start) 
{
	if (triplength == 0)
		return;          // base case: when remaing trip length is 0, trip complete;

	bool added = false;
	string from;
	string to;
	
	for (int i = 0; i < college_map.size(); ++i)
	{
		from = college_map[i].get_from();

		if (!custom.empty() && !in_custom(from))
			continue; //from is not in custom list

		to = college_map[i].get_to();

		if (!custom.empty() && !in_custom(to))
			continue; //from is not in custom lis


		if ( from == start)
		{
			
			if (!in_trip(to))
			{
				Entry* nextcoll= new Entry(from, to, 
								college_map[i].get_distance());
				thetrip.push_back(*nextcoll);
				added = true;
			}
		}
		if (added)
			break;
	}
	if (!added)
		return; // no new college can be added to trip
	plan_trip_rec(triplength - 1, to); // college_map);
}

// NEEDED BY DIANE

void Trip::COLLEGES_OF_TRIP(vector<college>& colleges) const
{
	colleges.clear(); // reset to empty; 
	string next;

	for (int i = 0; i < thetrip.size(); ++i)
	{
		next = thetrip[i].get_from();
		college nextcoll;
		nextcoll.schoolName = next;
		colleges.push_back(nextcoll);  // get college from from-portion of Entry
	}
	next = thetrip.back().get_to();
	college nextcoll;
	nextcoll.schoolName = next;
	colleges.push_back(nextcoll);    // last college is in to-portion of last Entry
}

// ************* TOP-LEVEL FUNCTION FOR Part by LVB *************

Trip COLLEGE_TRIP_PLANNER(string csvfile, vector<college>& tovisit )
{
	Table college_distances;
	vector<string> colleges;
	vector<string> custom;

	//*********** reading .csv file of colleges and their distances;

	read_colleges(csvfile, college_distances);
	college_distances.sort_by_distance();

	//************ trip making *****************************
	college_distances.all_destinations(colleges);

	char answ;
	cout << "Do want to customize your college destinations? [y/n] ";
	cin >> answ;
	answ = tolower(answ);

	if (answ == 'y')
	{
		cout << "Indicate y or n for each college to include in your trip ...";
		cout << endl << endl;
		for (int i = 0; i < colleges.size(); ++i)
		{
			cout << setw(6) << "[" << i + 1 << "]" << colleges[i]
				<< " [y/n] ";
			cin >> answ;
			cout << endl;
			answ = tolower(answ);
			if (answ == 'y')
			{
				custom.push_back(colleges[i]);
			}
		}
	}

	int select;
	int triplength;

	int numselects;
	if (custom.empty())
		numselects = colleges.size();
	else
		numselects = custom.size();

	cout << endl;
	cout << "Select your starting point by number [1-" <<
		numselects << "]: " << endl << endl;
	int j = 1;
	for (int i = 0; i < colleges.size(); ++i)
	{
		if (custom.empty())
		{
			cout << setw(6) << "[" << j << "] " << colleges[i] << endl;
			++j;
		}
		else
		{
			// if custom is on, then only print if included in custom
			for (int k = 0; k < custom.size(); ++k)
			{
				if (colleges[i] == custom[k])
				{
					cout << setw(6) << "[" << j << "]" << colleges[i] << endl;
					++j;
					break;
				}
			}
		}
	}

	cout << endl;
	cout << "Selection: ";
	cin >> select;
	select--;

	if (!custom.empty())
	{

		//select is index in list of custom college; find equivalent index i in 
		//large list in college; and set select index i

		for (int i = 0; i < colleges.size(); ++i)
		{
			if (custom[select] == colleges[i])
			{
				select = i;
				break;
			}

		}
	}


	cout << endl;
	cout << "From your starting college, how many colleges do you plan to visit on this trip? [1-" <<
		numselects << "]: ";
	cin >> triplength;
	cout << endl;

	Trip mytrip(college_distances, custom);

	mytrip.plan_trip(triplength, colleges[select]);
	
	mytrip.COLLEGES_OF_TRIP(tovisit); // pass vector tovisit by ref at fct call

	return mytrip;
}
