#include "Menu.h"


void Menu::SetInitText(Text& text, String str, float xpos, float ypos)
{
	text.setFont(font);
	text.setFillColor(menuColor);
	text.setString(str);
	text.setCharacterSize(FontSize);
	text.setPosition(xpos, ypos);
}

Menu::Menu(RenderWindow& window, float menu_x, float menu_y, String name[], int FontSize, int step)
	:win(window), menu_X(menu_x), menu_Y(menu_y), FontSize(FontSize), step(step), mainMenu(0) {
	font.loadFromFile("assets/pixcyr2.ttf");
	MaxCur = name->getSize();
	mainMenu = new Text[MaxCur];

	for (int i = 0, ypos = menu_y; i < MaxCur; i++, ypos += step) {
		SetInitText(mainMenu[i], name[i], menu_x, ypos);
	}
	selected = 0;
	mainMenu[selected].setFillColor(Color::White);

}

void Menu::MoveUp()
{
	selected--;
	if (selected >= 0) {
		mainMenu[selected].setFillColor(menuChosen);
		mainMenu[selected + 1].setFillColor(menuColor);
	}
	else {
		mainMenu[0].setFillColor(menuColor);
		selected = MaxCur - 1;
		mainMenu[selected].setFillColor(menuChosen);
	}
}

void Menu::MoveDown() {
	selected++;
	if (selected < MaxCur) {
		mainMenu[selected - 1].setFillColor(menuColor);
		mainMenu[selected].setFillColor(menuChosen);
	}
	else {
		mainMenu[MaxCur - 1].setFillColor(menuColor);
		selected = 0;
		mainMenu[selected].setFillColor(menuChosen);
	}
}
void Menu::Alingment() {
	float nullx = 0;
	for (int i = 0; i < MaxCur; i++) {
		nullx = mainMenu[i].getLocalBounds().width / 2;

		mainMenu[i].setPosition(mainMenu[i].getPosition().x - nullx, mainMenu[i].getPosition().y);
	}
}

void Menu::Draw() {
	for (int i = 0; i < MaxCur; i++) {
		win.draw(mainMenu[i]);
	}
}

void Menu::SetColorMenu(Color menColor, Color chosenColor) {
	menuColor = menColor;
	menuChosen = chosenColor;

	for (int i = 0; i < MaxCur; i++) {
		mainMenu[i].setFillColor(menuColor);
	}
	mainMenu[selected].setFillColor(menuChosen);
}

DeathMenu::DeathMenu(RenderWindow& window, float menu_x, float menu_y, String name[], int FontSize, int step)
	:win(window), menu_X(menu_x), menu_Y(menu_y), FontSize(FontSize), step(step), deathmenu(nullptr) {
	font.loadFromFile("assets/pixcyr2.ttf");
	MaxCur2 = name->getSize();
	deathmenu = new Text[MaxCur2];

	for (int i = 0, xpos = menu_x; i < 2; i++, xpos += step) {
		SetInitText(deathmenu[i], name[i], xpos, menu_y);
	}
	selected = 0;
	deathmenu[selected].setFillColor(Color::White);
}

void DeathMenu::SetInitText(Text& text, String str, float xpos, float ypos)
{
	text.setFont(font);
	text.setFillColor(menuColor);
	text.setString(str);
	text.setCharacterSize(FontSize);
	text.setPosition(xpos, ypos);
}

void DeathMenu::Draw() {
	for (int i = 0; i < MaxCur2; i++) {
		win.draw(deathmenu[i]);
	}
}

void DeathMenu::MoveUp()
{
	selected--;
	if (selected >= 0) {
		deathmenu[selected].setFillColor(menuChosen);
		deathmenu[selected + 1].setFillColor(menuColor);
	}
	else {
		deathmenu[0].setFillColor(menuColor);
		selected = 2 - 1;
		deathmenu[selected].setFillColor(menuChosen);
	}
}

void DeathMenu::MoveDown() {
	selected++;
	if (selected < 2) {
		deathmenu[selected - 1].setFillColor(menuColor);
		deathmenu[selected].setFillColor(menuChosen);
	}
	else {
		deathmenu[2 - 1].setFillColor(menuColor);
		selected = 0;
		deathmenu[selected].setFillColor(menuChosen);
	}
}