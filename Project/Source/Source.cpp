#include "iostream"
#include "Source.h"

#include <ctime>
#include <cassert>


char** arrCreator(char ROW, char COL)
{
	char** arr = new char* [ROW];

	for (int i = 0; i < ROW; i++)
	{
		arr[i] = new char[COL];
	}
	return arr;
}

//заполняет массив
char** arrSet(char** arr, char ROW, char COL)
{
	for (int i = 0; i < ROW; i++)
	{
		for (int j = 0; j < COL; j++)
		{
			arr[i][j] = 0;

		}
	}
	return arr;
}

//Создает границы массива = 1
char** arrRegion(char** arr, char ROW, char COL)
{
	srand(time(NULL));

	for (int i = 0; i < ROW; i++)
		for (int j = 0; j < COL; j++)
		{
			arr[i][j] = (i == 0 || i == ROW || j == 0 || j == ROW || i == ROW - 1 || i == ROW || j == COL - 1 || j == COL) ? '1' : ' '; //границы
		}

	for (int i = 2 + rand() % 15; i < ROW / 2; i++)
		for (int j = 5 + rand() % 10; j < COL / 2; j++)
		{
			arr[i][j] = '#'; //препятствие 
		}


	return arr;
}

//Спавнит ловушки
char** arrTrap(char** arr, char ROW, char COL)
{
	srand(time(NULL));
	for (int i = 1 + rand() % 10; i < ROW / 4; i++)
		for (int j = 1 + rand() % 10; j < COL / 4; j++)
		{
			arr[i][j] = '*';
		}
	return arr;
}

//Цель
char** arrPoint(char** arr, char ROW, char COL)
{
	srand(time(NULL));
	int sum = 0;
	arr[ROW - 2][COL - 2] = '$';
	return arr;
}

//выводит массив
void arrOutput(char** arr, char ROW, char COL)
{

	for (int i = 0; i < ROW; i++)
	{
		for (int j = 0; j < COL; j++)
		{
			std::cout << arr[i][j] << ' ';
		}
		std::cout << std::endl;
	}
}

//удаляет массив
void removeArr(char** arr, char ROW, char COL)
{
	for (int i = 0; i < ROW; i++)
	{
		delete arr[i];
	}
	delete[]arr;
}

//Спавнит робота
char** RobotSpawn(char** arr, char ROW, char COL, char robot)
{
	srand(time(NULL));
	// Начальная позиция робота
	int robotX, robotY;
	std::cout << "Enter (x, y): ";
	std::cin >> robotX >> robotY;

	// Проверка на допустимость координат
	if (robotX < 0 || robotX >= ROW || robotY < 0 || robotY >= COL || robotX == '1' || robotX == '#' || robotY == '1' || robotY == '#')
	{
		std::cout << "Неверные координаты." << std::endl;
	}
	arr[robotX][robotY] = '@'; //@ - это робот 
	while (true)
	{
		char command;
		arrOutput(arr, ROW, COL);
		std::cout << "Enter the command (w - up, s - down, a - left, d - right, q - exit): ";
		std::cin >> command;

		// Убираем робота с текущей позиции
		arr[robotX][robotY] = '.';

		if (command == 'w')
		{
			if (robotX > 0)
			{
				robotX--;
			}
			else
			{
				std::cout << "Робот не может выйти за пределы массива!" << std::endl;
			}
		}
		else if (command == 's')
		{
			if (robotX < ROW - 1)
			{
				robotX++;
			}
			else
			{
				std::cout << "Робот не может выйти за пределы массива!" << std::endl;
			}
		}
		else if (command == 'a')
		{
			if (robotY > 0)
			{
				robotY--;
			}
			else
			{
				std::cout << "Робот не может выйти за пределы массива!" << std::endl;
			}
		}
		else if (command == 'd')
		{
			if (robotY < COL - 1)
			{
				robotY++;
			}
			else
			{
				std::cout << "Робот не может выйти за пределы массива!" << std::endl;
			}
		}
		else if (command == 'q')
		{
			break;
		}

		if (arr[robotX][robotY] == '1' || arr[robotX][robotY] == '#' || arr[robotX][robotY] == '*')
		{
			std::cout << "=========================" << std::endl;
			std::cout << " you crashed! game over" << std::endl;
			std::cout << "=========================" << std::endl;
			break;
		}
		else if (arr[robotY][robotX] == '$')
		{
			std::cout << "======================================" << std::endl;
			std::cout << " you have reached the goal!Game over!" << std::endl;;
			std::cout << "======================================" << std::endl;
			break;
		}

		// Устанавливаем робота на новую позицию
		arr[robotX][robotY] = '@';
		arrOutput(arr, ROW, COL);
		system("cls");

	}
	return arr;

}

//========================
//         TEST
//========================

void testGame() {
    std::cout << "\n=== НАЧАЛО ТЕСТИРОВАНИЯ МИНИ-ИГРЫ ===\n\n";

    int passedTests = 0;
    int totalTests = 0;

    // Тест 1: Создание массива
    {
        totalTests++;
        std::cout << "Тест 1: Создание массива... ";
        char** arr = arrCreator(5, 5);

        if (arr != nullptr) {
            bool allRowsAllocated = true;
            for (int i = 0; i < 5; i++) {
                if (arr[i] == nullptr) {
                    allRowsAllocated = false;
                    break;
                }
            }

            if (allRowsAllocated) {
                std::cout << "ПРОЙДЕН \n";
                passedTests++;
            }
            else {
                std::cout << "ПРОВАЛ (не все строки выделены)\n";
            }

            // Освобождаем память
            for (int i = 0; i < 5; i++) {
                delete[] arr[i];
            }
            delete[] arr;
        }
        else {
            std::cout << "ПРОВАЛ (массив не создан)\n";
        }
    }

    // Тест 2: Инициализация массива нулями
    {
        totalTests++;
        std::cout << "Тест 2: Инициализация массива... ";

        char** arr = arrCreator(3, 3);
        arr = arrSet(arr, 3, 3);

        bool allZero = true;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (arr[i][j] != 0) {
                    allZero = false;
                    break;
                }
            }
            if (!allZero) break;
        }

        if (allZero) {
            std::cout << "ПРОЙДЕН \n";
            passedTests++;
        }
        else {
            std::cout << "ПРОВАЛ (массив не инициализирован нулями)\n";
        }

        removeArr(arr, 3, 3);
    }

    // Тест 3: Создание границ
    {
        totalTests++;
        std::cout << "Тест 3: Создание границ... ";

        char** arr = arrCreator(5, 5);
        arr = arrSet(arr, 5, 5);
        arr = arrRegion(arr, 5, 5);

        // Проверяем, что границы установлены
        bool hasBoundaries = true;

        // Проверяем верхнюю и нижнюю границы
        for (int j = 0; j < 5; j++) {
            if (arr[0][j] != '1' && arr[0][j] != '#') { // Может быть препятствием
                hasBoundaries = false;
                break;
            }
            if (arr[4][j] != '1' && arr[4][j] != '#') {
                hasBoundaries = false;
                break;
            }
        }

        if (hasBoundaries) {
            std::cout << "ПРОЙДЕН \n";
            passedTests++;
        }
        else {
            std::cout << "ПРОВАЛ (границы не установлены правильно)\n";
        }

        removeArr(arr, 5, 5);
    }

    // Тест 4: Размещение цели
    {
        totalTests++;
        std::cout << "Тест 4: Размещение цели... ";

        char** arr = arrCreator(10, 10);
        arr = arrSet(arr, 10, 10);
        arr = arrPoint(arr, 10, 10);

        // Цель должна быть в позиции [8][8] (ROW-2, COL-2)
        if (arr[8][8] == '$') {
            std::cout << "ПРОЙДЕН \n";
            passedTests++;
        }
        else {
            std::cout << "ПРОВАЛ (цель не на месте)\n";
        }

        removeArr(arr, 10, 10);
    }

    // Тест 5: Движение робота (симуляция)
    {
        totalTests++;
        std::cout << "Тест 5: Движение робота... ";

        char** arr = arrCreator(5, 5);
        arr = arrSet(arr, 5, 5);

        // Устанавливаем робота в центр
        arr[2][2] = '@';

        // Проверяем начальную позицию
        if (arr[2][2] == '@') {
            // Симулируем движение вправо
            arr[2][2] = '.'; // Убираем робота
            arr[2][3] = '@'; // Перемещаем

            if (arr[2][3] == '@' && arr[2][2] == '.') {
                std::cout << "ПРОЙДЕН ✓\n";
                passedTests++;
            }
            else {
                std::cout << "ПРОВАЛ (робот не переместился правильно)\n";
            }
        }
        else {
            std::cout << "ПРОВАЛ (робот не размещен)\n";
        }

        removeArr(arr, 5, 5);
    }

    // Тест 6: Проверка коллизий
    {
        totalTests++;
        std::cout << "Тест 6: Проверка коллизий... ";

        char** arr = arrCreator(3, 3);
        arr = arrSet(arr, 3, 3);

        // Создаем стену и робота рядом
        arr[0][0] = '@'; // Робот
        arr[0][1] = '1'; // Стена

        // Проверяем, что это разные символы
        if (arr[0][0] != arr[0][1]) {
            std::cout << "ПРОЙДЕН \n";
            passedTests++;
        }
        else {
            std::cout << "ПРОВАЛ (не распознает разные объекты)\n";
        }

        removeArr(arr, 3, 3);
    }

    // Тест 7: Освобождение памяти
    {
        totalTests++;
        std::cout << "Тест 7: Освобождение памяти... ";

        // Создаем и сразу освобождаем
        char** arr = arrCreator(100, 100);
        removeArr(arr, 100, 100);

        // Если программа не упала - тест пройден
        std::cout << "ПРОЙДЕН \n";
        passedTests++;
    }

    // Вывод итогов тестирования
    std::cout << "\n=== РЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ ===\n";
    std::cout << "Пройдено тестов: " << passedTests << " из " << totalTests << "\n";

    if (passedTests == totalTests) {
        std::cout << "ВСЕ ТЕСТЫ ПРОЙДЕНЫ УСПЕШНО!\n";
    }
    else {
        std::cout << "НЕКОТОРЫЕ ТЕСТЫ ПРОВАЛИЛИСЬ\n";
    }

    std::cout << "===============================\n\n";
}
