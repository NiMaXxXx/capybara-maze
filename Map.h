#include <SFML\Graphics.hpp>
const int HEIGHT_MAP = 23;//размер карты высота
const int WIDTH_MAP = 40;//размер карты ширина 
bool MapFull = false;
int countBomb = 50;
sf::String TileMap[HEIGHT_MAP] = {
"0000000000000000000000000000000000000000",
"0                                      0",
"0                                      0",
"0                                      0",
"0                                      0",
"0                                      0",
"0                                      0",
"0                                      0",
"0        b               b             0",
"0                                      0",
"0                                      0",
"0                                      0",
"0                                      0",
"0                                      0",
"0                                      0",
"0                      b               0",
"0                                      0",
"0                                      0",
"0                                      0",
"0        b                             0",
"0                                      0",
"0                                      0",
"0000000000000000000000000000000000000000",
};


void RandomMapGenerate() {//рандомно расставляем камни

	int randomElementX = 0;//случайный элемент по горизонтали
	int randomElementY = 0;//случ эл-т по вертикали
	srand(time(0));//рандом	
	
	int randomexit = 1 + rand() % (WIDTH_MAP - 2);
	TileMap[1][randomexit] = 'e';
	int COUNTSBOMB = countBomb;
	while (COUNTSBOMB > 0) {
		randomElementX = 1 + rand() % (WIDTH_MAP - 1);//рандомное по иксу от 1 до ширина карты-1, чтобы не получать числа бордюра карты
		randomElementY = 1 + rand() % (HEIGHT_MAP - 1);//по игреку так же
		if (TileMap[randomElementY][randomElementX] == ' ') {//если встретили символ пробел, 
			TileMap[randomElementY][randomElementX] = 'b'; //то ставим туда камень.
			//std::cout << "coordinate of Stone X:" << randomElementX << "\n" << "coordinate of Stone Y:" << randomElementY << "\n\n";
			if (TileMap[randomElementY][randomElementX] == 'b' && TileMap[randomElementY - 1][randomElementX] == 'b') TileMap[randomElementY][randomElementX] = ' ';
			if (TileMap[21][randomElementX] == 'b') TileMap[randomElementY][randomElementX] = ' ';
			if (TileMap[20][randomElementX] == 'b') TileMap[randomElementY][randomElementX] = ' ';
			if (TileMap[19][randomElementX] == 'b') TileMap[randomElementY][randomElementX] = ' ';
			if (TileMap[1][randomElementX] == 'b') TileMap[randomElementY][randomElementX] = ' ';
			if (TileMap[2][randomElementX] == 'b') TileMap[randomElementY][randomElementX] = ' ';
			for (int i = 0; i < HEIGHT_MAP; i++) {
				std::string str(TileMap[i]);
				std::size_t found = str.find("bbbb");

				if (found != std::string::npos) {
					str.replace(found, 4, "b  b");
					TileMap[i] = str;
				}
			}
			COUNTSBOMB--;
			
		}
	}
	MapFull = true;
}

void CheckMap() {
	if (MapFull) {
		for (int i = 1; i < (HEIGHT_MAP-1); i++) {
			for (int j = 1; j < (WIDTH_MAP-1); j++) {
				TileMap[i][j] = ' ';
			}
		}
		MapFull = false;
	}
}