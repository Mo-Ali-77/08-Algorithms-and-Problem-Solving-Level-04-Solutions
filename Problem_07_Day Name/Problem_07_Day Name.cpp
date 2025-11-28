#include <iostream>

using namespace std;

short ReadNumber(const string Message)
{
	int Number;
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

short A_Number(short Month)
{
	return ((14 - Month) / 12);
}

short YearNumber(short Y, short A)
{
	return Y - A;
}

short MonthNumer(short M, short A)
{
	return ((M + (12 * A)) - 2);
}

short DayIndex(short Year, short Month, short Day)
{
	return ((Day + Year + (Year / 4) - (Year / 100) + (Year / 400) + ((31 * Month) / 12)) % 7);
}

enum enWeekDays {Sun = 0, Mon = 1, Tue = 2, Wed = 3, Thu = 4, Fri = 5, Sat = 6};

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

void StartProgram()
{
	short ReadDay = ReadNumber("\nPlease enter a Day? ");
	short ReadMonth = ReadNumber("\nPlease enter a Month? ");
	short ReadYear = ReadNumber("\nPlease enter a year? ");
	short A_Num = A_Number(ReadMonth);
	short YearNum = YearNumber(ReadYear, A_Num);
	short MonthNum = MonthNumer(ReadMonth, A_Num);
	short DayInd = DayIndex(YearNum, MonthNum, ReadDay);



	cout << "\nDate      : " << ReadDay << "/" << ReadMonth << "/" <<  ReadYear << endl;
	cout << "Day order : " << DayInd << endl;
	cout << "Day Name  : " << DayName(DayInd) << endl;
}

int main()
{
	StartProgram();

	return 0;
}