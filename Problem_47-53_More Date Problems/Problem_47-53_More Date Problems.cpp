#pragma warning(disable : 4996)
#include <iostream>
using namespace std;

enum enWeekDays { Sun = 0, Mon = 1, Tue = 2, Wed = 3, Thu = 4, Fri = 5, Sat = 6 };

struct sDate
{
	short Year = 0;
	short Month = 0;
	short Day = 0;
};

short GetWeekdayIndex(short Day, short Month, short Year)
{
	short a, y, m;
	a = (14 - Month) / 12;
	y = Year - a;
	m = Month + (12 * a) - 2;
	// Gregorian:
	//0:sun, 1:Mon, 2:Tue...etc
	return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m)
		/ 12)) % 7;
}

short GetWeekdayIndex(sDate Date)
{
	return GetWeekdayIndex(Date.Day, Date.Month, Date.Year); // الفائدة من تكرار الكود وعدم نسخة مرة اخرة هو عندما تريد ان تعمل تعديل في الجسم تبع الدالة تعدل على الدالة الاولى وليس على كلتيهما
}

bool IsLeapYear(short Year)
{
	return ((Year % 400 == 0) || ((Year % 4 == 0) && (Year % 100 != 0)));
}

short DayPerYear(short Year)
{
	return IsLeapYear(Year) ? 366 : 365;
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

bool IsDate1BeforeDate2(sDate Date1, sDate Date2)
{
	return Date1.Year < Date2.Year ? true : Date1.Year == Date2.Year ? Date1.Month < Date2.Month ? true : Date1.Month == Date2.Month ? Date1.Day < Date2.Day : false : false;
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

sDate GetSystemDate()
{
	sDate Date;

	time_t t = time(0);
	tm* now = localtime(&t);

	Date.Year = now->tm_year + 1900;
	Date.Month = now->tm_mon + 1;
	Date.Day = now->tm_mday;

	return Date;

}

string DayName(short dayIndex)
{
	switch (dayIndex)
	{
	case enWeekDays::Sun:
		return "Sun";
	case enWeekDays::Mon:
		return "Mon";
	case enWeekDays::Tue:
		return "Tue";
	case enWeekDays::Wed:
		return "Wed";
	case enWeekDays::Thu:
		return "Thu";
	case enWeekDays::Fri:
		return "Fri";
	case enWeekDays::Sat:
		return "Sat";
	default:
		"Out of Range.";
		break;
	}
}

bool IsEndOfWeek(sDate Date)
{
	return GetWeekdayIndex(Date) == 6;
}

bool IsWeekEnd(sDate Date)
{
	short DayIndex = GetWeekdayIndex(Date);
	return (DayIndex == 5) || (DayIndex == 6);
}

bool IsBusineesDay(sDate Date)
{
	return !IsWeekEnd(Date); // IsWeekEnd عكس الدالة لان لما نرجع ونعدل على الدالة بيصير نعدل على وحدة وهي 
}

short DaysUntilTheEndOfWeek(sDate Date)
{
	return 6 - GetWeekdayIndex(Date);
}

short DaysUntilTheEndOfMonth(sDate Date)
{
	sDate EndOfMonth;
	EndOfMonth.Day = GetDaysInMonth(Date.Year, Date.Month);
	EndOfMonth.Month = Date.Month;
	EndOfMonth.Year = Date.Year;

	return GetDifferenceInDays(Date, EndOfMonth, true);
}

short DaysUntilTheEndOfYear(sDate Date)
{
	sDate EndOfMonth;
	EndOfMonth.Day = 31;
	EndOfMonth.Month = 12;
	EndOfMonth.Year = Date.Year;

	return GetDifferenceInDays(Date, EndOfMonth, true);
}

void PrintCheckResult(bool Check, const string TrueMessage = "True", const string FasleMessage = "False")
{
	if (Check)
	{
		cout << TrueMessage;
	}
	else
	{
		cout << FasleMessage;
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
		
		sDate DateNow = GetSystemDate();
		short IndexDay = GetWeekdayIndex(DateNow);

		cout << "Today is " << DayName(IndexDay) << ", " << DateNow.Day << "/" << DateNow.Month << "/" << DateNow.Year;
		
		cout << "\n\nIs it End of Week?\n";
		PrintCheckResult(IsEndOfWeek(DateNow), "Yes, it end of week.", "No, NOT end of week.");
		
		cout << "\n\nIs it Weekend?\n";
		PrintCheckResult(IsWeekEnd(DateNow), "Yes, it is a week end.", "No, is NOT a week end.");
		
		cout << "\n\nIs it Business Day?\n";
		PrintCheckResult(IsBusineesDay(DateNow), "Yes, it is a Businees Day.", "No, is NOT a Businees Day.");

		cout << "\n\nDays until end of Week : " << DaysUntilTheEndOfWeek(DateNow) << " Day(s).";
		cout << "\nDays until end of Month: " << DaysUntilTheEndOfMonth(DateNow) << " Day(s).";
		cout << "\nDays until end of Year : " << DaysUntilTheEndOfYear(DateNow) << " Day(s).";

		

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