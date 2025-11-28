#include <iostream>
using namespace std;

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
	/*while (cin.fail() || Number < 1 || Number > 31)
	{
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		cout << "\nInvaild the number, Please enter a vaild one? [1 to 31] or enter [1 to 29] if Month is Februry? ";
		cin >> Number;
	}*/

	return Number;

}

short ReadMonth(const string Message)
{
	int Number;
	cout << Message;
	cin >> Number;

	/*while (cin.fail() || (Number < 1 || Number > 12))
	{
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		cout << "\nInvaild the number, Please enter a vaild one? [1 to 12]? ";
		cin >> Number;
	}*/

	return Number;
}

short ReadYear(const string Message)
{
	short Number;
	cout << Message;
	cin >> Number;

	/*while (cin.fail() || Number <= 0)
	{
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		cout << "\nInvaild the number, Please enter a vaild one? ";
		cin >> Number;
	}*/

	return Number;
}

sDate ReadFullDate()
{
	sDate Date;
	Date.Day = ReadDay("\nPlease enter a Day? ");
	Date.Month = ReadMonth("Please enter a Month? ");
	Date.Year = ReadYear("Please enter a Year? ");
	return Date;
}

bool IsLeapYear(short Year)
{
	return ((Year % 400 == 0) || ((Year % 4 == 0) && (Year % 100 != 0)));
}

short GetDaysInMonth(short Year, short Month)
{
	short arrLastDayOfeachMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	return (Month == 2) ? IsLeapYear(Year) ? 29 : arrLastDayOfeachMonth[Month - 1] : arrLastDayOfeachMonth[Month - 1];
}

// My Solution:
bool IsValideDate(sDate Date)
{
	if ((Date.Day < 1 || Date.Day > 31) || (Date.Month < 1 || Date.Month > 12))
		return false;
	if (Date.Month == 2)
	{
		if (IsLeapYear(Date.Year) && (Date.Day > 28))
			return true;
		else if (Date.Day > 28)
			return false;

	}

	short MonthDays = GetDaysInMonth(Date.Year, Date.Month);
	if (Date.Day > MonthDays)
		return false;

	return true;
}

// Dr.Abu-Hadhoud Solution:
bool IsValidDate(sDate Date)
{
	if (Date.Day < 1 || Date.Day>31)
		return false;
	if (Date.Month < 1 || Date.Month>12)
		return false;
	if (Date.Month == 2)
	{
		if (IsLeapYear(Date.Year))
		{
			if (Date.Day > 29)
				return false;
		}
		else
		{
			if (Date.Day > 28)
				return false;
		}
	}
}

void PrintCheckResult(bool Check, const string TrueMessage = "True", const string FasleMessage = "False")
{
	if (Check)
	{
		cout << endl << TrueMessage << endl;
	}
	else
	{
		cout << endl << FasleMessage << endl;
	}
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
	
		sDate Date = ReadFullDate();
		PrintCheckResult(IsValideDate(Date), "Yes , Date is a Valide date.", "No , Date is NOT a Valid date.");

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