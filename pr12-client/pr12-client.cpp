#include <iostream>
#include <windows.h>
#include <conio.h>
using namespace std;

//клиент

int main()
{
	setlocale(0, "ru");
	srand(time(NULL));

	int priority = rand() % 3;
	switch (priority) {
	case 0:
		SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
		cout << "Приоритет: фоновый" << endl;
		break;
	case 1:
		SetPriorityClass(GetCurrentProcess(), NORMAL_PRIORITY_CLASS);
		cout << "Приоритет: нормальный" << endl;
		break;
	case 2:
		SetPriorityClass(GetCurrentProcess(), ABOVE_NORMAL_PRIORITY_CLASS);
		cout << "Приоритет: высокий" << endl;
		break;
	}

	HANDLE hMutex = OpenMutex(SYNCHRONIZE, FALSE, L"Global\\mutex");
	if (hMutex == NULL) {
		cout << "Принтер не найден" << endl;
		return GetLastError();
	}
	cout << "Клиент готов отдать печать" << endl;
	_getch();

	WaitForSingleObject(hMutex, INFINITE);
	cout << "Задание отправлено на печать" << endl;
	ReleaseMutex(hMutex);

	WaitForSingleObject(hMutex, INFINITE);
	cout << "Печать завершена" << endl;
	ReleaseMutex(hMutex);

    _getch();

	CloseHandle(hMutex);
	return 0;
}
