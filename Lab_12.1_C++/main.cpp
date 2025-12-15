#include <iostream>
#include "functions.h"
#include <windows.h>
using namespace std;


int main()
{
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);


	char fname1[100];
	char fname2[100];


	cout << u8"Введіть ім'я вхідного файлу: ";
	cin >> fname1;
	cout << u8"Введіть ім'я результуючого файлу: ";
	cin >> fname2;


	CreateBinFile(fname1);
	ProcessBinFile(fname1, fname2);
	PrintBinFile(fname2);


	return 0;
}