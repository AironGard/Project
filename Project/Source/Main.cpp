#include <iostream>
#include "Source.h"

int main()
{
	setlocale(0, "RU");
	
	//TEST
	testGame();
	return 0;

	//CREATE
	int width;
	int length;

	std::cout << "Enter the dimensions of the map: ";
	std::cin >> length >> width;

	char ROW = length;
	char COL = width;

	char robot = '@';

	//GAME
	char management;
	std::cout << '\t' << "======================" << std::endl;
	std::cout << '\t' << " Welcome to the game!" << std::endl;
	std::cout << '\t' << "======================" << std::endl << std::endl;


	//Func
	char** arr = arrCreator(ROW, COL);

	arrSet(arr, ROW, COL);
	arrRegion(arr, ROW, COL);
	arrTrap(arr, ROW, COL);
	arrPoint(arr, ROW, COL);
	arrOutput(arr, ROW, COL);
	char** robotPos = RobotSpawn(arr, ROW, COL, robot);

	removeArr(arr, ROW, COL);
}