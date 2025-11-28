#include <iostream>
#include <string>
#include <vector>
using namespace std;


struct sDate
{
	short Year = 0;
	short Month = 0;
	short Day = 0;
};

string ReadDate(const string Message)
{
	string S1;
	cout << Message;
	getline(cin >> ws, S1);

	return S1;
}

vector<string> SplitString(string S1, string Delim)
{
	vector<string> vString;
	short pos = 0;
	string sWord; 

	while ((pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, pos); 
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		S1.erase(0, pos + Delim.length());
	}
	if (S1 != "")
	{
		vString.push_back(S1); 
	}
	return vString;
}

sDate StringToDate(string FullDate)
{
	sDate Date;
	vector <string> vDate;
	vDate = SplitString(FullDate, "/");
	Date.Day = stoi(vDate[0]);
	Date.Month = stoi(vDate[1]);
	Date.Year = stoi(vDate[2]);

	return Date;
}

string DateToString(sDate Date)
{
	return to_string(Date.Day) + "/" + to_string(Date.Month) + "/" + to_string(Date.Year);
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

		string DateString = ReadDate("Please enter Date dd/mm/yyyy ? ");
		sDate Date = StringToDate(DateString);

		cout << "\nDay: " << Date.Day;
		cout << "\nMonth: " << Date.Month;
		cout << "\nYear: " << Date.Year;
		cout << "\nYou Entered: " << DateToString(Date);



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