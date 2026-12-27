#include <SDL3/SDL.h>
#include <memory>
#include <cstdlib>
#include <algorithm>
#include <cmath>
#include <string>

#pragma comment(lib, "SDL3.lib")

struct MEM_SDL_GUARD_APP {
	MEM_SDL_GUARD_APP() = default;
	~MEM_SDL_GUARD_APP() { SDL_Quit(); }

	MEM_SDL_GUARD_APP(const MEM_SDL_GUARD_APP&) = delete;
	MEM_SDL_GUARD_APP& operator=(const MEM_SDL_GUARD_APP&) = delete;
};

enum class Direction : int 
{
	RIGHT = 1,
	LEFT = -1
};

enum class GameState : int
{
	PLAYING = 1,
	GAMEOVER = 0
};

constexpr int SCREEN_W = 800;
constexpr int SCREEN_H = 600;
 
constexpr float PADDLE_W = 15.0f;
constexpr float PADDLE_H = 100.0f;
constexpr float PADDLE_SPEED = 400.0f;

constexpr float BOT_SPEED = 250.0f;
constexpr float BOT_DEAD_ZONE = 10.0f;

constexpr float BALL_W = 15.0f;
constexpr float BALL_H = 15.0f;
constexpr float BALL_MAX_SPEED_Y = 350.0f;

constexpr float NET_SIZE = 20.0f;
constexpr float NET_STEP = 30.0f;

constexpr float FONT_SIZE_DEFAULT = 8.0f;
constexpr float FONT_SIZE_SCALE = 4.0f;

constexpr int WINNING_SCORE = 10;

static void UpdateMovement(SDL_FRect& paddle, SDL_Scancode keyup, SDL_Scancode keydown, float dt);
static void UpdateCollisions(SDL_FRect& paddle, SDL_FRect& ball, float& vx, float& vy, Direction direction);
static void UpdateBot(SDL_FRect& paddle, SDL_FRect& ball, float dt);

int main()
{
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "[ERROR] SDL_Init:");
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s", SDL_GetError());
		return EXIT_FAILURE;
	}
	MEM_SDL_GUARD_APP memSdlGuardApp;

	auto ptrWindow = std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)>(SDL_CreateWindow("Pong", SCREEN_W, SCREEN_H, 0), &SDL_DestroyWindow);
	
	if (ptrWindow == nullptr)
	{
		SDL_LogError(SDL_LOG_CATEGORY_VIDEO, "[ERROR] SDL_CreateWindow:");
		SDL_LogError(SDL_LOG_CATEGORY_VIDEO, "%s", SDL_GetError());
		return EXIT_FAILURE;
	}
	
	auto ptrRenderer = std::unique_ptr<SDL_Renderer, decltype(&SDL_DestroyRenderer)>(SDL_CreateRenderer(ptrWindow.get(), nullptr), &SDL_DestroyRenderer);

	if (ptrRenderer == nullptr)
	{
		SDL_LogError(SDL_LOG_CATEGORY_RENDER, "[ERROR] SDL_CreateRenderer:");
		SDL_LogError(SDL_LOG_CATEGORY_RENDER, "%s", SDL_GetError());
		return EXIT_FAILURE;
	}

	SDL_SetRenderVSync(ptrRenderer.get(), 1);

	bool shouldCloseWindow = false;
	SDL_Event events{};


	SDL_FRect player{ 30.f, SCREEN_H / 2 - PADDLE_H / 2, PADDLE_W, PADDLE_H };
	int playerScore = 0;
	SDL_FRect bot{ SCREEN_W - PADDLE_W - 30.0f, SCREEN_H / 2 - PADDLE_H / 2, PADDLE_W, PADDLE_H };
	int botScore = 0;

	SDL_FRect ball{ SCREEN_W / 2 - BALL_W / 2, SCREEN_H / 2 - BALL_H / 2, BALL_W, BALL_H };
	float velocityX = 300.0f;
	float velocityY = 200.0f;

	float deltaTime = 0;

	std::string textWinner;
	GameState state = GameState::PLAYING;

	while (!shouldCloseWindow)
	{
		Uint64 ticks = SDL_GetTicksNS();
		bool win = false;
 
		while (SDL_PollEvent(&events))
		{
			switch (events.type)
			{
			case SDL_EVENT_QUIT:
				shouldCloseWindow = true;
				break;
			case SDL_EVENT_KEY_DOWN:
				if (state == GameState::GAMEOVER && events.key.scancode == SDL_SCANCODE_RETURN)
				{
					botScore = 0;
					playerScore = 0;
					velocityY = 200.0f;
					state = GameState::PLAYING;

					player = SDL_FRect{ 30.f, SCREEN_H / 2 - PADDLE_H / 2, PADDLE_W, PADDLE_H };
					bot = SDL_FRect{ SCREEN_W - PADDLE_W - 30.0f, SCREEN_H / 2 - PADDLE_H / 2, PADDLE_W, PADDLE_H };
					ball = SDL_FRect{ SCREEN_W / 2 - BALL_W / 2, SCREEN_H / 2 - BALL_H / 2, BALL_W, BALL_H };
				}
				break;
			}
		}
		
		if (state == GameState::PLAYING)
		{
			// Update 
			UpdateMovement(player, SDL_SCANCODE_UP, SDL_SCANCODE_DOWN, deltaTime);
			//UpdateMovement(bot, SDL_SCANCODE_W, SDL_SCANCODE_S, deltaTime);
			UpdateBot(bot, ball, deltaTime);

			// Move ball 
			ball.x = ball.x + velocityX * deltaTime;
			ball.y = ball.y + velocityY * deltaTime;

			// Check ball border 
			//velocityX = (ball.x + ball.w > SCREEN_W) ? -std::abs(velocityX) : (ball.x < 0) ? std::abs(velocityX) : velocityX;
			velocityY = (ball.y + ball.h > SCREEN_H) ? -std::abs(velocityY) : (ball.y < 0) ? std::abs(velocityY) : velocityY;

			// Clamp ball value 
			//ball.x = std::clamp<float>(ball.x, 0, SCREEN_W-ball.w);
			ball.y = std::clamp<float>(ball.y, 0, SCREEN_H - ball.h);

			// Check Collision 
			UpdateCollisions(player, ball, velocityX, velocityY, Direction::RIGHT);
			UpdateCollisions(bot, ball, velocityX, velocityY, Direction::LEFT);

			// Check if one player win 
			if (ball.x + ball.w < 0)
			{
				botScore++;
				win = true;
			}
			if (ball.x > SCREEN_W)
			{
				playerScore++;
				win = true;
			}

			if (win)
			{
				ball.x = SCREEN_W / 2 - BALL_W / 2;
				ball.y = SCREEN_H / 2 - BALL_H / 2;
				velocityY = 200.0f;

				if (playerScore == WINNING_SCORE || botScore == WINNING_SCORE)
				{
					state = GameState::GAMEOVER;
					textWinner = (playerScore == WINNING_SCORE) ? "!!! YOU WIN !!!" : "!!! YOU LOSE !!!";
				}
					 
			}
		}
		 

		// Rendering 

		SDL_SetRenderDrawColorFloat(ptrRenderer.get(), 0.0f, 0.0f, 0.0f, 1.0F);
		SDL_RenderClear(ptrRenderer.get());

		SDL_SetRenderDrawColorFloat(ptrRenderer.get(), 0.7f, 0.7f, 0.7f, 1.0f);

		for (auto i = 0; i < SCREEN_H / NET_STEP; i++)
		{
			SDL_FRect rect{ SCREEN_W / 2.0f - NET_SIZE / 2.0f, i * NET_STEP, NET_SIZE, NET_SIZE };
			SDL_RenderFillRect(ptrRenderer.get(), &rect);
		}

		SDL_SetRenderDrawColorFloat(ptrRenderer.get(), 1.0f, 1.0f, 1.0f, 1.0f);
		SDL_RenderFillRect(ptrRenderer.get(), &player);
		SDL_RenderFillRect(ptrRenderer.get(), &bot);
		SDL_RenderFillRect(ptrRenderer.get(), &ball);

		SDL_SetRenderScale(ptrRenderer.get(), FONT_SIZE_SCALE, FONT_SIZE_SCALE);
		SDL_RenderDebugTextFormat(ptrRenderer.get(), ((SCREEN_W / FONT_SIZE_SCALE) - FONT_SIZE_DEFAULT) * 0.25f, 1, "%d", playerScore);
		SDL_RenderDebugTextFormat(ptrRenderer.get(), ((SCREEN_W / FONT_SIZE_SCALE) - FONT_SIZE_DEFAULT) * 0.75f, 1, "%d", botScore);
 
		if (state == GameState::GAMEOVER)
		{
			const std::string textGameOver = "Game Over";
			const std::string textPressEnter = "Press ENTER to restart";
			 
 
			SDL_RenderDebugTextFormat(ptrRenderer.get(), (SCREEN_W / FONT_SIZE_SCALE - FONT_SIZE_DEFAULT) / 2.0f - (textGameOver.size() - 1) * FONT_SIZE_SCALE, (SCREEN_H / FONT_SIZE_SCALE - FONT_SIZE_DEFAULT) / 2.0f, textGameOver.data());
			SDL_RenderDebugTextFormat(ptrRenderer.get(), (SCREEN_W / FONT_SIZE_SCALE - FONT_SIZE_DEFAULT) / 2.0f - (textPressEnter.size() - 1) * FONT_SIZE_SCALE, (SCREEN_H / FONT_SIZE_SCALE - FONT_SIZE_DEFAULT) / 2.0f + 10, textPressEnter.data());
			SDL_RenderDebugTextFormat(ptrRenderer.get(), (SCREEN_W / FONT_SIZE_SCALE - FONT_SIZE_DEFAULT) / 2.0f - (textWinner.size() - 1) * FONT_SIZE_SCALE, 20, textWinner.data());
		 
		}
		SDL_SetRenderScale(ptrRenderer.get(), 1.0f, 1.0f);
		SDL_RenderPresent(ptrRenderer.get());
	 
		deltaTime = (SDL_GetTicksNS() - ticks) / 1e9f;
		deltaTime = std::min(0.05f, deltaTime);
 	}

 

	return EXIT_SUCCESS;
}

static void UpdateMovement(SDL_FRect& paddle, SDL_Scancode keyup, SDL_Scancode keydown, float dt)
{
	// Get Keyboard scancode key are pressed 
	const bool* keyboard = SDL_GetKeyboardState(nullptr);
	
	// Move paddle 
	if (keyboard[keyup])
		paddle.y = std::clamp<float>(paddle.y - PADDLE_SPEED * dt, 0, SCREEN_H);
	if (keyboard[keydown])
		paddle.y = std::clamp<float>(paddle.y + PADDLE_SPEED * dt, 0, SCREEN_H - PADDLE_H);
}

static void UpdateCollisions(SDL_FRect& paddle, SDL_FRect& ball, float& vx, float& vy, Direction direction)
{
	if (direction == Direction::RIGHT)
	{
		if (vx < 0 && SDL_HasRectIntersectionFloat(&ball, &paddle))
		{
			vx = -vx;
			ball.x = paddle.x + paddle.w;

			float centerPlayerY = paddle.y + (paddle.h / 2.0f);
			float centerBallY = ball.y + (ball.h / 2.0f);
			float delta = centerBallY - centerPlayerY;
			float hitOffset = delta / ((paddle.h / 2.0f) + (ball.h / 2.0f));

			vy = BALL_MAX_SPEED_Y * hitOffset;
		}
	}
	
	if (direction == Direction::LEFT)
	{
		if (vx > 0 && SDL_HasRectIntersectionFloat(&ball, &paddle))
		{
			vx = -vx;
			ball.x = paddle.x - ball.w;

			float centerPlayerY = paddle.y + (paddle.h / 2.0f);
			float centerBallY = ball.y + (ball.h / 2.0f);
			float delta = centerBallY - centerPlayerY;
			float angle = delta / ((paddle.h / 2.0f) + (ball.h / 2.0f));

			vy = BALL_MAX_SPEED_Y * angle;
		}
	}
}

static void UpdateBot(SDL_FRect& paddle, SDL_FRect& ball, float dt)
{
	float centerBotY = paddle.y + (paddle.h / 2.0f);
	float centerBallY = ball.y + (ball.h / 2.0f);
	float delta = centerBallY - centerBotY;

	if (delta > BOT_DEAD_ZONE)
		paddle.y = paddle.y + BOT_SPEED * dt;
	
	if(delta < -BOT_DEAD_ZONE)
		paddle.y = paddle.y - BOT_SPEED * dt;
	
	paddle.y = std::clamp<float>(paddle.y, 0, SCREEN_H-PADDLE_H);
}
