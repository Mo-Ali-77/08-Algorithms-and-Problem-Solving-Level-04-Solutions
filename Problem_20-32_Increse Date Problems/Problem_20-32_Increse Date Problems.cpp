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

sDate IncreaseDateByXDays(sDate Date, int DaysNumber)
{
	for (int i = 0; i < DaysNumber; i++)
	{
		Date = IncreaseDateByOneDay(Date);
	}

	return Date;
}

sDate IncreaseDateByOneWeek(sDate Date)
{
	Date = IncreaseDateByXDays(Date, 7);

	return Date;
}

sDate IncreaseDateByXWeeks(sDate Date, int WeeksNumber)
{
	for (int i = 0; i < WeeksNumber; i++)
	{
		Date = IncreaseDateByOneWeek(Date);
	}

	return Date;
}

sDate IncreaseDateByOneMonth(sDate Date)
{
	if (IsLastMonthInYear(Date.Month))
	{
		Date.Month = 1;
		Date.Year++;
	}
	else
	{
		Date.Month++;
	}

	short LastDayInMonth = GetDaysInMonth(Date.Year, Date.Month);
	if (Date.Day > LastDayInMonth)
	{
		Date.Day = LastDayInMonth;
	}

	return Date;
}

sDate IncreaseDateByXMonths(sDate Date, int MonthsNumber)
{
	for (int i = 0; i < MonthsNumber; i++)
	{
		Date = IncreaseDateByOneMonth(Date);
	}

	return Date;
}

sDate IncreaseDateByOneYear(sDate Date)
{
	Date.Year++;
	return Date;
}

sDate IncreaseDateByXYear(sDate Date, int YearsNumber)
{
	for (int i = 0; i < YearsNumber; i++)
	{
		Date = IncreaseDateByOneYear(Date);
	}

	return Date;
}

sDate IncreaseDateByXYearFaster(sDate Date, int YearsNumber)
{
	for (int i = 0; i < YearsNumber; i++)
	{
		Date.Year++;
	}

	return Date;
}

sDate IncreaseDateByOneDecade(sDate Date)
{
	Date = IncreaseDateByXYearFaster(Date, 10);

	return Date;
}

sDate IncreaseDateByXDecade(sDate Date, int DecadesNumber)
{
	for (int i = 0; i < DecadesNumber; i++)
	{
		Date = IncreaseDateByOneDecade(Date);
	}

	return Date;
}

sDate IncreaseDateByXDecadeFaster(sDate Date, int DecadesNumber)
{
	for (int i = 0; i < DecadesNumber; i++)
	{
		Date.Year += 10;
	}

	return Date;
}

sDate IncreaseDateByOneCentury(sDate Date)
{
	Date.Year += 100;

	return Date;
}

// I add this Function
sDate IncreaseDateByXCentury(sDate Date, int CenturyNumber)
{
	for (int i = 0; i < CenturyNumber; i++)
	{
		Date.Year += 100;
	}

	return Date;
}

sDate IncreaseDateByOneMillennium(sDate Date)
{
	Date.Year += 1000;

	return Date;
}

// I add this Function
sDate IncreaseDateByXMillennium(sDate Date, int MillenniumNumber)
{
	for (int i = 0; i < MillenniumNumber; i++)
	{
		Date.Year += 1000;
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
		sDate Date1;
		Date1 = ReadFullDate();

		cout << "\nDate After:\n\n";

		Date1 = IncreaseDateByOneDay(Date1);
		cout << "01- adding one day is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = IncreaseDateByXDays(Date1, 10);
		cout << "\n02- adding adding 10 days is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = IncreaseDateByOneWeek(Date1);
		cout << "\n03- adding adding One Week is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = IncreaseDateByXWeeks(Date1, 10);
		cout << "\n04- adding 10 Weeks is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = IncreaseDateByOneMonth(Date1);
		cout << "\n05- adding One Month is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = IncreaseDateByXMonths(Date1, 5);
		cout << "\n06- adding 10 Months is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = IncreaseDateByOneYear(Date1);
		cout << "\n07- adding One Year is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = IncreaseDateByXYear(Date1, 10);
		cout << "\n08- adding 10 Year is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = IncreaseDateByXYearFaster(Date1, 10);
		cout << "\n09 adding 10 Year (faster) is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = IncreaseDateByOneDecade(Date1);
		cout << "\n010- adding One Decade is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = IncreaseDateByXDecade(Date1, 10);
		cout << "\n11- adding 10 Decade is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = IncreaseDateByXDecadeFaster(Date1, 10);
		cout << "\n12- adding 10 Decade (faster) is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = IncreaseDateByOneCentury(Date1);
		cout << "\n013- adding One Century is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = IncreaseDateByOneMillennium(Date1);
		cout << "\n014- adding One Millennium is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		cout << "\n\nLast two Function I Created my self.";
		Date1 = IncreaseDateByXCentury(Date1, 5);
		cout << "\nDate after adding 5 Century is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		// I add
		Date1 = IncreaseDateByXMillennium(Date1, 5);
		cout << "\nDate after adding 5 Millennium is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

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