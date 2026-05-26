#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <conio.h>
#include <ctime>

const int BOARD_SIZE = 17;


bool isOnSnake(const std::vector<std::pair<int, int>>& snake, int row, int col) {
	for (int i = 0; i < snake.size(); i++) {
		if (snake[i].first == row && snake[i].second == col) {
			return true;
		}
	}
	return false;
}


void render(const std::vector<std::pair<int, int>>& snake, std::pair<int, int> food) {
	std::cout << "+----------------------------------+\n";
	
	for (int row = 0; row < BOARD_SIZE; row++) {
		std::cout << '|';
		for (int col = 0; col < BOARD_SIZE; col++) {
			if (isOnSnake(snake, row, col)) {
				std::cout << "# ";
			}
			else if (row == food.first && col == food.second) {
				std::cout << "* ";
			}
			else {
				std::cout << "  ";
			}
		}
		std::cout << '|';
		std::cout << std::endl;
	}
	std::cout << "+----------------------------------+\n";
}


void moveSnake(std::vector<std::pair<int, int>>& snake, std::pair<int, int> direction, bool grow) {
	std::pair <int, int> newHead;
	std::pair<int, int> head = snake.back();
	
	newHead.first = head.first + direction.first;
	newHead.second = head.second + direction.second;

	snake.push_back({ newHead });
	
	if (!grow) {
		snake.erase(snake.begin()); //only erase tail when grow is false
	}
}


char getInput() {
	if (_kbhit()) {
		char key = _getch();
		return key;
	}
	else {
		return 0;
	}
}


std::pair<int, int> updateDirection(char key, std::pair<int, int> current) {
	std::pair<int, int> proposed = current;

	switch (key) {
		case 'w':
			proposed = { -1, 0 };
			break;
		case 's':
			proposed = { 1, 0 };
			break;
		case 'a':
			proposed = { 0, -1 };
			break;
		case 'd':
			proposed = { 0, 1 };
			break;
		default:
			break;
	}
	
	if (proposed.first == -current.first && proposed.second == -current.second) {
		return current;
	}

	return proposed;
}


std::pair<int, int> spawnFood(const std::vector<std::pair<int, int>>& snake) {
	int row, col;
	do {
		row = rand() % BOARD_SIZE;
		col = rand() % BOARD_SIZE;
	} while (isOnSnake(snake, row, col));
	return { row, col };
}


int main() {
	srand(time(NULL));
	std::vector<std::pair<int, int>> snake = { {8, 3}, {8, 4}, {8, 5} };
	std::pair<int, int> food = { 8, 12 };
	std::pair<int, int> direction = { 0, 1 };

	std::cout << "\033[2J\033[H";

	while (true) {
		std::cout << "\033[H";
		render(snake, food);

		char key = getInput();
		direction = updateDirection(key, direction);

		std::pair<int, int> newHead = {
			snake.back().first + direction.first,
			snake.back().second + direction.second
		};

		bool willEat = (newHead == food);

		bool hitWall = (newHead.first < 0 || newHead.first >= BOARD_SIZE ||
			newHead.second < 0 || newHead.second >= BOARD_SIZE);

		bool hitSelf = isOnSnake(snake, newHead.first, newHead.second);

		if (hitWall || hitSelf) {
			render(snake, food);
			std::cout << "Game Over!\n";
			break;
		}

		moveSnake(snake, direction, willEat);

		if (willEat) {
			if (snake.size() == BOARD_SIZE * BOARD_SIZE) {
				render(snake, food);
				std::cout << "You Win!\n";
				break;
			}
			food = spawnFood(snake); //spawn food and store pair in food variable
		}

		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}
	return 0;
}