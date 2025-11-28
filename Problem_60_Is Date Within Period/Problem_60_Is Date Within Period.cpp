#include <iostream>
using namespace std;

enum eCompareDate { Before = -1, Equal = 0, After = 1 };

struct sDate
{
	short Year = 0;
	short Month = 0;
	short Day = 0;
};

struct sPeriod
{
	sDate StartDate;
	sDate EndDate;
	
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
	Date.Month = ReadMonth("Please enter a Month? ");
	Date.Year = ReadYear("Please enter a Year? ");
	return Date;
}

sPeriod ReadPeriod()
{
	sPeriod Period;
	cout << "\nEnter Start Date:";
	Period.StartDate = ReadFullDate();
	cout << "\nEnter End Date:";
	Period.EndDate = ReadFullDate();

	return Period;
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

eCompareDate CompareDates(sDate Date1, sDate Date2)
{
	return IsDate1EqualDate2(Date1, Date2) ? eCompareDate::Equal : IsDate1AfterDate2(Date1, Date2) ? eCompareDate::After : eCompareDate::Before;
}

// My Solution
bool IsDateWithinPeriod(sPeriod Period, sDate Date)
{
	return (CompareDates(Date, Period.StartDate) == eCompareDate::Before) || (CompareDates(Date, Period.EndDate) == eCompareDate::After) ? false : true;
}

// Dr.Abu-Hadhoud Solution
bool isDateInPeriod(sDate Date, sPeriod Period)
{
	return !(CompareDates(Date, Period.StartDate) ==
		eCompareDate::Before
		||
		CompareDates(Date, Period.EndDate) ==
		eCompareDate::After);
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

		sPeriod Period;
		sDate Date1;
		cout << "\nEnter Period 1:\n";
		Period = ReadPeriod();
		cout << "\nEnter Date to Check:";
		Date1 = ReadFullDate();
		PrintCheckResult(IsDateWithinPeriod(Period, Date1), "Yes , Date is within Period.", "No , Date is NOT within Period.");

		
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