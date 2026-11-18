#include "Menu.h"


void Menu::SetInitText(Text& text, String str, float xpos, float ypos)
{
	text.setFont(font);
	text.setFillColor(menuColor);
	text.setString(str);
	text.setCharacterSize(FontSize);
	text.setPosition(xpos, ypos);
}

Menu::Menu(RenderWindow& window, float menu_x, float menu_y,
    std::initializer_list<String> labels, int fontSize, int step, Layout layout)
    : menu_X(menu_x), menu_Y(menu_y), FontSize(fontSize), step(step),
      selected(0), MaxCur(static_cast<int>(labels.size())), mainMenu(labels.size()), hitAreas(labels.size()), win(window)
{
    font.loadFromFile("assets/pixcyr2.ttf");
    int i = 0;
    for (const auto& label : labels) {
        const float offset = i * step;
        SetInitText(mainMenu[i], label,
            menu_x + (layout == Layout::Horizontal ? offset : 0),
            menu_y + (layout == Layout::Vertical ? offset : 0));
        ++i;
    }
    if (!mainMenu.empty()) mainMenu.front().setFillColor(menuChosen);
}
void Menu::Select(int index)
{
    mainMenu[selected].setFillColor(menuColor);
    selected = index;
    mainMenu[selected].setFillColor(menuChosen);
}

void Menu::MoveUp()
{
    if (MaxCur > 0) Select((selected + MaxCur - 1) % MaxCur);
}

void Menu::MoveDown()
{
    if (MaxCur > 0) Select((selected + 1) % MaxCur);
}

void Menu::SetHitArea(std::size_t index, FloatRect bounds)
{
    hitAreas.at(index) = bounds;
}

bool Menu::HandleMouse(const Event& event, const View& menuView)
{
    Vector2i pixel;
    bool activate = false;
    if (event.type == Event::MouseMoved) {
        pixel = { event.mouseMove.x, event.mouseMove.y };
    } else if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
        pixel = { event.mouseButton.x, event.mouseButton.y };
        activate = true;
    } else {
        return false;
    }

    const Vector2f point = win.mapPixelToCoords(pixel, menuView);
    for (int i = 0; i < MaxCur; ++i) {
        FloatRect bounds = mainMenu[i].getGlobalBounds();
        // Text-only menus get a little padding around each label.
        bounds.left -= 12.f;
        bounds.top -= 12.f;
        bounds.width += 24.f;
        bounds.height += 24.f;
        if (hitAreas[i].value_or(bounds).contains(point.x, point.y)) {
            Select(i);
            return activate;
        }
    }
    return false;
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
	if (!mainMenu.empty()) mainMenu[selected].setFillColor(menuChosen);
}
