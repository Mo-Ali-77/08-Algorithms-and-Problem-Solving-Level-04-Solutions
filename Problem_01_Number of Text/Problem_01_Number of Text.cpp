#include<iostream>
#include <string>
using namespace std;

// Solution By [ Mohammed Ali Al-Amoudi ]
int ReadNumber(const string Message)
{
	int Number;
	cout << Message;
	cin >> Number;

	while (cin.fail())
	{
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		cout << "Invaild the number, Please enter a vaild one? ";
		cin >> Number;
	}

	return Number;
}

int  AbsoluteNumber(int Number)
{
	return Number < 0 ? Number * -1 : Number;
}

string TextOfNumber(int Number)
{
	if (Number == 0)
		return "";
	else if (Number < 0)
		return "Negative " + TextOfNumber(AbsoluteNumber(Number));
	else if (Number >= 1 && Number <= 19)
	{
		string arr[] = { "","One","Two","Three","Four","Five","Six","Seven",
						"Eight","Nine","Ten","Eleven","Twelve","Thirteen","Fourteen",
						"Fifteen","Sixteen","Seventeen","Eighteen","Nineteen" };
		return arr[Number];
	}

	else if (Number >= 20 && Number <= 99)
	{
		string arr[] = { "","","Twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty", "Ninety" };
		return arr[Number / 10] + " " + TextOfNumber(Number % 10);
	}

	else if (Number >= 100 && Number <= 999)
		return TextOfNumber(Number / 100) + " hundred " + TextOfNumber(Number % 100);

	else if (Number >= 1000 && Number <= 999999)
		return TextOfNumber(Number / 1000) + " thousand " + TextOfNumber(Number % 1000);
	
	else if (Number >= 1000000 && Number <= 999999999)
		return TextOfNumber(Number / 1000000) + " million " + TextOfNumber(Number % 1000000);

	else 
		return TextOfNumber(Number / 1000000000) + " billion " + TextOfNumber(Number % 1000000000);
	
	return "";

}

int main()
{
	int Number = ReadNumber("Please, Enter a number to ? ");
	cout << TextOfNumber(Number);
	system("pause>0");

	return 0;
}