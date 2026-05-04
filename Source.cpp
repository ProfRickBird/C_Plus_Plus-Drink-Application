/*
Rick Bird
CIS170C
March 24, 2021
Course Project
*/

// import libraries
#include <iostream>
#include <string>
#include <iomanip>    // input/output manipulation -- setprecision, setw
#include <ctime>      // time(0)
#include <fstream>    // read/write to files
using namespace std;

// prototypes
void addRecord();
void deleteRecord();
void searchForRecord();
void displayRecords();
void arrayTutorial();

// global variables
const string FILENAME = "Drinks.txt";

/// Entry point to the application
int main()
{
	// seed the randomizer
	srand(time(0));

	// get password -- three tries and you are out!
	string password = "";
	string appPassword = "abc12345";
	bool success = false;

	for (int i = 0; i < 3; i++)
	{
		cout << "Enter the application password: ";
		cin >> password;

		if (password == appPassword)
		{
			success = true;
			break;
		}
		else
		{
			cout << "\nError. Invalid password. Remember, the password is case sensitive." << endl;
			cout << "Try again.\n" << endl;
		}
	}

	// if password is correct, continue the application.  Otherwise, kill the application
	if (success == true)
		cout << "\nWelcome to the application!\n" << endl;
	else
	{
		cout << "\nGet away from here, you hacker!!!\n" << endl;
		system("pause");
		return -1;
	}

	// get input
	int choice = 0;

	do
	{
		// show menu
		system("cls");
		cout << "Menu\n" << endl;
		cout << "1) Add Drink" << endl;
		cout << "2) Delete Drink" << endl;
		cout << "3) Search for Drink" << endl;
		cout << "4) Show Drinks" << endl;
		cout << "5) Array Tutorial" << endl;
		cout << "6) Exit" << endl;

		// get choice
		cout << "\nEnter your choice: ";
		cin >> choice;   // 2 ENTER

		if (cin.fail())
		{
			cin.clear();
			cin.ignore(100, '\n');
			cout << "\nError. Please use numbers only! No letters or characters!" << endl;
			choice = -1;
		}
		else
		{
			// clear the ENTER key from the keyboard buffer
			cin.ignore(100, '\n');
		}

		// run code based on the user's choice
		switch (choice)
		{
		case 1:
			addRecord();
			break;
		case 2:
			deleteRecord();
			break;
		case 3:
			searchForRecord();
			break;
		case 4:
			displayRecords();
			break;
		case 5:
			arrayTutorial();
			break;
		case 6:
			cout << "\nGoodbye!" << endl;
			break;
		default:
			cout << "\nError. Please select from the menu." << endl;
			break;
		}

		// pause
		cout << endl;
		system("pause");

	} 	while (choice != 6);

	return 0;
}

void addRecord()
{
	// get information
	string drinkName, ingredients, instructions;
	cout << "\nEnter drink name: ";
	getline(cin, drinkName);
	cout << "Enter ingredients: ";
	getline(cin, ingredients);					// cola, rum, ice
	cout << "Enter instructions: ";
	getline(cin, instructions);

	// open the file
	ofstream oFile(FILENAME, ios::app);     // app means "Append"

	// write record - name#ingredients#instructions
	oFile << drinkName << '#' << ingredients << '#' << instructions << endl;

	// close the file
	oFile.close();

	// tell user that the record was written
	cout << "\nDrink information was written to the file." << endl;
}

void deleteRecord()
{
	// create a flag
	bool found = false;

	// get item to delete
	string deleteDrink;
	cout << "\nEnter drink to delete: ";
	getline(cin, deleteDrink);

	// open the two files -- one to read, and one to write
	ifstream iFile(FILENAME);
	ofstream oFile(FILENAME + ".tmp");

	// read every record and write the records to the temporary file
	//  EXCEPT the record to delete
	while (iFile.peek() > -1)
	{
		string name, ingredients, instructions;
		getline(iFile, name, '#');
		getline(iFile, ingredients, '#');
		getline(iFile, instructions);

		if (name == deleteDrink)
		{
			found = true;     // flip the flag
		}
		else
		{
			// write the good record to the temporary file
			oFile << name << '#' << ingredients << '#' << instructions << endl;
		}
	}

	// close the files
	iFile.close();
	oFile.close();

	// delete the old file
	remove(FILENAME.c_str());

	// rename the temp file to the old name
	rename( (FILENAME + ".tmp").c_str(), FILENAME.c_str() );

	// tell user if the record was deleted
	if (found == true)
		cout << "\nRecord was deleted." << endl;
	else
		cout << "\nRecord was not found." << endl;
}

void searchForRecord()
{
	string findDrink;
	bool found = false;

	cout << "\nEnter drink to find: ";
	getline(cin, findDrink);

	// open the file
	ifstream iFile(FILENAME);
	if (iFile.is_open())
	{
		// read each record until we find the drink
		while (iFile.peek() > -1)
		{
			string name, ingredients, instructions;
			getline(iFile, name, '#');
			getline(iFile, ingredients, '#');
			getline(iFile, instructions);

			if (name == findDrink)
			{
				found = true;    // flip my flag
				cout << "\n" << name << endl;
				cout << "\tIngredients: " << ingredients << endl;
				cout << "\tInstructions: " << instructions << endl;
				cout << endl;
				break;     // break out of the loop since I found the drink
			}
		}

		// close the file
		iFile.close();
		
		// if the flag is still down, tell user that the drink was not found
		if (found == false)
			cout << "\n" << findDrink << " was not found." << endl;
	}
	else
	{
		cout << "\nError. Unable to open the " << FILENAME << " file." << endl;
	}
	
}

void displayRecords()
{
	cout << "\nDrink List\n" << endl;
	
	// open the file
	ifstream iFile(FILENAME);
	if (iFile.is_open())
	{
		// read the data
		while (iFile.peek() > -1)
		{
			string name, ingredients, instructions;
			getline(iFile, name, '#');
			getline(iFile, ingredients, '#');
			getline(iFile, instructions);
			//iFile >> age;
			//iFile.ignore(1);   // ignore the comma or hashtag or separator character

			cout << name << endl;
			cout << "\tIngredients: " << ingredients << endl;
			cout << "\tInstructions: " << instructions << endl;
			cout << endl;
		}
	
		// close the file
		iFile.close();
	}
}

void arrayTutorial()
{
	// create array
	cout << "\nArray Tutorial\n" << endl;
	cout << "First step: create the array" << endl;
	cout << "\tdatatype arrayName[ size ];" << endl;
	cout << "\t- for example:  int numbers[10];     // create integer array with ten 'slots'" << endl;
	cout << endl;
	cout << "Second step: load the array using a for loop" << endl;
	cout << "\tfor( int i = 0; i < arraySize; i++ )" << endl;
	cout << "\t{" << endl;
	cout << "\t\tarrayName[i] = value;" << endl;
	cout << "\t}" << endl;
	cout << endl;
	cout << "Third step: display the contents of the array using a for loop" << endl;
	cout << "\tfor( int i = 0; i < arraySize; i++ )" << endl;
	cout << "\t{" << endl;
	cout << "\t\tcout << arrayName[i] << endl;" << endl;
	cout << "\t}" << endl;
	
	cout << "\n\nHere is the output of the integer array from above:" << endl;
	int numbers[10];

	int min = 10;
	int max = 99;
	for (int i = 0; i < 10; i++)
	{
		numbers[i] = rand() % (max - min + 1) + min;
	}
	
	for (int i = 0; i < 10; i++)
	{
		cout << numbers[i] << endl;
	}
}
