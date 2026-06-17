#include <SFML/Graphics.hpp>
#include <iostream>
#include "Map.h"
#include "View.h"
#include "Windows.h"
#include <sstream>
#include "Menu.h"
#include "LeaderBoard.h"
#include <iomanip>


using namespace std;
using namespace sf;
String NamePlayer = "";



void MainMenu(RenderWindow& window);
void Info(RenderWindow& window);
void Records(RenderWindow& window);
void Change(RenderWindow& window);


class Entity {
protected:
	float w, h, x = 0, y = 0;

	Entity(float X, float Y, float W, float H) {
		w = W; h = H;
		x = X; y = Y;

	}

	virtual void update(float time) = 0;//все потомки переопределяют эту ф-цию

};

class Player : public Entity {
public:
	float dx, dy, speed;
	int dir, level = 1;
	bool Life, reseted = true, canMove = false;
	String File;
	Image image;
	Texture texture;
	Sprite sprite;

	Player(String F, float X, float Y, float W, float H) : Entity(X, Y, W, H) {
		dir = 0, speed = 0, Life = true;
		File = F;
		w = W; h = H;
		image.loadFromFile("assets/" + File);
		texture.loadFromImage(image);
		sprite.setTexture(texture);
		sprite.setTextureRect(IntRect(56, 7, w, h));
		sprite.setOrigin(w / 2, h / 2);
	}

	void MoveBack()
	{
		x = Height / 2;
		y = Width / 2 + 270;
	}



	virtual void update(float time) override
	{

		switch (dir)
		{
		case 0: dx = speed; dy = 0; break;
		case 1: dx = -speed; dy = 0; break;
		case 2: dx = 0; dy = speed; break;
		case 3: dx = 0; dy = -speed; break;
		}

		x += dx * time;
		interactionWithMap(dx, 0);
		y += dy * time;
		interactionWithMap(0, dy);

		speed = 0;
		sprite.setPosition(x + w / 2, y + h / 2);
		if (Life) { GetPlayerCoodinateView(x, y); }

	}



	void interactionWithMap(float Dx, float Dy)
	{

		for (int i = y / 32; i < (y + h) / 32; i++)
			for (int j = x / 32; j < (x + w) / 32; j++)
			{
				if (TileMap[i][j] == '0')
				{
					if (dy > 0) { y = i * 32 - h; }
					if (dy < 0) { y = i * 32 + 32; }
					if (dx > 0) { x = j * 32 - w; }
					if (dx < 0) { x = j * 32 + 32; }
				}

				if (TileMap[i][j] == 'b') {
					Life = false;
				}
				if (TileMap[i][j] == 'e') {
					level++;
					reseted = false;
					TileMap[i][j] = ' ';
				}
			}
	}

	float GetPlayerCordX()
	{
		return this->x;
	}
	float GetPlayerCordY()
	{
		return this->y;
	}
};

void DrawMap(Sprite& s_map, RenderWindow& window)
{
	float CurrentFrameBomb = 2;
	Clock clock;
	bool Bomb = false;
	float timy = clock.getElapsedTime().asMicroseconds();
	clock.restart();
	timy = timy / 800;
	for (int i = 0; i < HEIGHT_MAP; i++)
		for (int j = 0; j < WIDTH_MAP; j++)
		{
			if (TileMap[i][j] == ' ')  s_map.setTextureRect(IntRect(0, 0, 32, 32));
			if (TileMap[i][j] == 'b') {
				s_map.setTextureRect(IntRect(32, 0, 32, 32));
			}
			if ((TileMap[i][j] == '0')) s_map.setTextureRect(IntRect(64, 0, 32, 32));
			if ((TileMap[i][j] == 'e')) s_map.setTextureRect(IntRect(96, 0, 32, 32));


			s_map.setPosition(j * 32, i * 32);

			window.draw(s_map);

		}

}

void DeleteBombs(Sprite& s_map, RenderWindow& window) {
	for (int i = 0; i < HEIGHT_MAP; i++)
		for (int j = 0; j < WIDTH_MAP; j++)
		{

			if (TileMap[i][j] == 'b') {
				s_map.setTextureRect(IntRect(0, 0, 32, 32));
				s_map.setPosition(j * 32, i * 32);
			}
			window.draw(s_map);
		}
}
void ReturnBombs(Sprite& s_map, RenderWindow& window) {
	for (int i = 0; i < HEIGHT_MAP; i++)
		for (int j = 0; j < WIDTH_MAP; j++)
		{

			if (TileMap[i][j] == 'b') {
				s_map.setTextureRect(IntRect(32, 0, 32, 32));
				s_map.setPosition(j * 32, i * 32);
			}
			window.draw(s_map);
		}
}

bool StartGame(RenderWindow& window)
{
	String death[2]{ L"Рестарт игры", L"Выход в меню" }, pausi[2]{ L"Продолжить игру", L"Выход в меню" };
	DeathMenu mymenu(window, 250, Width / 2, death, 50, 500);
	DeathMenu pausemenu(window, 100, Width / 2, pausi, 50, 700);
	bool printed = false;
	if (NamePlayer == "") NamePlayer = L"Гость";
	vector<LeaderboardEntry> leaderboard;
	leaderboard = loadLeaderboard("leaderboard.txt");
	Clock pause;
	float PauseGame = pause.getElapsedTime().asSeconds();



	window.clear();
	CheckMap();
	RandomMapGenerate();

	// счетчик времени для анимации 
	Clock clock;
	float time = clock.getElapsedTime().asMicroseconds();
	clock.restart();

	// все для текста на экране
	Font font;
	font.loadFromFile("assets/pixcyr2.ttf");
	Text text("", font, 20), deat("", font, 50), spravka("", font, 20), sprav("", font, 20);
	spravka.setString(L"Для справки по управлению нажмите TAB");
	
	sprav.setString(L"W / Стрелка вверх - идти вверх \nA / стрелка влево - идти влево \nS / стрелка вниз - идти вниз \nD / стрелка вправо - идти вправо \nEscape - меню паузы");
	text.setFillColor(Color(255, 255, 255, 255));
	text.setStyle(Text::Regular);
	deat.setString(L"Вы взорвались!");
	deat.setOrigin(deat.getLocalBounds().width / 2, deat.getLocalBounds().height / 2);
	deat.setPosition(Height / 2, Width / 2 - 100);
	// карта
	Image map_image;
	map_image.loadFromFile("assets/map.png");
	Texture map;
	map.loadFromImage(map_image);
	Sprite s_map;
	s_map.setTexture(map);

	// для отрисовки анимации перса
	float CurrentFrame = 0;
	// счетчик времени в игре
	Clock gametime;
	int GameTime;

	Player p("catcharfull2.png", Height / 2, Width / 2 + 270, 48.0, 48.0);
	view.reset(FloatRect(p.GetPlayerCordX() / Height, p.GetPlayerCordY() / Width + 20, Height, Width));
	view.zoom(0.99f);

	Clock BombClock;
	Time BombDelay = seconds(3);


	bool ShowSpravka = false;

	bool ispaused = false;
	Clock pauseClock;
	Time pauseDuration = seconds(0);

	while (window.isOpen())
	{

		float deltaTime = clock.restart().asMicroseconds() / 800;
		if (!ispaused) {
			if (p.Life) {
				GameTime = int(gametime.getElapsedTime().asSeconds());
			}
			if (p.reseted == false) {
				p.MoveBack();
				CheckMap();
				RandomMapGenerate();
				p.reseted = true;
				countBomb = countBomb + 5;
				BombClock.restart();
				ReturnBombs(s_map, window);
				p.canMove = false;
			}
		}

		Event event;
		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
				window.close();
			if (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape) {
				ispaused = !ispaused;
				pauseClock.restart();
			}
			if (event.type == event.KeyPressed && event.key.code == Keyboard::Tab) ShowSpravka = !ShowSpravka;
		}

		if (p.Life && p.canMove && !ispaused) {
			if (Keyboard::isKeyPressed(Keyboard::Left) || Keyboard::isKeyPressed(Keyboard::A)) {
				p.dir = 1;
				p.speed = 0.1;
				CurrentFrame += 0.005 * deltaTime;
				if (CurrentFrame > 3) {
					CurrentFrame -= 3;
				}
				p.sprite.setTextureRect(IntRect(48 * int(CurrentFrame) + 5, 50, 48, 48));
			}

			if (Keyboard::isKeyPressed(Keyboard::Right) || Keyboard::isKeyPressed(Keyboard::D)) {
				p.dir = 0;
				p.speed = 0.1;
				CurrentFrame += 0.005 * deltaTime;
				if (CurrentFrame > 3) {
					CurrentFrame -= 3;
				}
				p.sprite.setTextureRect(IntRect(48 * int(CurrentFrame) - 5, 99, 48, 48));
			}

			if (Keyboard::isKeyPressed(Keyboard::Up) || Keyboard::isKeyPressed(Keyboard::W)) {
				p.dir = 3;
				p.speed = 0.1;
				CurrentFrame += 0.005 * deltaTime;
				if (CurrentFrame > 3) {
					CurrentFrame -= 3;
				}
				p.sprite.setTextureRect(IntRect(48 * int(CurrentFrame), 152, 48, 48));
			}

			if (Keyboard::isKeyPressed(Keyboard::Down) || Keyboard::isKeyPressed(Keyboard::S)) {
				p.dir = 2;
				p.speed = 0.1;
				CurrentFrame += 0.005 * deltaTime;
				if (CurrentFrame > 3) {
					CurrentFrame -= 3;
				}
				p.sprite.setTextureRect(IntRect(48 * int(CurrentFrame), 2, 48, 48));
			}
			GetPlayerCoodinateView(p.GetPlayerCordX(), p.GetPlayerCordY());
		}

		if (!p.Life && !printed) {
			ReturnBombs(s_map, window);
			leaderboard.emplace_back(NamePlayer, p.level, GameTime);
			sort(leaderboard.begin(), leaderboard.end(), compareEntries);
			if (leaderboard.size() > 10) {
				leaderboard.resize(10);
			}
			saveLeaderboard(leaderboard, "leaderboard.txt");
			printed = true;
		}

		if (!ispaused) {
			
			window.clear();
			DrawMap(s_map, window);
			if (BombClock.getElapsedTime() >= BombDelay) {
				DeleteBombs(s_map, window);
				p.canMove = true;
			}

			window.setView(view);

			ostringstream gameTimeString, levelString;
			wstringstream Name;
			Name << NamePlayer.toWideString();
			levelString << p.level;
			gameTimeString << (int(GameTime) - int(pauseDuration.asSeconds()));
			text.setString(L"Ваш текущий уровень: " + levelString.str() + "\nВремя игры: " + gameTimeString.str() + "\nИмя: " + Name.str());
			text.setPosition(view.getCenter().x - Height / 2 + 10, view.getCenter().y + Width / 3 + 40);
			spravka.setPosition(view.getCenter().x - Height / 2 + 10, view.getCenter().y + Width / 3 -600);
			sprav.setPosition(view.getCenter().x - Height / 2 + 10, view.getCenter().y + Width / 3 - 550);
			
				
			window.draw(spravka);
			if (ShowSpravka == true) window.draw(sprav);
			window.draw(p.sprite);
			window.draw(text);
			if (!p.Life && printed) {
				Text pausee("", font, 30);
				pausee.setString("Для подтверждения действия нажмите Space");
				pausee.setOrigin(pausee.getLocalBounds().width / 2, pausee.getLocalBounds().height / 2);
				pausee.setPosition(Height / 2, Width / 2 - 150);
				ReturnBombs(s_map, window);
				window.draw(deat);
				window.draw(pausee);
				mymenu.Draw();
				Event eb;
				while (window.pollEvent(eb)) {
					if (eb.type == Event::KeyReleased && eb.key.code == Keyboard::Left) {
						mymenu.MoveDown();
						break;
					}
					if (eb.type == Event::KeyReleased && eb.key.code == Keyboard::Right) {
						mymenu.MoveUp();
						break;
					}
					if (eb.key.code == Keyboard::Space) {
						switch (mymenu.GetSelect())
						{
						case 0: return true;
						case 1: return false;
						}
					}
				}
			}

			p.update(deltaTime);

			if (Keyboard::isKeyPressed(Keyboard::F6)) {
				return true;
			}
		}
		else {
			Text pausee("", font, 30);
			pausee.setString("Для подтверждения действия нажмите Space");
			pausee.setOrigin(pausee.getLocalBounds().width / 2, pausee.getLocalBounds().height / 2);
			pausee.setPosition(Height / 2, Width / 2 - 150);
			pauseDuration += pauseClock.restart();
			pausemenu.Draw();
			Event eg;
			while (window.pollEvent(eg)) {
				if (eg.type == Event::KeyReleased && eg.key.code == Keyboard::Left) {
					pausemenu.MoveDown();
					break;
				}
				if (eg.type == Event::KeyReleased && eg.key.code == Keyboard::Right) {
					pausemenu.MoveUp();
					break;
				}
				if (eg.type == Event::KeyPressed && eg.key.code == Keyboard::Escape) {
					ispaused = false;
					pauseClock.restart();
				}
				if (eg.key.code == Keyboard::Space) {
					switch (pausemenu.GetSelect())
					{
					case 0: ispaused = false; pauseClock.restart(); break;
					case 1: return false;
					}
				}
			}
			window.draw(pausee);
		}

		window.display();
	}
}

void GameRunning(RenderWindow& window)
{
	if (StartGame(window)) { GameRunning(window); }
}

int main()
{

	RenderWindow window(VideoMode(Height, Width), L"Помогите");

	RectangleShape phon(Vector2f(Height, Width));
	Texture t;
	Font font;
	font.loadFromFile("assets/pixcyr2.ttf");
	Text text("", font, 30);
	text.setString(L"Работа сделана студентом группы И924Б Антоновым Никитой");
	text.setOrigin(text.getLocalBounds().width / 2, text.getLocalBounds().height / 2);
	text.setPosition(Height / 2, Width / 2);
	t.loadFromFile("assets/zastavka.png");
	phon.setTexture(&t);

	window.clear();
	window.draw(phon);
	window.draw(text);
	window.display();

	Sleep(4000);

	MainMenu(window);

	return 0;
}

void draw_button(Texture& Button, Sprite& buttonimage, String File, RenderWindow& window, int originw, int originh, int scale1, int scale2, int x, int y) {
	Button.loadFromFile("assets/" + File);

	buttonimage.setTexture(Button);

	buttonimage.setOrigin(originw, originh);

	buttonimage.setScale(scale1, scale2);

	buttonimage.setPosition(x, y);
	window.draw(buttonimage);
}


void MainMenu(RenderWindow& window) {
	bool inmenu = true;
	window.clear();
	RectangleShape Background(Vector2f(Height, Width + 100));
	Texture Back;
	Back.loadFromFile("assets/Background.png");
	Background.setTexture(&Back);
	Background.setPosition(0, 0);
	Texture Button;
	Sprite buttonimage;


	Clock clock;


	Texture Cat;
	Sprite CatSprite;
	Cat.loadFromFile("assets/face3.png");
	CatSprite.setTexture(Cat);
	CatSprite.setScale(3.5, 3.5);
	CatSprite.setPosition(Height - 650, 250);

	String menu_buttons[5]{ L"Старт", L"Игрок", L"Рекорды", L"Справка", L"Выход" };
	Menu mymenu(window, Height / 5, 200, menu_buttons, 54, 100);
	mymenu.SetColorMenu(Color::White, Color(219, 112, 147));
	mymenu.Alingment();

	Font font;
	font.loadFromFile("assets/pixcyr2.ttf");
	Text sign("", font, 20);
	sign.setFillColor(Color::White);
	sign.setStyle(Text::Regular);
	sign.setString(L"Игру сделал Никита Антонов И924Б");
	sign.setOrigin(sign.getPosition().x / 2, sign.getPosition().y / 2);
	sign.setPosition(Height / 3 + 10, 5);


	Text NameOfGame("", font, 70);
	NameOfGame.setFillColor(Color(248, 248, 255));
	NameOfGame.setStyle(Text::Regular);
	NameOfGame.setString(L"Бегущий по минному полю");
	NameOfGame.setOrigin(NameOfGame.getPosition().x / 2, NameOfGame.getPosition().y / 2);
	NameOfGame.setPosition(Height / 5 - 100, 60);


	Text NameOfGameU("", font, 70);
	NameOfGameU.setFillColor(Color(77, 34, 14));
	NameOfGameU.setStyle(Text::Regular);
	NameOfGameU.setString(L"Бегущий по минному полю");
	NameOfGameU.setOrigin(NameOfGameU.getPosition().x / 2, NameOfGameU.getPosition().y / 2);
	NameOfGameU.setPosition(Height / 5 - 97, 63);

	RectangleShape rectangle(Vector2f(48, 16)), rectangle2(Vector2f(48, 16));
	rectangle.setFillColor(Color(255, 168, 0));
	rectangle2.setFillColor(Color(219, 90, 0));
	rectangle.setScale(22, 6);
	rectangle2.setScale(22, 6);
	rectangle.setPosition(Height / 4 - 175, 60);
	rectangle2.setPosition(Height / 4 - 170, 65);


	float Currentframe = 0;
	float CurFram = 0;
	Clock clo;

	while (window.isOpen()) {
		clock.restart();



		float time = clock.getElapsedTime().asMicroseconds();
		time /= 800;

		if (inmenu) {
			Currentframe += 3 * time;
			if (Currentframe > 3) Currentframe -= 3;
			CatSprite.setTextureRect(IntRect(144 * int(Currentframe), 0, 144, 144));
		}








		Event event;
		while (window.pollEvent(event)) {
			if (event.type == Event::Closed) { window.close(); }
			if (event.type == Event::KeyReleased) {
				if (event.key.code == Keyboard::Up || event.key.code == Keyboard::W) { mymenu.MoveUp(); }
				if (event.key.code == Keyboard::Down || event.key.code == Keyboard::S) { mymenu.MoveDown(); }

				if (event.key.code == Keyboard::Return) {
					switch (mymenu.GetSelect())
					{
					case 0: GameRunning(window); break;
					case 1: Change(window); break;
					case 2: Records(window); break;
					case 3: Info(window); break;
					case 4: window.close(); break;
					}
				}
			}

		}


		window.clear();

		window.draw(Background);
		window.draw(rectangle2);
		window.draw(rectangle);
		draw_button(Button, buttonimage, "ClickedGold.png", window, 24, 8, 6, 6, Height / 5, 235);
		draw_button(Button, buttonimage, "ClickedGold.png", window, 24, 8, 6, 6, Height / 5, 335);
		draw_button(Button, buttonimage, "ClickedGold.png", window, 24, 8, 6, 6, Height / 5, 435);
		draw_button(Button, buttonimage, "ClickedGold.png", window, 24, 8, 6, 6, Height / 5, 535);
		draw_button(Button, buttonimage, "ClickedGold.png", window, 24, 8, 6, 6, Height / 5, 635);
		window.draw(CatSprite);
		mymenu.Draw();
		window.draw(sign);
		window.draw(NameOfGameU);
		window.draw(NameOfGame);
		window.display();

	}
}

void Info(RenderWindow& window) {
	window.clear();
	Font fontinfo;
	fontinfo.loadFromFile("assets/pixcyr2.ttf");
	Text text1("", fontinfo, 40);
	text1.setFillColor(Color(0, 0, 0));
	Text text2("", fontinfo, 40);
	text2.setFillColor(Color(0, 0, 0));

	RectangleShape Background(Vector2f(Height, Width + 20));
	Texture Back;
	Back.loadFromFile("assets/paper.png");
	Background.setTexture(&Back);


	while (window.isOpen()) {
		Event einf;
		while (window.pollEvent(einf)) {
			if (einf.type == Event::Closed) { window.close(); }
			if (einf.type == Event::KeyPressed) {
				if (einf.key.code == Keyboard::Escape) {
					MainMenu(window);
				}
			}
		}
		text1.setString(L"         Управление        \nW/Стрелка вверх - вверх         \nA/стрелка влево - влево         \nS/стрелка вниз - вниз          \nD/стрелка вправо - вправо         \nSpace - пауза         \nEsc - выход в меню");
		text1.setPosition(Height / 4 + 30, 50);
		text2.setString(L"             Правила игры:     \nНа карте генерируются рандомно мины,         \nзатем, спустя 4 секунды исчезают         \nваша задача пройти от одного конца поля         \nдо другого не задев пропавшие с поля мины");
		text2.setPosition(Height / 4 - 190, 400);
		window.draw(Background);
		window.draw(text1);
		window.draw(text2);
		window.display();
	}
}

void Change(RenderWindow& window) {
	bool nameentered = false, ExitMenu = false;
	NamePlayer = "";
	Font font;
	font.loadFromFile("assets/pixcyr2.ttf");
	Text text("", font, 60);
	text.setFillColor(Color(255, 255, 255, 255));
	text.setStyle(Text::Regular);
	wstring Name;

	RectangleShape backchange(Vector2f(Height, Width + 100));
	Texture BackGround;
	BackGround.loadFromFile("assets/changeback.png");
	backchange.setTexture(&BackGround);
	backchange.setPosition(0, -5);


	RectangleShape error(Vector2f(550, 50));
	Text text2("", font, 20), esc("", font, 20);
	error.setPosition(Height / 2, Width / 2 + 150);
	text2.setPosition(error.getPosition().x, error.getPosition().y - 5);
	text2.setString(L"Вы превысили количество символов в нике(10)");
	text2.setOrigin(text2.getLocalBounds().width / 2, text2.getLocalBounds().height / 2);
	error.setOrigin(error.getSize().x / 2, error.getSize().y / 2);
	text2.setFillColor(Color::Red);
	while (window.isOpen()) {
		if (ExitMenu) break;
		Event e;
		while (window.pollEvent(e) && nameentered == false) {
			if (e.type == Event::TextEntered) {
				cout << e.key.code << endl;
				if ((e.text.unicode < 128 || (e.text.unicode >= 1040) && e.text.unicode <= 1103) && (e.text.unicode != 9 && e.text.unicode != 27)) {
					if (e.text.unicode == 13) { nameentered = true; break; }
					else if (e.text.unicode == 8) {
						if (!NamePlayer.isEmpty()) {
							NamePlayer.erase(NamePlayer.getSize() - 1);
						}
					}
					else {
						if (NamePlayer.getSize() < 11) {
							cout << "ASCII character typed: " << static_cast<char>(e.text.unicode) << endl;
							NamePlayer += static_cast<wchar_t>(e.text.unicode);
							wcout << NamePlayer.toWideString();
						}
						else {
							error.setFillColor(Color::White);

						}

					}
				}
			}
			if (e.type == Event::Closed) window.close();

		}

		if (NamePlayer.getSize() > 10) {
			NamePlayer = NamePlayer.substring(0, 10);
		}
		esc.setString(L"Для выхода из меню введите имя, затем нажмите Enter и нажмите Escape");
		esc.setOrigin(esc.getLocalBounds().width / 2, esc.getLocalBounds().height / 2);
		esc.setPosition(Height / 2, Width - 20);
		esc.setFillColor(Color::White);
		wstringstream Name;
		Name << NamePlayer.toWideString();
		text.setString(L"Ваше имя будет:\n  " + Name.str());
		text.setOrigin(text.getLocalBounds().width / 2, text.getLocalBounds().height / 2);
		text.setPosition(Height / 2, Width / 2 + 50);
		window.clear();
		window.draw(backchange);
		window.draw(text);
		window.draw(esc);
		if (NamePlayer.getSize() >= 10) { window.draw(error); window.draw(text2); }
		window.display();
		if (nameentered && e.text.unicode == 27) ExitMenu = true;
	}
	if (ExitMenu) MainMenu(window);
}

void Records(RenderWindow& window) {
	bool DontShow = false, notc = true;
	RectangleShape board(Vector2f(800, 700)), background(Vector2f(Height, Width + 100));
	Texture boardy, backtext;
	boardy.loadFromFile("assets/leaderboard.png");
	board.setTexture(&boardy);
	board.setOrigin(board.getSize().x / 2, board.getSize().y / 2);
	
	backtext.loadFromFile("assets/backleader.png");
	background.setTexture(&backtext);
	background.setPosition(0, 0);
	vector<LeaderboardEntry> leaderboard = loadLeaderboard("leaderboard.txt");
	window.clear();
	Font font;
	font.loadFromFile("assets/pixcyr2.ttf");
	Text leader("", font, 35), toprint("", font, 20), succefsulprint("", font, 18), ctext("", font, 20), leadert("", font, 30), esc("", font, 20);


	esc.setString(L"Для выхода из меню нажмите Escape");
	ctext.setString(L"Для очистки списка нажмите C");
	toprint.setString(L"Чтобы подготоваить файл к печать нажмите P");
	succefsulprint.setString(L"Файл 'LeaderboardToPrint.txt' успешно создан");
	leadert.setString(L"Имя         Уровень  Время");


	esc.setOrigin(esc.getLocalBounds().width / 2, esc.getLocalBounds().height / 2);
	leadert.setOrigin(leadert.getLocalBounds().width / 2, leadert.getLocalBounds().height / 2);
	toprint.setOrigin(toprint.getLocalBounds().width / 2, toprint.getLocalBounds().height / 2);
	ctext.setOrigin(ctext.getLocalBounds().width / 2, ctext.getLocalBounds().height / 2);
	succefsulprint.setOrigin(succefsulprint.getLocalBounds().width / 2, succefsulprint.getLocalBounds().height / 2);


	esc.setPosition(220, Width - 20);
	leadert.setPosition(Height / 2 + 5, 220);
	toprint.setPosition(Height - 270, Width - 15);
	ctext.setPosition(Height - 200, Width - 40);
	succefsulprint.setPosition(Height / 2, Width - 70);


	esc.setFillColor(Color::Black);
	succefsulprint.setFillColor(Color::Green);
	leader.setFillColor(Color::Black);
	ctext.setFillColor(Color::Black);
	toprint.setFillColor(Color::Black);
	//wstring leadertext;
	leadert.setFillColor(Color::Black);

	std::wostringstream leadertext; // Пустая строка для лидерборда

	for (const auto& entry : leaderboard) {
		// Форматируем каждую запись с помощью отступов между значениями
		leadertext << left << setw(14) << entry.name << left << setw(5)
			<< entry.score1 << internal << setw(2)
			<< entry.score2 << L"\n";
	}

	leader.setString(leadertext.str());

	leader.setOrigin(leader.getLocalBounds().width / 2, leader.getLocalBounds().height / 2);
	leader.setPosition(Height / 2, Width / 2 + 90);
	board.setPosition(Height / 2, Width / 2);
	while (window.isOpen()) {
		Event ev;
		while (window.pollEvent(ev)) {
			if (ev.type == Event::Closed) window.close();
			if (ev.type == Event::KeyPressed && ev.key.code == Keyboard::Escape) MainMenu(window);
			if (ev.type == Event::KeyPressed && ev.key.code == Keyboard::P) { saveLeaderboard2(leaderboard, "LeaderboardToPrint.txt"); DontShow = true; }
			if (ev.type == Event::KeyPressed && ev.key.code == Keyboard::C) { leaderboard.clear(); saveLeaderboard(leaderboard, "Leaderboard.txt"); notc = false; }
		}
		window.clear();
		window.draw(background);
		window.draw(board);
		window.draw(leadert);
		if (DontShow == true) window.draw(succefsulprint);
		window.draw(toprint);
		window.draw(ctext);
		window.draw(esc);
		if (notc) window.draw(leader);
		window.display();
	}

}
