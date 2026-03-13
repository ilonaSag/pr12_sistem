#include <iostream>
#include <Windows.h>
#include <conio.h>
#include <time.h>

int main()
{
    setlocale(0, "rus");

    HANDLE hMutex = CreateMutex(NULL, FALSE, L"printer_mutex");
    if (hMutex == NULL) {
        return GetLastError();
    }

    std::cout << "Принтер запущен" << std::endl;

    int timeLife = 0;
    srand(time(NULL));

    while (timeLife < 600)
    {
        std::cout << "Принтер ждет... (" << timeLife << " сек)" << std::endl;

        if (WaitForSingleObject(hMutex, 0) == WAIT_TIMEOUT)
        {
            system("cls");

            std::cout << "Начало печати" << std::endl;

            WaitForSingleObject(hMutex, INFINITE);

            int printTime = 5 + rand() % 11;
            std::cout << "Печать будет длиться " << printTime << " секунд" << std::endl;

            int seconds = 0;
            while (seconds < printTime)
            {
                Sleep(1000);
                seconds++;
                std::cout << seconds << "..." << std::endl;

                if (seconds == 10)
                {
                    std::cout << "Ошибка печати" << std::endl;
                }
            }

            std::cout << "Печать завершена" << std::endl;

            ReleaseMutex(hMutex);
            timeLife = 0;
            Sleep(1000);
            system("cls");
        }
        else
        {
            ReleaseMutex(hMutex);
            timeLife++;
            Sleep(1000);
        }
    }

    CloseHandle(hMutex);
    std::cout << "Принтер выключился (10 минут бездействия)" << std::endl;
    _getch();

    return 0;
}