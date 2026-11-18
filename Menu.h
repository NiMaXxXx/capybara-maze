#pragma once
#include <SFML/Graphics.hpp>
#include <initializer_list>
#include <optional>
#include <vector>
using namespace sf;
using namespace std;

class Menu
{
protected:
	float menu_X;
	float menu_Y;
	int FontSize, step, selected, MaxCur;
	Font font;
	std::vector<Text> mainMenu;
    std::vector<std::optional<FloatRect>> hitAreas;
    void Select(int index);

	Color menuColor = Color(255, 255, 255, 255);
	Color menuChosen = Color(255, 0, 0, 255);

	void SetInitText(Text& text, String str, float xpos, float ypos);

	RenderWindow& win;

public:
    enum class Layout { Vertical, Horizontal };

    Menu(RenderWindow& window, float menu_x, float menu_y,
        std::initializer_list<String> labels, int fontSize = 60, int step = 80,
        Layout layout = Layout::Vertical);

    void Draw();
    void SetHitArea(std::size_t index, FloatRect bounds);
    bool HandleMouse(const Event& event, const View& menuView);
	void SetColorMenu(Color menColor, Color chosenColor);
	void MoveUp();
	void MoveDown();
	void Alingment();
	int GetSelect() const { return selected; }
    int GetCount() const { return MaxCur; }
};
