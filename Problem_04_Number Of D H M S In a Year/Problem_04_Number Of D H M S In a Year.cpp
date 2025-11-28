#include <iostream>

using namespace std;

short ReadNumber(const string Message)
{
	short Number;
	cout << Message;
	cin >> Number;

	while (cin.fail() || Number <= 0)
	{
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		cout << "Invaild the number, Please enter a vaild one? ";
		cin >> Number;
	}

	return Number;
}

bool IsLeapYear(short Year)
{
	return ((Year % 400 == 0) || ((Year % 4 == 0) && (Year % 100 != 0)));
}

short DayPerYear(short Year)
{
	return IsLeapYear(Year) ? 366 : 365;
}

int HoursPerYear(short Year)
{
	return IsLeapYear(Year) ? 24 * 366 : 24 * 365;
}

int MintuesPerYear(short Year)
{
	return IsLeapYear(Year) ? 60 * 24 * 366 : 60 * 24 * 365;
}

int SecondsPerYear(short Year)
{
	return IsLeapYear(Year) ? 60 * 60 * 24 * 366 : 60 * 60 * 24 * 365;
}

void ResetScreen()
{
	system("cls");
}

void StartProgram()
{
	char Again;
	do
	{
		ResetScreen();
		short Year = ReadNumber("\nPlease enter a year to check? ");

		cout << "\n\nNumber Of Days in Year    [" << Year << "] is " << DayPerYear(Year);
		cout << "\nNumber Of Hours in Year   [" << Year << "] is " << HoursPerYear(Year);
		cout << "\nNumber Of Mintue in Year  [" << Year << "] is " << MintuesPerYear(Year);
		cout << "\nNumber Of Seconds in Year [" << Year << "] is " << SecondsPerYear(Year);

		cout << "\n\nDo you want Check another Year ? Y/N ? ";
		cin >> Again;

	} while (tolower(Again) == 'y');

	cout << "\n\nPress any key to exit program...";
}

int main()
{
	StartProgram();
	system("pause>0");

	return 0;
}