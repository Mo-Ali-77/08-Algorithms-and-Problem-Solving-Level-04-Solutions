#include <iostream>
using namespace std;

enum eCompareDate { Before = -1, Equal = 0, After = 1 };

struct sDate
{
	short Year = 0;
	short Month = 0;
	short Day = 0;
};

short ReadDay(const string Message)
{
	short Number;
	cout << Message;
	cin >> Number;
	while (cin.fail() || Number < 1 || Number > 31)
	{
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		cout << "\nInvaild the number, Please enter a vaild one? [1 to 31] or enter [1 to 29] if Month is Februry? ";
		cin >> Number;
	}

	return Number;

}

short ReadMonth(const string Message)
{
	int Number;
	cout << Message;
	cin >> Number;

	while (cin.fail() || (Number < 1 || Number > 12))
	{
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		cout << "\nInvaild the number, Please enter a vaild one? [1 to 12]? ";
		cin >> Number;
	}

	return Number;
}

short ReadYear(const string Message)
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

sDate ReadFullDate()
{
	sDate Date;
	Date.Day = ReadDay("\nPlease enter a Day? ");
	Date.Month = ReadMonth("\nPlease enter a Month? ");
	Date.Year = ReadYear("\nPlease enter a Year? ");
	return Date;
}

bool IsDate1BeforeDate2(sDate Date1, sDate Date2)
{
	return Date1.Year < Date2.Year ? true : Date1.Year == Date2.Year ? Date1.Month < Date2.Month ? true : Date1.Month == Date2.Month ? Date1.Day < Date2.Day : false : false;
}

bool IsDate1EqualDate2(sDate Date1, sDate Date2)
{
	return (Date1.Year == Date2.Year) && (Date1.Month == Date2.Month) && (Date1.Day == Date2.Day) ? true : false;
}

bool IsDate1AfterDate2(sDate Date1, sDate Date2)
{
	return (!IsDate1BeforeDate2(Date1, Date2) && !IsDate1EqualDate2(Date1, Date2));
}

// My Solution:
eCompareDate CompareDates(sDate Date1, sDate Date2)
{
	return IsDate1EqualDate2(Date1, Date2) ? eCompareDate::Equal : IsDate1AfterDate2(Date1, Date2) ? eCompareDate::After : eCompareDate::Before;
}

// Dr.Abu-Hadhoud Solution:
eCompareDate CompareDates(sDate Date1, sDate Date2)
{
	if (IsDate1BeforeDate2(Date1, Date2))
		return eCompareDate::Before;
	if (IsDate1EqualDate2(Date1, Date2))
		return eCompareDate::Equal;
	/* if (IsDate1AfterDate2(Date1,Date2))
	return eCompareDate::After;*/
	//this is faster
	return eCompareDate::After;
}

void RestarScreen()
{
	system("cls");
}

void startProgram()
{
	char YorN = 'y';
	do
	{
		RestarScreen();
		sDate Date1, Date2;
		cout << "\nEntet Date1:";
		Date1 = ReadFullDate();
		cout << "\nEntet Date2:";
		Date2 = ReadFullDate();
		cout << "\nCompare Result = " << CompareDates(Date1, Date2);

		cout << "\n\nDo you want to count the days from the beginning of the year to today? Y/N? ";
		cin >> YorN;

	} while (tolower(YorN) == 'y');

	cout << "\nPress any Key to Exit...\n";
}

int main()
{
	startProgram();

	system("pause>0");
	return 0;
}