#pragma once

//создает массив
char** arrCreator(char ROW, char COL);
//заполняет массив нулями
char** arrSet(char** arr, char ROW, char COL);
//выводит массив
void arrOutput(char** arr, char ROW, char COL);
//Границы 1 and #
char** arrRegion(char** arr, char ROW, char COL);
//Спавн робота
char** RobotSpawn(char** arr, char ROW, char COL, char robot);
//Ловушки *
char** arrTrap(char** arr, char ROW, char COL);
//Цель $
char** arrPoint(char** arr, char ROW, char COL);



//удаление массива
void removeArr(char** arr, char ROW, char COL);
//Функция тестирования игры
void testGame();
