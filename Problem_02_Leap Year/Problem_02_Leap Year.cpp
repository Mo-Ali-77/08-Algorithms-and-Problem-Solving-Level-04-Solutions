#include<iostream>

using namespace std;


bool IsLeapYear(short Year)
{
	if (Year % 400 == 0)
		return true;
	if ((Year % 4 == 0) && (Year % 100 != 0))
		return true;

	return false;
}

short ReadNumber(const string Message)
{
	short Number;
	cout << Message;
	cin >> Number;

	while (cin.fail() || Number <= 0)
	{
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		cout << "Invaild the number, Please enter a vaild one? ";
		cin >> Number;
	}

	return Number;
}

void RestScreen()
{
	system("cls");
}

void startProgram()
{
	char YorN = 'Y';
	do
	{
		RestScreen();
		short Year = ReadNumber("\nEnter a Year ? ");

		if (IsLeapYear(Year))
		{
			cout << "\nYes,[" << Year << "]It's Leap Year.\n";
		}
		else
		{
			cout << "\nNO,[" << Year << "] It is NOT Leap Year.\n";
		}

		cout << "\nDo you want to enter another year? Y/N ? ";
		cin >> YorN;
	} while (tolower(YorN) == 'y');
	
	cout << "\nEnter any key to Exit Program....";
}

int main()
{
	startProgram();
	system("pause>0");
	
	return 0;
}