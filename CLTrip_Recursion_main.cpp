#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <algorithm>

#include "Trip.h"
using namespace std;

int main()
{
	vector<college> TO_VISIT; //provide so that function can fill it
	Trip MY_TRIP = COLLEGE_TRIP_PLANNER("Distances.csv", TO_VISIT);
	
	MY_TRIP.COLLEGES_OF_TRIP(TO_VISIT); // extract just the colleges from MY_TRIP
	
	cout << endl << endl;
	MY_TRIP.print_trip();
	cout << endl << endl;
	cout << "COLLEGES ON THE TRIP:" << endl;
	for (int i = 0; i < TO_VISIT.size(); ++i)
		cout << TO_VISIT[i].schoolName << endl;
	cout << endl;

	return 0;
}

