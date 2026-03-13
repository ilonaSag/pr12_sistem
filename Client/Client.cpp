#include <iostream>
#include <Windows.h>
#include <conio.h>

int main()
{
    setlocale(0, "rus");

    std::cout << "1 - фоновый приоритет" << std::endl;
    std::cout << "2 - нормальный приоритет" << std::endl;
    std::cout << "3 - высокий приоритет" << std::endl;
    std::cout << "Любая другая клавиша - обычный режим" << std::endl;

    int key = _getch();

    if (key == '1')
        SetPriorityClass(GetCurrentProcess(), IDLE_PRIORITY_CLASS);
    else if (key == '2')
        SetPriorityClass(GetCurrentProcess(), NORMAL_PRIORITY_CLASS);
    else if (key == '3')
        SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);

    while (true)
    {
        system("cls");

        HANDLE hMutex = OpenMutex(SYNCHRONIZE, FALSE, L"printer_mutex");

        if (hMutex == NULL)
        {
            std::cout << "Принтер не работает!" << std::endl;
            std::cout << "Нажмите любую клавишу" << std::endl;

            _getch;
        }
        else
        {
            std::cout << "Принтер работает" << std::endl;
            std::cout << "Нажмите пробел" << std::endl;

            int ch = _getch();

            if (ch == 32)
            {
                DWORD waitResult = WaitForSingleObject(hMutex, 0);

                if (waitResult == WAIT_TIMEOUT)
                {
                    std::cout << "Принтер занят!" << std::endl;
                    Sleep(1000);
                }
                else
                {
                    std::cout << "Печатает" << std::endl;


                    std::cout << "Нажмите любую клавишу для продолжения" << std::endl;

                    _getch();
                    ReleaseMutex(hMutex);

                    std::cout << "Печатает!" << std::endl;
                    Sleep(2000);
                }
            }

            CloseHandle(hMutex);
        }
    }

    return 0;
}