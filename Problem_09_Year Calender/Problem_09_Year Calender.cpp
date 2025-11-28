#include<iostream>
using namespace std;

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

bool IsLeapYear(short Year)
{
	return ((Year % 400 == 0) || ((Year % 4 == 0) && (Year % 100 != 0)));
}

short GetDaysInMonth(short Year, short Month)
{
	short arrLastDayOfeachMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	return (Month == 2) ? IsLeapYear(Year) ? 29 : arrLastDayOfeachMonth[Month - 1] : arrLastDayOfeachMonth[Month - 1];
}

short GetWeekdayIndex(short Day, short Month, short Year)
{
	short a, y, m;
	a = (14 - Month) / 12;
	y = Year - a;
	m = Month + (12 * a) - 2;
	return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
}

enum enMonths { Jan = 1, Feb = 2, Mar = 3, Apr = 4, May = 5, Jun = 6, Jul = 7, Aug = 8, Sep = 9, Oct = 10, Nov = 11, Dec = 12 };

string MonthName(short Month)
{
	switch (Month)
	{
	case enMonths::Jan:
		return "Jan";
	case enMonths::Feb:
		return "Feb";
	case enMonths::Mar:
		return "Mar";
	case enMonths::Apr:
		return "Apr";
	case enMonths::May:
		return "May";
	case enMonths::Jun:
		return "Jun";
	case enMonths::Jul:
		return "Jul";
	case enMonths::Aug:
		return "Aug";
	case enMonths::Sep:
		return "Sep";
	case enMonths::Oct:
		return "Oct";
	case enMonths::Nov:
		return "Nov";
	case enMonths::Dec:
		return "Dec";
	}
}

void DrowMonthHeader(short Month)
{
	printf("\n --------------- %s ---------------\n\n", MonthName(Month).c_str());
}

void DrawingTheInnerShapeOfTheMonth(short Year, short Month)
{
	short DayOrder = GetWeekdayIndex(1, Month, Year);
	printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

	short i;
	for (i = 0; i < DayOrder; i++)
	{
		printf("     ");
	}

	short NumberOfDaysinMonth = GetDaysInMonth(Year, Month);

	for (short j = 1; j <= NumberOfDaysinMonth; j++)
	{
		printf("%5d", j);

		if (++i == 7)
		{
			i = 0;
			printf("\n");
		}
	}
}

void DrowMonthFooter()
{
	printf("\n -----------------------------------\n\n");
}

void PrintMonthCalender(short Year, short Month)
{
	DrowMonthHeader(Month);
	DrawingTheInnerShapeOfTheMonth(Year, Month);
	DrowMonthFooter();
}

void DrowYearHeader(short Year)
{
	printf(" \n--------------------------------------------------\n");
	printf("\n			Calender - %d\n", Year);
	printf(" \n--------------------------------------------------\n\n");
}

void DrawingTheInnerShapeOfTheYear(short Year)
{
	for (short i = 1; i <= 12; i++)
	{
		PrintMonthCalender(Year, i);
	}
}

void PrintYearCalender(short Year)
{
	DrowYearHeader(Year);
	DrawingTheInnerShapeOfTheYear(Year);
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
		PrintYearCalender(ReadYear("\nPlease enter a year? "));

		printf("\nDo you want enter another Year? Y/N? ");
		cin >> YorN;
	} while (tolower(YorN) == 'y');

	printf("\nPress any key to Exit...");
	
}

int main()
{
	startProgram();

	system("pause>0");
	return 0;
}