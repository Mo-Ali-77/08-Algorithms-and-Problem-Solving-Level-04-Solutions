#include <iostream>
using namespace std;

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

bool IsLeapYear(short Year)
{
	return ((Year % 400 == 0) || ((Year % 4 == 0) && (Year % 100 != 0)));
}

short GetDaysInMonth(short Year, short Month)
{
	short arrLastDayOfeachMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	return (Month == 2) ? IsLeapYear(Year) ? 29 : arrLastDayOfeachMonth[Month - 1] : arrLastDayOfeachMonth[Month - 1];
}

short TotalDaysFromtheBeginningOfYear(short Year, short Month, short Day)
{
	short i, Count = 0;
	for (i = 1; i <= Month - 1; i++)
	{
		Count += GetDaysInMonth(Year, i);
	}
	Count += Day;

	return Count;
}

struct sDate
{
	short Year = 0;
	short Month = 0;
	short Day = 0;
};

sDate GetDateFromDayOrderInYear(short TotalDays, short Year)
{
	sDate Date;
	short RemainingDays = TotalDays;
	short MonthDays = 0;
	Date.Year = Year;
	Date.Month = 1;

	while (true)
	{
		MonthDays = GetDaysInMonth(Year, Date.Month);
		if (MonthDays < RemainingDays)
		{
			RemainingDays -= MonthDays;
			Date.Month++;
		}
		else
		{
			Date.Day = RemainingDays;
			break;
		}
	}
	
	return Date;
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
		short Day = ReadDay("\nPlease enter a Day? ");
		short Month = ReadMonth("\nPlease enter a Month? ");
		short Yeaar = ReadYear("\nPlease enter a Year? ");
		short TotalDays = TotalDaysFromtheBeginningOfYear(Yeaar, Month, Day);
		sDate Date = GetDateFromDayOrderInYear(TotalDays, Yeaar);

		cout << "\nNumber of days from the begining of the year is " << TotalDays;
		cout << "\n\nDate for [" << TotalDays << "] is: " << Date.Day << "/" << Date.Month << "/" << Date.Year;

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