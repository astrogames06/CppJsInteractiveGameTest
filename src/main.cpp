#include <raylib.h>
#include <raymath.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include <cstdlib>

#define RAYGUI_IMPLEMENTATION
#include <raygui.h>

#define PLATFORM_WEB
#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>
	#include <emscripten/val.h>
	#include <emscripten/bind.h>
#endif


const int WIDTH = 850;
const int HEIGHT = 450;

Vector2 pos = {0, 0};
Color color = RED;
std::vector<Vector2> moves;

void add_move(int x, int y)
{
	moves.push_back(Vector2{ (float)x, (float)y });
}
void change_color()
{
	unsigned char c = GetRandomValue(0, 255);
	unsigned char g = (unsigned char)(255-(int)c);
	color = {c, g, c, 255};
}
EMSCRIPTEN_BINDINGS(function_module)
{
	emscripten::function("AddMove", &add_move);
	emscripten::function("ChangeColor", &change_color);
}

void UpdateDrawFrame();

int main(void)
{
	InitWindow(WIDTH, HEIGHT, "raylib [core] example - basic window");

	#if defined(PLATFORM_WEB)
		//moves = emscripten::vecFromJSArray<std::string>(emscripten::val::global("moves"));

    	emscripten_set_main_loop(UpdateDrawFrame, 0, 1);
	#else
		SetTargetFPS(60);   // Set our game to run at 60 frames-per-second
		//--------------------------------------------------------------------------------------

		// Main game loop
		while (!WindowShouldClose())    // Detect window close button or ESC key
		{
			UpdateDrawFrame();
		}
	#endif

	CloseWindow();

	return 0;
}

void UpdateDrawFrame()
{
	BeginDrawing();
	
	ClearBackground(RAYWHITE);

	DrawRectangleV(pos, {50, 50}, color);

	if (moves.size() > 0 && &moves.back() != nullptr)
	{
		pos.x += moves.back().x;
		pos.y += moves.back().y;
	}

	if (GuiButton({200, 200, 100, 30}, "#32# PRESS ME NOW!"))
	{
		emscripten::val document = emscripten::val::global("document");

		// testing in one line!
		// Gets element with id 'made_cpp'
		// Then calls the classList function and adds the red_class class
		document.call<emscripten::val>
			("getElementById", std::string("set_me_red"))
			["style"].set("color", std::string("red"));
		document.call<emscripten::val>
			("getElementById", std::string("set_me_red"))
			.set("innerText", std::string("IM NOW RED!"));
	}

	EndDrawing();
}