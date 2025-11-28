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

bool IsOverlapPeriods(sPeriod Period1, sPeriod Period2)
{
	return (CompareDates(Period1.EndDate, Period2.StartDate) == eCompareDate::Before)
		|| (CompareDates(Period1.StartDate, Period2.EndDate) == eCompareDate::After) ?
		false : true;  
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

int GetDifferenceInDays(sDate Date1, sDate Date2, bool IncludeEndDay = false)
{
	int Days = 0;
	while (IsDate1BeforeDate2(Date1, Date2))
	{
		Days++;
		Date1 = IncreaseDateByOneDay(Date1);
	}

	return IncludeEndDay ? ++Days : Days;
}

int PeriodLengthInDays(sPeriod Period, bool IncludeEndDays = false)
{
	return GetDifferenceInDays(Period.StartDate, Period.EndDate, IncludeEndDays);
}

bool IsDateWithinPeriod(sPeriod Period, sDate Date)
{
	return (CompareDates(Date, Period.StartDate) == eCompareDate::Before) || (CompareDates(Date, Period.EndDate) == eCompareDate::After) ? false : true;
}

int CountOverlapDays(sPeriod Period1, sPeriod Period2)
{
	if (!IsOverlapPeriods(Period1, Period2))
		return 0;

	short PeriodLenght1 = PeriodLengthInDays(Period1, true);
	short PeriodLenght2 = PeriodLengthInDays(Period2, true);
	int OverlapCount = 0;

	if (PeriodLenght1 < PeriodLenght2)
	{
		while (IsDate1BeforeDate2(Period1.StartDate, Period1.EndDate))
		{
			if (IsDateWithinPeriod(Period2, Period1.StartDate))
				OverlapCount++;
			Period1.StartDate = IncreaseDateByOneDay(Period1.StartDate);
		}
	}
	else
	{
		while (IsDate1BeforeDate2(Period2.StartDate, Period2.EndDate))
		{
			if (IsDateWithinPeriod(Period1, Period2.StartDate))
				OverlapCount++;
			Period1.StartDate = IncreaseDateByOneDay(Period2.StartDate);
		}
	}

	return OverlapCount;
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

		sPeriod Period1, Period2;
		
		cout << "\nEnter Period 1:\n";
		Period1 = ReadPeriod();
		cout << "\nEnter Period 2:";
		Period2 = ReadPeriod();
		cout << "\nOverlap Days Count is: " << CountOverlapDays(Period1, Period2);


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