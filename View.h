#include <SFML/Graphics.hpp>
using namespace sf;
const int Height = 1280, Width = 720;

View view;

View GetPlayerCoodinateView(float x, float y)
{
	
	float TempX = x, TempY = y;
	if (x < Height / 2) TempX = Height / 2;
	if (y < Width / 2) TempY = Width / 2;
	if (y > Width - 340) TempY = Width - 340;
	if (x > Height - 640) TempX = Height - 640;
	view.setCenter(TempX, TempY);
	return view;
}


