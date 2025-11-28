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

bool IsLeapYear(short Year)
{
	return ((Year % 400 == 0) || ((Year % 4 == 0) && (Year % 100 != 0)));
}

short GetDaysInMonth(short Year, short Month)
{
	short arrLastDayOfeachMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	return (Month == 2) ? IsLeapYear(Year) ? 29 : arrLastDayOfeachMonth[Month - 1] : arrLastDayOfeachMonth[Month - 1];
}

bool IsLastDayInMonth(sDate Date)
{
	return (Date.Day == GetDaysInMonth(Date.Year, Date.Month));
}

bool IsLastMonthInYear(short Month)
{
	return (Month == 12);
}

sDate IncreaseDateByOneDay(sDate Date)
{
	// Both methods use the same logic, only the difference is in the way the code is written, but the logic itself is the same.
	// Method 01:
	/*if ((IsLastDayInMonth(Date)) && IsLastMonthInYear(Date.Month))
	{
		Date.Day = 1;
		Date.Month = 1;
		Date.Year++;
	}
	else if ((IsLastDayInMonth(Date)))
	{
		Date.Day = 1;
		Date.Month++;
	}
	else
	{
		Date.Day++;
	}*/

	// Method 02:
	if (IsLastDayInMonth(Date))
	{
		if (IsLastMonthInYear(Date.Month))
		{
			Date.Day = 1;
			Date.Month = 1;
			Date.Year++;
		}
		else
		{
			Date.Day = 1;
			Date.Month++;
		}
	}
	else
	{
		Date.Day++;
	}

	return Date;
}

bool IsDate1BeforeDate2(sDate Date1, sDate Date2)
{
	return Date1.Year < Date2.Year ? true : Date1.Year == Date2.Year ? Date1.Month < Date2.Month ? true : Date1.Month == Date2.Month ? Date1.Day < Date2.Day : false : false;
}

void SwapDate(sDate &Date1, sDate &Date2)
{
	sDate tempDate;

	tempDate.Year = Date1.Year;
	tempDate.Month = Date1.Month;
	tempDate.Day = Date1.Day;
	Date1.Year = Date2.Year;
	Date1.Month = Date2.Month;
	Date1.Day = Date2.Day;
	Date2.Year = tempDate.Year;
	Date2.Month = tempDate.Month;
	Date2.Day = tempDate.Day;

}

int GetDifferenceInDays(sDate Date1, sDate Date2, bool IncludeEndDay = false)
{
	int Days = 0;
	short FlagValue = 1;
	if (!IsDate1BeforeDate2(Date1, Date2))
	{
		SwapDate(Date1, Date2);
		FlagValue = -1;
	}

	while (IsDate1BeforeDate2(Date1, Date2))
	{
		Days++;
		Date1 = IncreaseDateByOneDay(Date1);
	}
	
	
	return IncludeEndDay ? ++Days * FlagValue : Days * FlagValue;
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
		cout << "\nDate1:";
		Date1 = ReadFullDate();
		cout << "\nDate2:";
		Date2 = ReadFullDate();

		cout << "\nDifference is: " << GetDifferenceInDays(Date1, Date2) << " Day(s).";
		cout << "\nnDifference (Including End Day) is: " << GetDifferenceInDays(Date1, Date2, true) << " Day(s).";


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