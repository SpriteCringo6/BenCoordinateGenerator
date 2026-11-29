#include <iostream>
#include <random>

int x; //x coord
int y; //y coord
int num; //# of coordinates

int minX = 1;
int maxX = 20;
int minY = 1;
int maxY = 20;

int minNum = 4;
int maxNum = 5;

char type; //current char user has typed in

std::mt19937 mt{std::random_device{}()}; //instantiates a mersenne twister, random_device is a seed for the mt that makes it random

std::uniform_int_distribution<int> numGen{minNum, maxNum};
std::uniform_int_distribution<int> xGen{ minX, maxX };
std::uniform_int_distribution<int> yGen{ minY, maxY };

bool running = true;

char input() {

	while (true) {
		std::cin >> type; //reads the type of command user wants

		switch (type) {
			case 'g':
			case 'p':
			case 'r':
			case 'h':
			case 'e':
				return type;
			default:
				std::cout << type << " is not a valid command. \n\n";
		}
	}
}

void help() {
	std::cout << "Type \"g\" to generate coordinates\n";
	std::cout << "Type \"p\" to edit the parameters\n";
	std::cout << "Type \"r\" to reset to default parameters\n";
	std::cout << "Type \"h\" for help \n";
	std::cout << "Type \"e\" to exit program \n\n";


	return;
}

//CHECK CHECK CHECKSS
void parameters() {
	std::cout << "Enter minimum x value:\n";
	std::cin >> minX;

	std::cout << "Enter maximum x value:\n";
	std::cin >> maxX;

	std::cout << "Enter minimum y value:\n";
	std::cin >> minY;

	std::cout << "Enter maximum y value:\n";
	std::cin >> maxY;

	std::cout << "Enter minimum # of coordinates to generate:\n";
	std::cin >> minNum;

	std::cout << "Enter maximum # of coordinates to generate:\n";
	std::cin >> maxNum;

	numGen = std::uniform_int_distribution<>{minNum, maxNum};
	xGen = std::uniform_int_distribution<>{ minX, maxX };
	yGen = std::uniform_int_distribution<>{ minY, maxY };

	std::cout << "New parameters applied!\n\n";
}

void generate() {
	num = numGen(mt);

	for (int i = 0; i < num; i++) {
		x = xGen(mt);
		y = yGen(mt);

		if (i == num - 1) {
			std::cout << "(" << x << ", " << y << ") \n";
		}
		else if (i % 2 == 0) {
			std::cout << "(" << x << ", " << y << ") \t";
		}
		else {
			std::cout << "(" << x << ", " << y << ") \n";
		}
	}

	std::cout << "Coordinates generated!\n\n";
}

void reset(){
	minX = 1;
	maxX = 20;
	minY = 1;
	maxY = 20;

	minNum = 4;
	maxNum = 5;

	numGen = std::uniform_int_distribution<>{ minNum, maxNum };
	xGen = std::uniform_int_distribution<>{ minX, maxX };
	yGen = std::uniform_int_distribution<>{ minY, maxY };

	std::cout << "Parameters reset!\n\n";
}


//AWESOME MAIN!!
int main() {
	std::cout << "Welcome to the Ben's random coordinate picker!" << '\n';
	help();

	while (running) {
		input();

		if (type == 'h') {
			help();
		}
		else if (type == 'g') {
			generate();
		}
		else if (type == 'p') {
			parameters();
		}
		else if (type == 'r') {
			reset();
		}
		else {
			running = false;
		}


	}

	std::cout << "Goodbye!";
}