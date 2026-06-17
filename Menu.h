#include <SFML/Graphics.hpp>
using namespace sf;
using namespace std;

class Menu
{
protected:
	float menu_X;
	float menu_Y;
	int FontSize, step, selected, MaxCur;
	Font font;
	Text* mainMenu;

	Color menuColor = Color(255, 255, 255, 255);
	Color menuChosen = Color(255, 0, 0, 255);

	void SetInitText(Text& text, String str, float xpos, float ypos);

	RenderWindow& win;

public:
	Menu(RenderWindow& window, float menu_x, float menu_y, String name[], int FontSize = 60, int step = 80);
	Menu() : menu_X(0), menu_Y(0), FontSize(0), step(0), selected(0), MaxCur(0), font(), mainMenu(nullptr), win(*(new RenderWindow)) {};
	~Menu() {
		delete[] mainMenu;
	}



	void Draw();
	void SetColorMenu(Color menColor, Color chosenColor);
	void MoveUp();
	void MoveDown();
	void Alingment();
	int GetSelect() { return selected; }
};
class DeathMenu : public Menu
{
public:
	Text* deathmenu;
	int MaxCur2, step, FontSize;
	RenderWindow& win;
	float menu_X, menu_Y;
public:

	DeathMenu(RenderWindow& window, float menu_x, float menu_y, String name[], int FontSize = 60, int step = 80);
	~DeathMenu() {
		delete[] deathmenu;
	}
	void SetInitText(Text& text, String str, float xpos, float ypos);
	void Draw();
	void MoveUp();
	void MoveDown();
};

