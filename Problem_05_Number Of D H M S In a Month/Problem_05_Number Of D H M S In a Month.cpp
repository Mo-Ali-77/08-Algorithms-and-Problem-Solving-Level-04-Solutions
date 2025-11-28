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
		cout << "\nInvaild the number, Please enter a vaild one? ";
		cin >> Number;
	}

	return Number;
}

short ReadMonthNumber(const string Message)
{
	short Number;
	cout << Message;
	cin >> Number;

	while (cin.fail() || (Number < 1 || Number > 12))
	{
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		cout << "\nInvaild the number, Please enter a vaild one Between [1 to 12]? ";
		cin >> Number;
	}

	return Number;
}

bool IsLeapYear(short Year)
{
	return ((Year % 400 == 0) || ((Year % 4 == 0) && (Year % 100 != 0)));
}

enum enDaysInMonth { Jon = 1, Fib = 2, Mar = 3, May = 5, Jul = 7, Agu = 8, Oct = 10, Dec = 12 };

short GetDaysInMonth(short Year, short Month)
{
	switch (Month)
	{
	case enDaysInMonth::Jon:
		return 31;
	case enDaysInMonth::Fib:
		return IsLeapYear(Year) ? 29 : 28;
	case enDaysInMonth::Mar:
		return 31;
	case enDaysInMonth::May:
		return 31;
	case enDaysInMonth::Jul:
		return 31;
	case enDaysInMonth::Agu:
		return 31;
	case enDaysInMonth::Oct:
		return 31;
	case enDaysInMonth::Dec:
		return 31;
	default:
		return 30;
	}
}

int HoursPerMonth(short Year, short Month)
{
	return GetDaysInMonth(Year, Month) * 24;
}

int MintuesPerMonth(short Year, short Month)
{
	return HoursPerMonth(Year, Month) * 60;
}

int SecondsPerMonth(short Year, short Month)
{
	return MintuesPerMonth(Year , Month) * 60;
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
		short Month = ReadMonthNumber("\nPlease enter a month to check? ");

		cout << "\n\nNumber Of Days in Month    [" << Month << "] is " << GetDaysInMonth(Year, Month);
		cout << "\nNumber Of Hours in Month   [" << Month << "] is " << HoursPerMonth(Year, Month);
		cout << "\nNumber Of Mintue in Month  [" << Month << "] is " << MintuesPerMonth(Year, Month);
		cout << "\nNumber Of Seconds in Month [" << Month << "] is " << SecondsPerMonth(Year, Month);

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