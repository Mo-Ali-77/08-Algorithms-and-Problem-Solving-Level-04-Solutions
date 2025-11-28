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

string ReplaceWordInString(string S1, string StringToReplace, string sRepalceTo)
{
	short pos = S1.find(StringToReplace);
	while (pos != std::string::npos)
	{
		S1 = S1.replace(pos, StringToReplace.length(), sRepalceTo);
		pos = S1.find(StringToReplace);//find next
	}
	return S1;
}

string FormatDate(sDate Date, string Format = "dd/mm/yyyy")
{
	string FormattedDateString = "";
	FormattedDateString = ReplaceWordInString(Format, "dd", to_string(Date.Day));
	FormattedDateString = ReplaceWordInString(FormattedDateString, "mm", to_string(Date.Month));
	FormattedDateString = ReplaceWordInString(FormattedDateString, "yyyy", to_string(Date.Year));

	return FormattedDateString;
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

		string stringDate = ReadDate("\nPlease enter Date dd/mm/yyyy ? ");
		sDate Date = StringToDate(stringDate);
		cout << "\n" << FormatDate(Date);
		cout << "\n" << FormatDate(Date, "yyyy/dd/mm");
		cout << "\n" << FormatDate(Date, "mm/dd/yyyy");
		cout << "\n" << FormatDate(Date, "mm-dd-yyyy");
		cout << "\n" << FormatDate(Date, "dd-mm-yyyy");
		cout << "\n" << FormatDate(Date, "Day:dd Month:mm Year:yyyy");
		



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