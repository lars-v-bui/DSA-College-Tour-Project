#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include "Trip.h"

using namespace std;

// whole struct: campus, souvenir, price
// contains whole line
struct souvenirItem 
{
	string school;
	string name; // souvenir name
	double price = 0.00; // souvenir price
	int id;
};

//struct college
//{
//	string schoolName;
//};

class Purchase
{
private:
	vector<souvenirItem> itemsPurchased;

public:
	souvenirItem item;

	Purchase() {}

	void purchaseSouvenir(souvenirItem item)
	{
		itemsPurchased.push_back(item); // storing the item you chose in vector
	}

	void displayPurchases()
	{
		cout << "Items Purchased:\n";
		for (auto& souvenir : itemsPurchased)
		{
			//cout << "Campus: " << souvenir.school << ", Souvenir: " << souvenir.name << ", Price: $" << souvenir.price << endl;
			cout << souvenir.school << ":\n"
				<< souvenir.name << ", $" << souvenir.price << endl;
		}
	}

	void totalByCampus()
	{
		unordered_map<string, double> campusTotal;

		for (auto& souvenir : itemsPurchased)
		{
			campusTotal[souvenir.school] += souvenir.price; // totalling campus souvenirs bought
		}

		for (auto& items : campusTotal)
		{
			cout << "\nTotal for " << items.first << ": $" << items.second << endl;
		}

	}

	void grandTotalPurchases()
	{
		double grandTotal = 0;

		cout << "\nGrand Total Souvenirs Purchased:\n";
		for (auto& souvenir : itemsPurchased)
		{
			grandTotal += souvenir.price; // totalling all souvenirs
		}

		cout << "$" << grandTotal << endl;
	}

};

class Souvenir
{
private:
	vector<souvenirItem> campusSouvenirsList;
	vector<college> collegeList; // using struct from Lars' file
	Purchase purchaseItems; // store the purchases you made

public:

	Souvenir() {} // default constructor

	Souvenir(vector<college> listOfColleges)
	{
		this->collegeList = listOfColleges;
	}

	/*Souvenir(const string& school, const string& name, double price)
	{
		this->school = school;
		this->name = name;
		this->price = price;
		
	}*/

	/*void print() const
	{
		cout << "Campus: " << school << ", Souvenir: " << name << ", Price: $" << price << endl;
	}*/

	void read_souvenirs(string fileName, vector<souvenirItem> souvenirs)
	{
		int i = 1;

		ifstream infile(fileName);

		if (!infile.is_open())
		{
			cout << "Error opening file.\n\n";

			exit(1);
		}

		string line;

		getline(infile, line);

		while (getline(infile, line))
		{
			souvenirItem item;
			istringstream s(line);
			string campusName, souvenirName, school;
			string dummyField;
			double price = 0;

			if (line[0] == '"')
			{
				getline(s, dummyField, '"');
				getline(s, campusName, '"');
				getline(s, dummyField, ',');
			}
			else
				getline(s, campusName, ',');

			item.school = campusName;

			getline(s, souvenirName, ',');

			if (getline(s, campusName))
			{
				price = stod(campusName); // string to double
			}

			item.name = souvenirName;
			item.price = price;

			item.id = i++;

			souvenirs.push_back(item);

		}

		infile.close();

		this->campusSouvenirsList = souvenirs;

	}

	void findSouvenirs(string collegeName)
	{
		cout << "Souvenirs at " << collegeName << ":\n";

		for (auto& campusName : campusSouvenirsList)
		{
			if (campusName.school == collegeName)
			{
				cout << "\t[" << campusName.id << "] " << campusName.name << ": $"  << campusName.price << endl;
			}
		}

	}

	void findOneSouvenir(string collegeName, int itemNum)
	{
		for (auto& souvenir : campusSouvenirsList)
		{
			if (itemNum == souvenir.id && collegeName == souvenir.school) // if the souvenir you want equals the souvenir in the list
			{
				purchaseItems.purchaseSouvenir(souvenir); // push onto the vector of itemsPurchased to store it
			}
		}

	}

	void pickSouvenirsToBuy()
	{
		for (auto& campusName : collegeList)
		{
			findSouvenirs(campusName.schoolName); // find the school

			char answer = 'N';
			//string itemYouChoose;
			int chooseNum;

			do {
				
				cout << "Do you want to buy a souvenir from this campus? (Y/N): ";
				cin >> answer;

				if (toupper(answer) != 'Y' && toupper(answer) != 'N')
				{
					cout << "Please enter Y or N: ";
					cin >> answer;
				}

				if (toupper(answer) == 'Y')
				{
					cin.ignore();
					cout << "Which souvenir would you like to buy?: ";
					cin >> chooseNum;


					findOneSouvenir(campusName.schoolName, chooseNum); // compare what you chose to struct souvenir


				}
				else
					cout << endl;


			} while (toupper(answer) == 'Y');

		}

		purchaseItems.displayPurchases();

	}

	void showTotalByCampus()
	{
		purchaseItems.totalByCampus();
	}

	void showGrandTotal()
	{
		purchaseItems.grandTotalPurchases();
	}

};

