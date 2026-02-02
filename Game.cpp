#include "Game.h"
#include "SDL3/SDL.h"
#include <cstdlib>
#include <ctime>
#include <cmath>

Ball::Ball(float p1, float p2, float v1, float v2) {
	pos.x = p1;
	pos.y = p2;
	vel.x = v1;
	vel.y = v2;
}

Ball::Ball() { }

Game::Game() {
	window = nullptr;
	renderer = nullptr;
	isRunning = true;
	width = 0;
	height = 0;
	ticksCount = 0;
}

bool Game::Initialize() {
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		SDL_Log("Unable to initialize SDL: %s", SDL_GetError());
		return false;
	}

	window = SDL_CreateWindow(
		"Test Game", 
		NULL,
		NULL, 
		SDL_WINDOW_FULLSCREEN
	);

	if (!window) {
		SDL_Log("Couldn't create window: %s", SDL_GetError());
		return false;
	}

	SDL_GetWindowSize(window, &width, &height);

	renderer = SDL_CreateRenderer(window, NULL);

	if (!renderer) {
		SDL_Log("Couldn't create renderer: %s", SDL_GetError());
		return false;
	}

	balls.emplace_back(
		width / 2, 
		height / 2, 
		0, 
		0
	);

	std::srand(std::time(0));
	paddle1Pos.x = thickness;
	paddle1Pos.y = height / 2 - paddleLength/2;
	paddle2Pos.x = width - 2*thickness;
	paddle2Pos.y = height / 2 - paddleLength / 2;


	return true;
}

void Game::Shutdown() {
	SDL_DestroyWindow(window);
	SDL_DestroyRenderer(renderer);
	SDL_Quit();
}

void Game::RunLoop() {
	while (isRunning) {
		ProcessInput();
		UpdateGame();
		GenerateOutput();
	}
}

void Game::ProcessInput() {
	SDL_Event event;
	const bool* state = SDL_GetKeyboardState(NULL);

	while (SDL_PollEvent(&event)) {
		switch (event.type) {
			case SDL_EVENT_QUIT:
				isRunning = false;
				break;
		}
		if (state[SDL_SCANCODE_ESCAPE])
			isRunning = false;
		// Begins with first ball
		if (state[SDL_SCANCODE_SPACE] && balls[0].vel.x == 0) {
			balls[0].vel.x = RandomizeStartingDirection() * GenerateRandomBallSpeed();
			balls[0].vel.y = RandomizeStartingDirection() * GenerateRandomBallSpeed();
		}
	}

	paddle1Dir = 0;
	if (state[SDL_SCANCODE_W])
		paddle1Dir -= 1;
	if (state[SDL_SCANCODE_S])
		paddle1Dir += 1;

	paddle2Dir = 0;
	if (state[SDL_SCANCODE_I])
		paddle2Dir -= 1;
	if (state[SDL_SCANCODE_K])
		paddle2Dir += 1;
}

void Game::GenerateOutput() {
	SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
	SDL_RenderClear(renderer);

	// draw game scene
	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	
	SDL_FRect topWall{ 0, 0, width, thickness };
	SDL_RenderFillRect(renderer, &topWall);

	SDL_FRect bottomWall{ 0, height-thickness, width, thickness };
	SDL_RenderFillRect(renderer, &bottomWall);

	// Draw all balls
	for (int i = 0; i < balls.size(); i++) {
		SDL_FRect singleBall{
		static_cast<int>(balls[i].pos.x - thickness / 2),
		static_cast<int>(balls[i].pos.y - thickness / 2),
		thickness,
		thickness
		};
		SDL_RenderFillRect(renderer, &singleBall);
	}

	
	SDL_FRect paddle1{
		static_cast<int>(paddle1Pos.x),
		static_cast<int>(paddle1Pos.y),
		thickness,
		static_cast<int>(paddleLength)
	};
	SDL_RenderFillRect(renderer, &paddle1);

	SDL_FRect paddle2{
		static_cast<int>(paddle2Pos.x),
		static_cast<int>(paddle2Pos.y),
		thickness,
		static_cast<int>(paddleLength)
	};
	SDL_RenderFillRect(renderer, &paddle2);

	SDL_RenderPresent(renderer);
}

void Game::UpdateGame() {
	Uint32 timeout = SDL_GetTicks() + 16;
	while (SDL_GetTicks() > timeout);

	float deltaTime = (SDL_GetTicks() - ticksCount) / 1000.0f;
	
	// Clamp max deltaTime
	if (deltaTime > 0.05f)
		deltaTime = 0.05f;
	
	ticksCount = SDL_GetTicks();

	// UPDATE GAME OBJECTS

	// Paddle 1
	if (paddle1Dir != 0) {
		paddle1Pos.y += paddle1Dir * 500.0f * deltaTime;
		if (paddle1Pos.y < thickness)
			paddle1Pos.y = thickness;
		else if (paddle1Pos.y > (height - paddleLength - thickness))
			paddle1Pos.y = (height - paddleLength - thickness);
	}

	// paddle 2
	if (paddle2Dir != 0) {
		paddle2Pos.y += paddle2Dir * 500.0f * deltaTime;
		if (paddle2Pos.y < thickness)
			paddle2Pos.y = thickness;
		else if (paddle2Pos.y > (height - paddleLength - thickness))
			paddle2Pos.y = (height - paddleLength - thickness);
	}

	for (int i = 0; i < balls.size(); i++) {
		// Moves ball
		balls[i].pos.x += balls[i].vel.x * deltaTime;
		balls[i].pos.y += balls[i].vel.y * deltaTime;

		// Collision with walls
		if (balls[i].pos.y < thickness && balls[i].vel.y < 0.0f)
			balls[i].vel.y *= -1;
		if (balls[i].pos.y > height - thickness && balls[i].vel.y > 0.0f)
			balls[i].vel.y *= -1;

		// Collision with paddle1
		if (balls[i].pos.x < paddle1Pos.x + thickness
			&& balls[i].pos.y > paddle1Pos.y
			&& balls[i].pos.y < paddle1Pos.y + paddleLength
			&& balls[i].vel.x < 0.0f) {
			balls[i].vel.x *= -1.25;
			balls[i].vel.y *= 1.25;
			/*balls.emplace_back(
				width / 2,
				height / 2,
				GenerateRandomBallSpeed(),
				GenerateRandomBallSpeed()
			);*/
		}

		// Collision with paddle2
		if (balls[i].pos.x > paddle2Pos.x
			&& balls[i].pos.y > paddle2Pos.y
			&& balls[i].pos.y < paddle2Pos.y + paddleLength
			&& balls[i].vel.x > 0.0f) {
			balls[i].vel.x *= -1.25;
			balls[i].vel.y *= 1.25;
			/*balls.emplace_back(
				width / 2,
				height / 2,
				-GenerateRandomBallSpeed(),
				GenerateRandomBallSpeed()
			);*/
		}

		// End game
		if (balls[i].pos.x < 0 || balls[i].pos.x > width)
			isRunning = false;
	}
}

float Game::GenerateRandomBallSpeed() {
	int randomSpeed = rand() % 200 + 300;
	return static_cast<float>(randomSpeed);
}

float Game::RandomizeStartingDirection() {
	return pow(-1.0f, static_cast<float>(rand()));
}