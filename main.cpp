#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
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
constexpr int walkFrameSize = 48;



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
		sprite.setTextureRect(IntRect(walkFrameSize, 0, walkFrameSize, walkFrameSize));
		sprite.setOrigin(w / 2, h / 2);
	}

	void MoveBack()
	{
		x = (PLAYER_START_COLUMN + 0.5f) * TILE_SIZE - w / 2;
		y = (PLAYER_START_ROW + 0.5f) * TILE_SIZE - h / 2;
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

        const float moveX = dx * time;
        const float moveY = dy * time;
        const int steps = std::max(1, static_cast<int>(
            std::ceil(std::max(std::abs(moveX), std::abs(moveY)) / 4.f)));
        for (int step = 0; step < steps && Life && reseted; ++step) {
            const float nextX = x + moveX / steps;
            const float nextY = y + moveY / steps;
            if (!touchesTile(hitboxAt(nextX, nextY), '0')) {
                x = nextX;
                y = nextY;
            }
            const auto hitbox = hitboxAt(x, y);
            if (touchesTile(hitbox, 'b')) {
                Life = false;
            } else if (touchesTile(hitbox, 'e')) {
                ++level;
                reseted = false;
            }
        }

        speed = 0;
        sprite.setPosition(x + w / 2, y + h / 2);
        if (Life) GetPlayerCoodinateView(x, y);
    }

private:
    FloatRect hitboxAt(float left, float top) const
    {
        constexpr float size = 20.f;
        return FloatRect(left + (w - size) / 2, top + (h - size) / 2, size, size);
    }

public:
	float GetPlayerCordX()
	{
		return this->x;
	}
	float GetPlayerCordY()
	{
		return this->y;
	}
};

void DrawMap(Sprite& tileSprite, RenderWindow& window, bool showMines)
{
    for (int row = 0; row < HEIGHT_MAP; ++row) {
        for (int column = 0; column < WIDTH_MAP; ++column) {
            int textureColumn = 0;
            switch (TileMap[row][column]) {
                case '0': textureColumn = 2; break;
                case 'b': textureColumn = showMines ? 1 : 0; break;
                case 'e': textureColumn = 3; break;
            }
            tileSprite.setTextureRect(IntRect(textureColumn * TILE_SIZE, 0, TILE_SIZE, TILE_SIZE));
            tileSprite.setPosition(column * TILE_SIZE, row * TILE_SIZE);
            window.draw(tileSprite);
        }
    }
}

bool StartGame(RenderWindow& window)
{
    Menu mymenu(window, 250, Width / 2, { L"Рестарт игры", L"Выход в меню" },
        50, 500, Menu::Layout::Horizontal);
    Menu pausemenu(window, 100, Width / 2, { L"Продолжить игру", L"Выход в меню" },
        50, 700, Menu::Layout::Horizontal);
	bool printed = false;
	NamePlayer = trimPlayerName(NamePlayer.toWideString());
	if (NamePlayer.isEmpty()) NamePlayer = L"Гость";
	vector<LeaderboardEntry> leaderboard;
	leaderboard = loadLeaderboard(leaderboardFile);



	window.clear();
	RandomMapGenerate(1);

	// счетчик времени для анимации 
	Clock clock;

	// все для текста на экране
	Font font;
	font.loadFromFile("assets/pixcyr2.ttf");
	Text text("", font, 20), deat("", font, 50), spravka("", font, 20), sprav("", font, 20);
	spravka.setString(L"Для справки по управлению нажмите TAB");
    for (Text* hint : { &spravka, &sprav }) { hint->setOutlineColor(Color(44, 36, 27)); hint->setOutlineThickness(2.f); }
	
	sprav.setString(L"W / Стрелка вверх - идти вверх \nA / стрелка влево - идти влево \nS / стрелка вниз - идти вниз \nD / стрелка вправо - идти вправо \nEscape - меню паузы");
	text.setFillColor(Color(255, 255, 255, 255)); text.setOutlineColor(Color(44, 36, 27)); text.setOutlineThickness(2.f);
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
	Time activeTime = Time::Zero;
	Time levelStartedAt = Time::Zero;

	Player p("catcharfull2.png", 0, 0, walkFrameSize, walkFrameSize);
	p.MoveBack();
	view.reset(FloatRect(p.GetPlayerCordX() / Height, p.GetPlayerCordY() / Width + 20, Height, Width));
	view.zoom(0.99f);

	const Time bombDelay = seconds(3);


	bool ShowSpravka = false;

	bool ispaused = false;


    while (window.isOpen())
    {
        const Time frameTime = clock.restart();
        const float deltaTime = std::min(frameTime.asSeconds(), 0.05f) * 1250.f;
        if (p.Life && !ispaused) activeTime += frameTime;

        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
                return false;
            }
            const bool keyReleased = event.type == Event::KeyReleased;
            if (!p.Life || ispaused) {
                Menu& activeMenu = p.Life ? pausemenu : mymenu;
                if (keyReleased && event.key.code == Keyboard::Left) activeMenu.MoveUp();
                if (keyReleased && event.key.code == Keyboard::Right) activeMenu.MoveDown();
                if (activeMenu.HandleMouse(event, window.getDefaultView())
                    || (keyReleased && event.key.code == Keyboard::Space)) {
                    if (!p.Life) return activeMenu.GetSelect() == 0;
                    if (activeMenu.GetSelect() == 1) return false;
                    ispaused = false;
                } else if (p.Life && keyReleased && event.key.code == Keyboard::Escape) {
                    ispaused = false;
                }
            } else if (keyReleased) {
                if (event.key.code == Keyboard::Escape) ispaused = true;
                if (event.key.code == Keyboard::Tab) ShowSpravka = !ShowSpravka;
                if (event.key.code == Keyboard::F6) return true;
            }
        }

        if (p.Life && !ispaused && !p.reseted) {
            p.MoveBack();
            RandomMapGenerate(p.level);
            p.reseted = true;
            levelStartedAt = activeTime;
            p.canMove = false;
        }
        const bool bombsHidden = activeTime - levelStartedAt >= bombDelay;
        if (p.Life && !ispaused && bombsHidden) p.canMove = true;

        if (p.Life && p.canMove && !ispaused) {
            int walkRow = -1;
            if (Keyboard::isKeyPressed(Keyboard::Down) || Keyboard::isKeyPressed(Keyboard::S)) {
                p.dir = 2;
                walkRow = 0;
            } else if (Keyboard::isKeyPressed(Keyboard::Up) || Keyboard::isKeyPressed(Keyboard::W)) {
                p.dir = 3;
                walkRow = 3;
            } else if (Keyboard::isKeyPressed(Keyboard::Right) || Keyboard::isKeyPressed(Keyboard::D)) {
                p.dir = 0;
                walkRow = 2;
            } else if (Keyboard::isKeyPressed(Keyboard::Left) || Keyboard::isKeyPressed(Keyboard::A)) {
                p.dir = 1;
                walkRow = 1;
            }
            if (walkRow >= 0) {
                p.speed = 0.1f;
                CurrentFrame = std::fmod(CurrentFrame + 0.005f * deltaTime, 3.f);
                p.sprite.setTextureRect(IntRect(static_cast<int>(CurrentFrame) * walkFrameSize,
                    walkRow * walkFrameSize, walkFrameSize, walkFrameSize));
            }
        }

        if (p.Life && !ispaused) p.update(deltaTime);

        const int gameSeconds = static_cast<int>(activeTime.asSeconds());
        if (!p.Life && !printed) {
            leaderboard.emplace_back(NamePlayer, p.level, gameSeconds);

            keepBestRecords(leaderboard);
			saveLeaderboard(leaderboard, leaderboardFile);
			printed = true;
		}

        window.clear();
        window.setView(view);
        DrawMap(s_map, window, !p.Life || !bombsHidden);

        std::wostringstream hud;
        hud << L"Ваш текущий уровень: " << p.level
            << L"\nВремя игры: " << gameSeconds
            << L"\nИмя: " << NamePlayer.toWideString();
        text.setString(hud.str());
        text.setPosition(view.getCenter().x - Height / 2 + 10, view.getCenter().y + Width / 3 + 40);
        spravka.setPosition(view.getCenter().x - Height / 2 + 10, view.getCenter().y + Width / 3 - 600);
        sprav.setPosition(view.getCenter().x - Height / 2 + 10, view.getCenter().y + Width / 3 - 550);

        window.draw(spravka);
        if (ShowSpravka) window.draw(sprav);
        window.draw(p.sprite);
        window.draw(text);

        if (ispaused || !p.Life) {
            window.setView(window.getDefaultView());
            Text prompt(L"Выберите мышью или нажмите Space", font, 30);
            prompt.setOrigin(prompt.getLocalBounds().width / 2, prompt.getLocalBounds().height / 2);
            prompt.setPosition(Height / 2, Width / 2 - 150);
            window.draw(prompt);
            if (!p.Life) window.draw(deat);
            (p.Life ? pausemenu : mymenu).Draw();
        }
        window.display();
    }
    return false;
}

void GameRunning(RenderWindow& window)
{
    while (window.isOpen() && StartGame(window)) {}
    if (window.isOpen()) window.setView(window.getDefaultView());
}

int main()
{

	RenderWindow window(VideoMode(Height, Width), L"Помогите");

	RectangleShape phon(Vector2f(Height, Width));
	Texture t;
	Font font;
	font.loadFromFile("assets/pixcyr2.ttf");
	Text text("", font, 30);
	text.setOutlineColor(Color(42, 36, 27));
	text.setOutlineThickness(2.f);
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

void MainMenu(RenderWindow& window) {
	window.clear();
	RectangleShape Background(Vector2f(Height, Width));
	Texture Back;
	Back.loadFromFile("assets/Background.png");
	Background.setTexture(&Back);
	Background.setPosition(0, 0);
    Texture buttonTexture;
    buttonTexture.loadFromFile("assets/ClickedGold.png");


	Clock blinkClock;
	Texture portraitTexture;
	Sprite capybaraPortrait;
	portraitTexture.loadFromFile("assets/face3.png");
	capybaraPortrait.setTexture(portraitTexture);
	capybaraPortrait.setScale(3.5, 3.5);
	capybaraPortrait.setPosition(Height - 650, 250);

    Menu mymenu(window, Height / 5, 200, { L"Старт", L"Игрок", L"Рекорды", L"Справка", L"Выход" }, 54, 100);
	mymenu.SetColorMenu(Color::White, Color(255, 205, 127));
    mymenu.Alingment();
    std::vector<Sprite> buttons;
    for (int i = 0; i < mymenu.GetCount(); ++i) {
        Sprite button(buttonTexture);
        button.setOrigin(24, 8);
        button.setScale(6, 6);
        button.setPosition(Height / 5, 235 + 100 * i);
        const auto bounds = button.getGlobalBounds();
        if (bounds.width > 0 && bounds.height > 0) mymenu.SetHitArea(i, bounds);
        buttons.push_back(button);
    }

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
	rectangle.setFillColor(Color(119, 65, 44));
	rectangle2.setFillColor(Color(63, 37, 30));
	rectangle.setScale(22, 6);
	rectangle2.setScale(22, 6);
	rectangle.setPosition(Height / 4 - 175, 60);
	rectangle2.setPosition(Height / 4 - 170, 65);


    while (window.isOpen()) {
        constexpr int portraitFrameSize = 144;
        const float blinkTime = std::fmod(blinkClock.getElapsedTime().asSeconds(), 3.5f);
        const int frame = blinkTime < 3.30f ? 0 : (blinkTime < 3.42f ? 1 : 2);
        capybaraPortrait.setTextureRect(IntRect(frame * portraitFrameSize, 0, portraitFrameSize, portraitFrameSize));

		Event event;
		while (window.pollEvent(event)) {
			if (event.type == Event::Closed) { window.close(); return; }
            const bool keyReleased = event.type == Event::KeyReleased;
            if (keyReleased) {
                if (event.key.code == Keyboard::Up || event.key.code == Keyboard::W) mymenu.MoveUp();
                if (event.key.code == Keyboard::Down || event.key.code == Keyboard::S) mymenu.MoveDown();
            }
            if (mymenu.HandleMouse(event, window.getDefaultView())
                || (keyReleased && event.key.code == Keyboard::Return)) {
                switch (mymenu.GetSelect()) {
                case 0: GameRunning(window); break;
                case 1: Change(window); break;
                case 2: Records(window); break;
                case 3: Info(window); break;
                case 4: window.close(); break;
                }
                if (!window.isOpen()) return;
            }
        }

		window.clear();

		window.draw(Background);
		window.draw(rectangle2);
		window.draw(rectangle);
        for (const auto& button : buttons) window.draw(button);
		window.draw(capybaraPortrait);
		mymenu.Draw();
		window.draw(sign);
		window.draw(NameOfGameU);
		window.draw(NameOfGame);
		window.display();

	}
}

void Info(RenderWindow& window)
{
    Font font;
    font.loadFromFile("assets/pixcyr2.ttf");
    Texture paper;
    paper.loadFromFile("assets/paper.png");
    RectangleShape background(Vector2f(Height, Width));
    background.setTexture(&paper);

    Text controlsTitle(L"Управление", font, 40);
    Text rulesTitle(L"Правила", font, 40);
    Text controls(L"WASD или стрелки — движение\n"
                  L"Esc — пауза\n"
                  L"Tab — подсказка в игре", font, 26);
    Text rules(L"Запомни мины за 3 секунды.\n"
               L"Когда они скроются, найди\n"
               L"выход и не наступи на мину.", font, 26);
    Text back(L"Esc — назад", font, 22);
    for (Text* text : { &controlsTitle, &rulesTitle, &controls, &rules, &back }) {
        text->setFillColor(Color(57, 38, 25));
    }
    controlsTitle.setPosition(120, 155);
    rulesTitle.setPosition(700, 155);
    controls.setPosition(120, 245);
    rules.setPosition(700, 245);
    back.setPosition(120, 605);

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) { window.close(); return; }
            if (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape) return;
        }
        window.clear();
        window.draw(background);
        window.draw(controlsTitle);
        window.draw(rulesTitle);
        window.draw(controls);
        window.draw(rules);
        window.draw(back);
        window.display();
    }
}

void Change(RenderWindow& window) {
	String enteredName = NamePlayer;
	Font font;
	font.loadFromFile("assets/pixcyr2.ttf");
	Text text("", font, 60);
	text.setFillColor(Color(255, 255, 255, 255)); text.setOutlineColor(Color(44, 36, 27)); text.setOutlineThickness(2.f);
	text.setStyle(Text::Regular);

	RectangleShape backchange(Vector2f(Height, Width));
	Texture BackGround;
	BackGround.loadFromFile("assets/changeback.png");
	backchange.setTexture(&BackGround);


	RectangleShape error(Vector2f(550, 50));
	Text text2("", font, 20), esc("", font, 20);
	error.setPosition(Height / 2, Width / 2 + 150);
	text2.setPosition(error.getPosition().x, error.getPosition().y - 5);
	text2.setString(L"Вы превысили количество символов в нике(10)");
	text2.setOrigin(text2.getLocalBounds().width / 2, text2.getLocalBounds().height / 2);
	error.setOrigin(error.getSize().x / 2, error.getSize().y / 2);
	text2.setFillColor(Color::Red);
	while (window.isOpen()) {
        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed) {
                window.close();
                return;
            }
            if (e.type == Event::KeyPressed && e.key.code == Keyboard::Escape) return;
            if (e.type == Event::KeyReleased && e.key.code == Keyboard::Return) {
                NamePlayer = enteredName;
                return;
            }
            if (e.type != Event::TextEntered) continue;

            const Uint32 character = e.text.unicode;
            if (character == 8) {
                if (!enteredName.isEmpty()) enteredName.erase(enteredName.getSize() - 1);
            } else if ((character >= 32 && character < 127)
                || (character >= 1040 && character <= 1103) || character == 1025 || character == 1105) {
                if (enteredName.getSize() < 10) enteredName += character;
            }
        }

        esc.setString(L"Enter — сохранить имя, Escape — назад");
		esc.setOrigin(esc.getLocalBounds().width / 2, esc.getLocalBounds().height / 2);
		esc.setPosition(Height / 2, Width - 20);
		esc.setFillColor(Color::White);
		wstringstream Name;
		Name << enteredName.toWideString();
		text.setString(L"Ваше имя будет:\n  " + Name.str());
		text.setOrigin(text.getLocalBounds().width / 2, text.getLocalBounds().height / 2);
		text.setPosition(Height / 2, Width / 2 + 50);
		window.clear();
		window.draw(backchange);
		window.draw(text);
		window.draw(esc);
		if (enteredName.getSize() >= 10) { window.draw(error); window.draw(text2); }
		window.display();
	}
}

void Records(RenderWindow& window)
{
    const Color ink(57, 38, 25);
    const Color cream(255, 241, 209);
    Font font;
    font.loadFromFile("assets/pixcyr2.ttf");
    Texture panelTexture, skyTexture;
    panelTexture.loadFromFile("assets/leaderboard.png");
    skyTexture.loadFromFile("assets/backleader.png");
    RectangleShape board(Vector2f(800, 632)), background(Vector2f(Height, Width));
    board.setTexture(&panelTexture);
    board.setPosition(240, 22);
    background.setTexture(&skyTexture);
    auto records = loadLeaderboard(leaderboardFile);

    Text title(L"Рекорды", font, 40);
    const auto titleBounds = title.getLocalBounds();
    title.setOrigin(titleBounds.left + titleBounds.width / 2, titleBounds.top + titleBounds.height / 2);
    title.setPosition(Height / 2, 120);
    title.setFillColor(cream);

    Text nameHeader(L"Игрок", font, 26), levelHeader(L"Уровень", font, 26), timeHeader(L"Время", font, 26);
    Text nameRow("", font, 26), levelRow("", font, 26), timeRow("", font, 26);
    for (Text* text : { &nameHeader, &levelHeader, &timeHeader, &nameRow, &levelRow, &timeRow }) {
        text->setFillColor(ink);
    }
    nameHeader.setPosition(310, 198);
    levelHeader.setPosition(695, 198);
    timeHeader.setPosition(866, 198);
    Text empty(L"Пока нет рекордов", font, 26);
    empty.setFillColor(ink);
    empty.setPosition(310, 246);

    Text footer(L"Esc — назад    P — сохранить для печати    C — очистить", font, 20);
    const auto footerBounds = footer.getLocalBounds();
    footer.setOrigin(footerBounds.left + footerBounds.width / 2, 0);
    footer.setPosition(Height / 2, 677);
    footer.setFillColor(cream);
    footer.setOutlineColor(ink);
    footer.setOutlineThickness(2.f);

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) { window.close(); return; }
            if (event.type != Event::KeyPressed) continue;
            if (event.key.code == Keyboard::Escape) return;
            if (event.key.code == Keyboard::P && saveLeaderboard2(records, "LeaderboardToPrint.txt")) {
                footer.setString(L"Файл LeaderboardToPrint.txt готов. Esc — назад");
                const auto bounds = footer.getLocalBounds();
                footer.setOrigin(bounds.left + bounds.width / 2, 0);
            }
            if (event.key.code == Keyboard::C && saveLeaderboard({}, leaderboardFile)) records.clear();
        }
        window.clear();
        window.draw(background);
        window.draw(board);
        window.draw(title);
        window.draw(nameHeader);
        window.draw(levelHeader);
        window.draw(timeHeader);
        if (records.empty()) window.draw(empty);
        for (std::size_t i = 0; i < records.size(); ++i) {
            const auto& entry = records[i];
            const float y = 246.f + 35.f * i;
            nameRow.setString(std::to_wstring(i + 1) + L". " + entry.name);
            levelRow.setString(std::to_wstring(entry.score1));
            timeRow.setString(std::to_wstring(entry.score2) + L" с");
            nameRow.setPosition(310, y);
            levelRow.setPosition(695, y);
            timeRow.setPosition(866, y);
            window.draw(nameRow);
            window.draw(levelRow);
            window.draw(timeRow);
        }
        window.draw(footer);
        window.display();
    }
}
