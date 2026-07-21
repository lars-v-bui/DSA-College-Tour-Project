#include "Souvenirs.h"
#include "Trip.h"
#include <iomanip>
#include <fstream>


int main() 
{
	Table college_distances;
	vector<string> colleges;

	college campusitem;
	vector<college> campusList;

	read_colleges("Distances.csv", college_distances);
	college_distances.sort_by_distance();

	college_distances.all_destinations(colleges);

	int select;
	int triplength;

	cout << endl;
	cout << "Select your starting point by number [1-" << colleges.size()
		<< "]: \n\n";

	for (int i = 0; i < colleges.size(); ++i)
		cout << setw(6) << "[" << i + 1 << "]" << colleges[i] << endl;


	cout << endl;
	cout << "Selection: ";
	cin >> select;
	select--;
	cout << endl;
	cout << "How many colleges do you plan to visit on this trip [1-"
		<< colleges.size() << "]: ";
	cin >> triplength;
	cout << endl;

	Trip mytrip(college_distances);
	mytrip.plan_trip(triplength, colleges[select]);
	cout << endl << endl;

	mytrip.print_trip();

	//what Diane needs:
	//vector<college> TO_VISIT;	//create a vector
	mytrip.COLLEGES_OF_TRIP(campusList);


	Souvenir souv(campusList); // object for constructor; getting colleges list

	vector<souvenirItem> souvenirs;


	souv.read_souvenirs("Souvenirs.csv", souvenirs);

	souv.pickSouvenirsToBuy();

	souv.showTotalByCampus();

	souv.showGrandTotal();


	return 0;
}