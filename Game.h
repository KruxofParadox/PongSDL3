#pragma once
#include "SDL3/SDL.h"
#include <vector>

struct Vector2 {
	float x;
	float y;
};

struct Ball {
	Vector2 pos;
	Vector2 vel;

	Ball(float p1, float p2, float v1, float v2);
	Ball();
};

class Game {
public:
	Game();
	bool Initialize();
	void RunLoop();
	void Shutdown();
private:
	void ProcessInput();
	void UpdateGame();
	void GenerateOutput();
	float GenerateRandomBallSpeed();
	float RandomizeStartingDirection();

	SDL_Window* window;
	SDL_Renderer* renderer;
	bool isRunning;
	int width, height;
	const int thickness = 15;

	Vector2 paddle1Pos;
	int paddle1Dir;

	Vector2 paddle2Pos;
	int paddle2Dir;

	int paddleLength = 120;

	std::vector<Ball> balls;
	
	Uint32 ticksCount;
};

