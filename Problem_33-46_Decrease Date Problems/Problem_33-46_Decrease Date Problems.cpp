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

sDate DecreaseDateByOneDay(sDate Date)
{
	if (Date.Day == 1)
	{
		if (Date.Month == 1)
		{
			Date.Day = 31;
			Date.Month = 12;
			Date.Year--;
		}
		else
		{
			Date.Month--;
			Date.Day = GetDaysInMonth(Date.Year, Date.Month);
		}
	}
	else
	{
		Date.Day--;
	}

	return Date;
}

sDate DecreaseDateByXDays(sDate Date, int DaysNumber)
{
	for (int i = 0; i < DaysNumber; i++)
	{
		Date = DecreaseDateByOneDay(Date);
	}

	return Date;
}

sDate DecreaseDateByOneWeek(sDate Date)
{
	Date = DecreaseDateByXDays(Date, 7);

	return Date;
}

sDate DecreaseDateByXWeeks(sDate Date, int WeeksNumber)
{
	for (int i = 0; i < WeeksNumber; i++)
	{
		Date = DecreaseDateByOneWeek(Date);
	}

	return Date;
}

sDate DecreaseDateByOneMonth(sDate Date)
{
	if (Date.Month == 1)
	{
		Date.Month = 12;
		Date.Year--;
	}
	else
	{
		Date.Month--;
	}


	if (Date.Day == 1)
	{
		Date.Day = GetDaysInMonth(Date.Year, Date.Month);
	}

	return Date;
}

sDate DecreaseDateByXMonths(sDate Date, int MonthsNumber)
{
	for (int i = 0; i < MonthsNumber; i++)
	{
		Date = DecreaseDateByOneMonth(Date);
	}

	return Date;
}

sDate DecreaseDateByOneYear(sDate Date)
{
	Date.Year--;
	return Date;
}

sDate DecreaseDateByXYear(sDate Date, int YearsNumber)
{
	for (int i = 0; i < YearsNumber; i++)
	{
		Date = DecreaseDateByOneYear(Date);
	}

	return Date;
}

sDate DecreaseDateByXYearFaster(sDate Date, int YearsNumber)
{
	for (int i = 0; i < YearsNumber; i++)
	{
		Date.Year--;
	}

	return Date;
}

sDate DecreaseDateByOneDecade(sDate Date)
{
	Date = DecreaseDateByXYearFaster(Date, 10);

	return Date;
}

sDate DecreaseDateByXDecade(sDate Date, int DecadesNumber)
{
	for (int i = 0; i < DecadesNumber; i++)
	{
		Date = DecreaseDateByOneDecade(Date);
	}

	return Date;
}

sDate DecreaseDateByXDecadeFaster(sDate Date, int DecadesNumber)
{
	for (int i = 0; i < DecadesNumber; i++)
	{
		Date.Year -= 10;
	}

	return Date;
}

sDate DecreaseDateByOneCentury(sDate Date)
{
	Date.Year -= 100;

	return Date;
}

// I add 
sDate DecreaseDateByXCentury(sDate Date, int CenturyNumber)
{
	for (int i = 0; i < CenturyNumber; i++)
	{
		Date.Year -= 100;
	}

	return Date;
}

sDate DecreaseDateByOneMillennium(sDate Date)
{
	Date.Year -= 1000;

	return Date;
}

// I add
sDate DecreaseDateByXMillennium(sDate Date, int MillenniumNumber)
{
	for (int i = 0; i < MillenniumNumber; i++)
	{
		Date.Year -= 1000;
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

		Date1 = DecreaseDateByOneDay(Date1);
		cout << "01- Subtracting one day is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = DecreaseDateByXDays(Date1, 10);
		cout << "\n02- Subtracting 10 days is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = DecreaseDateByOneWeek(Date1);
		cout << "\n03- Subtracting One Week is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = DecreaseDateByXWeeks(Date1, 10);
		cout << "\n04- Subtracting 10 Weeks is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = DecreaseDateByOneMonth(Date1);
		cout << "\n05- Subtracting One Month is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = DecreaseDateByXMonths(Date1, 5);
		cout << "\n06- Subtracting 10 Months is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = DecreaseDateByOneYear(Date1);
		cout << "\n07- Subtracting One Year is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = DecreaseDateByXYear(Date1, 10);
		cout << "\n08- Subtracting 10 Year is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = DecreaseDateByXYearFaster(Date1, 10);
		cout << "\n09- Subtracting 10 Year (faster) is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = DecreaseDateByOneDecade(Date1);
		cout << "\n10- Subtracting One Decade is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = DecreaseDateByXDecade(Date1, 10);
		cout << "\n11- Subtracting 10 Decade is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = DecreaseDateByXDecadeFaster(Date1, 10);
		cout << "\n12- Subtracting 10 Decade (faster) is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = DecreaseDateByOneCentury(Date1);
		cout << "\n13- Subtracting One Century is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = DecreaseDateByOneMillennium(Date1);
		cout << "\n14- Subtracting One Millennium is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;


		cout << "\n\nLast two Function I Created my self.";
		Date1 = DecreaseDateByXCentury(Date1, 5);
		cout << "\n15- Subtracting 5 Century is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

		Date1 = DecreaseDateByXMillennium(Date1, 5);
		cout << "\n16- Subtracting 5 Millennium is: " << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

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