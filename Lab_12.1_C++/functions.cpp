#include "functions.h"
#include <iostream>
#include <fstream>
#include <Windows.h>
using namespace std;


void CreateBinFile(const char* fname)
{
	ofstream fout(fname, ios::binary);
	if (!fout)
	{
		cout << u8"Помилка відкриття файлу для запису" << endl;
		return;
	}


	int x;
	char ch;
	do
	{
		cout << u8"Введіть число: ";
		cin >> x;
		fout.write((char*)&x, sizeof(x));
		cout << u8"Продовжити? (y/n): ";
		cin >> ch;
	} while (ch == 'y' || ch == 'Y');


	fout.close();
}


void ProcessBinFile(const char* fin, const char* fout)
{
	ifstream fbin(fin, ios::binary);
	ofstream fbout(fout, ios::binary);


	if (!fbin || !fbout)
	{
		cout << u8"Помилка відкриття файлів" << endl;
		return;
	}


	int x;
	bool hasNeg = false, hasPos = false;
	int maxNeg = 0;
	int minPos = 0;


	while (fbin.read((char*)&x, sizeof(x)))
	{
		if (x < 0)
		{
			if (!hasNeg || x > maxNeg)
			{
				maxNeg = x;
				hasNeg = true;
			}
		}
		if (x > 0)
		{
			if (!hasPos || x < minPos)
			{
				minPos = x;
				hasPos = true;
			}
		}
	}


	if (hasNeg)
		fbout.write((char*)&maxNeg, sizeof(maxNeg));
	if (hasPos)
		fbout.write((char*)&minPos, sizeof(minPos));


	fbin.close();
	fbout.close();
}


void PrintBinFile(const char* fname)
{
	ifstream fin(fname, ios::binary);
	if (!fin)
	{
		cout << u8"Помилка відкриття файлу" << endl;
		return;
	}

	int x;
	cout << u8"Вміст файлу: ";
	while (fin.read((char*)&x, sizeof(x)))
	{
		cout << x << " ";
	}
	cout << endl;

	fin.close();
}