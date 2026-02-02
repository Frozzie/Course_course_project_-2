
#include "Platform.h"
#include "Ball.h"
#include "GameSettings.h"
#include "Sprite.h"
#include <algorithm>
#include <iostream>
#include <assert.h>
#include <windows.h>

namespace ArkanoidGame
{
	// Resources path
	const std::string RESOURCES_PATH = "Resources/";
	const std::string TEXTURES_PATH = RESOURCES_PATH + "Textures/";
	const std::string FONTS_PATH = RESOURCES_PATH + "Fonts/";
	const std::string SOUNDS_PATH = RESOURCES_PATH + "Sounds/";

	// Game settings constants
	const float ACCELERATION = 10.f;
	const int MAX_APPLES = 80;
	const unsigned int SCREEN_WIDTH = 800;
	const unsigned int SCREEN_HEIGHT = 600;
	const float TIME_PER_FRAME = 1.f / 60.f; // 60 fps

	const unsigned int OG_BALL_SIZE = 20;
	unsigned int BALL_SIZE = 20;
	const unsigned int BALL_SPEED = 300;

	const unsigned int BUFF_SIZE = 36;
	const unsigned int BUFF_SPEED = 200;

	const unsigned int OG_PLATFORM_WIDTH = 60;
	unsigned int PLATFORM_WIDTH = 60;
	const unsigned int PLATFORM_HEIGHT = 20;
	const float PLATFORM_SPEED = 300.f;

	const unsigned int BOX_WIDTH = 60;
	const unsigned int BOX_HEIGHT = 30;

	const int MAX_RECORDS_TABLE_SIZE = 5;
	extern const char* PLAYER_NAME; // We need to define this constant in some CPP

	const std::string GAME_NAME = "ArkanoidGame";
}

namespace
{
	const std::string TEXTURE_ID = "platform";
}

namespace ArkanoidGame
{
	void Platform::Init()
	{
		assert(texture.loadFromFile(TEXTURES_PATH + TEXTURE_ID + ".png"));
		
		InitSprite(sprite, PLATFORM_WIDTH, PLATFORM_HEIGHT, texture);
		sprite.setPosition({ SCREEN_WIDTH / 2.0, SCREEN_HEIGHT - PLATFORM_HEIGHT / 2.f });
		printf ("Platform width = %d\n", PLATFORM_WIDTH);
		PLATFORM_WIDTH = OG_PLATFORM_WIDTH;
		BALL_SIZE = OG_BALL_SIZE;
	}

	void Platform::upd_size()
	{
		sf::Vector2f scale = sprite.getScale();
		scale.x += 0.2;
		scale.y += 0.05;
		sprite.setScale(scale);
	}

	void Platform::Update(float timeDelta)
	{
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
		{
			Move(-timeDelta * PLATFORM_SPEED);
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
		{
			Move(timeDelta * PLATFORM_SPEED);
		}
	}

	void Platform::Draw(sf::RenderWindow& window)
	{
		DrawSprite(sprite, window);
	}

	void Platform::Move(float speed)
	{
		auto position = sprite.getPosition();
		position.x = std::clamp(position.x + speed, PLATFORM_WIDTH / 2.f, SCREEN_WIDTH  - PLATFORM_WIDTH / 2.f);
		sprite.setPosition(position);
	}

	bool Platform::CheckCollisionWithBall(const Ball& ball)
	{
		auto sqr = [](float x) {
			return x * x;
		};
		
		const auto rect = sprite.getGlobalBounds();
		const auto ballPos = ball.GetPosition();

		if (ballPos.x < rect.left) {
			return sqr(ballPos.x - rect.left) + sqr(ballPos.y - rect.top) < sqr(BALL_SIZE / 2.0);
		}

		if (ballPos.x > rect.left + rect.width) {
			return sqr(ballPos.x - rect.left - rect.width) + sqr(ballPos.y - rect.top) < sqr(BALL_SIZE / 2.0);
		}

		return std::fabs(ballPos.y - rect.top) <= BALL_SIZE / 2.0;
	}

	bool Platform::CheckCollisionWithBuff(Buff& buff)
	{
		auto sqr = [](float x) { return x * x; };

		const auto rect = sprite.getGlobalBounds();
		const auto buff_pos = buff.sprite.getPosition();

		if (buff_pos.x < rect.left) 
		{
			return sqr(buff_pos.x - rect.left) + sqr(buff_pos.y - rect.top) < sqr(BALL_SIZE / 2.0);
		}

		if (buff_pos.x > rect.left + rect.width) 
		{
			return sqr(buff_pos.x - rect.left - rect.width) + sqr(buff_pos.y - rect.top) < sqr(BALL_SIZE / 2.0);
		}

		return std::fabs(buff_pos.y - rect.top) <= BALL_SIZE / 2.0;
	}
}