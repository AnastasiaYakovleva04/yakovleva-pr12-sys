#include <iostream>
#include <windows.h>
#include <conio.h>
using namespace std;

//принтер

int main()
{
	srand(time(NULL));
	setlocale(0, "ru");
	HANDLE hMutex;
	DWORD result;
	int slp;
	
	hMutex = CreateMutex(NULL, TRUE, L"Global\\mutex");
	if (hMutex == NULL) {
		cout << "Не удалось создать мьютекс" << endl;
		return GetLastError();
	}
	cout << "Принтер запущен" << endl;
	cout << endl;
	
	DWORD startTime = GetTickCount();
	bool printing = false;
	while (true) {
		DWORD currentTime = GetTickCount();
		if (currentTime - startTime >= 1000 * 60 * 10) 
			break;
		if (!printing){
			ReleaseMutex(hMutex);
			result = WaitForSingleObject(hMutex, 0);
			if (result == WAIT_TIMEOUT) {
				printing = true;
				WaitForSingleObject(hMutex, INFINITE);
				cout << "Идет печать" << endl;
				slp = rand() % (15 - 5 + 1) + 5;
				Sleep(slp * 1000);
				if (slp > 10)
					cout << "Ошибка печати" << endl;
				else
					cout << "Готово" << endl;
				ReleaseMutex(hMutex);
				WaitForSingleObject(hMutex, INFINITE);
				printing = false;
				startTime = GetTickCount();
			}
		}
		else
			Sleep(100);
	}
	cout << "Принтер выключен" << endl;
	CloseHandle(hMutex);
	_getch();

	return 0;
}