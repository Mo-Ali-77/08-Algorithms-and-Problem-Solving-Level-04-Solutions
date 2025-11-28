#include <iostream>

using namespace std;

enum enWeekDays { Sun = 0, Mon = 1, Tue = 2, Wed = 3, Thu = 4, Fri = 5, Sat = 6 };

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

bool IsWeekEnd(sDate Date)
{
	short DayIndex = GetWeekdayIndex(Date);
	return (DayIndex == 5) || (DayIndex == 6);
}

bool IsBusineesDay(sDate Date)
{
	return !IsWeekEnd(Date); // IsWeekEnd عكس الدالة لان لما نرجع ونعدل على الدالة بيصير نعدل على وحدة وهي 
}

// My Solution:
short VacationDays(sDate DateFrom, sDate DateTo, bool IncludeEndDay = false)
{
	short Days = 0;
	short WeekDayIndex = 0;
	while (IsDate1BeforeDate2(DateFrom, DateTo))
	{
		WeekDayIndex = GetWeekdayIndex(DateFrom);

		if (WeekDayIndex < 5)
			Days++;

		DateFrom = IncreaseDateByOneDay(DateFrom);
	}

	return IncludeEndDay? ++Days : Days;
}

// Dr.Abu-Hadhoud Solution
short CaculateVacationDays(sDate DateFrom, sDate DateTo)
{
	short Days = 0;
	while (IsDate1BeforeDate2(DateFrom, DateTo))
	{
		if (IsBusineesDay(DateFrom))
			Days++;

		DateFrom = IncreaseDateByOneDay(DateFrom);
	}

	return Days;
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

		sDate DateStart , DateEnd;

		cout << "\nVacation starts:";
		DateStart = ReadFullDate();

		cout << "\n\nVacation Ends:";
		DateEnd = ReadFullDate();
		
		cout << "\nVacation From: " << DayName(GetWeekdayIndex(DateStart)) << " , " << DateStart.Day << "/" << DateStart.Month << "/" << DateStart.Year;
		cout << "\nVacation To: " << DayName(GetWeekdayIndex(DateEnd)) << " , " << DateEnd.Day << "/" << DateEnd.Month << "/" << DateEnd.Year;

		//My Solution:
		cout << "\n\nActucal Vacation Days is: " << VacationDays(DateStart, DateEnd, true);
		
		// Dr.Abu-Hadhoud Solution
		cout << "\n\nActucal Vacation Days is: " << CaculateVacationDays(DateStart, DateEnd);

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