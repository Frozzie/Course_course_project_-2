#pragma once
#include <string>

namespace ArkanoidGame
{
	// Resources path
	extern const std::string RESOURCES_PATH;
	extern const std::string TEXTURES_PATH;
	extern const std::string FONTS_PATH;
	extern const std::string SOUNDS_PATH;

	// Game settings constants
	extern const float ACCELERATION;
	extern const int MAX_APPLES;
	extern const unsigned int SCREEN_WIDTH;
	extern const unsigned int SCREEN_HEIGHT;
	extern const float TIME_PER_FRAME; // 60 fps

	extern const unsigned int OG_BALL_SIZE;
	extern unsigned int BALL_SIZE;
	extern const unsigned int BALL_SPEED;

	extern const unsigned int BUFF_SIZE;
	extern const unsigned int BUFF_SPEED;

	extern const unsigned int OG_PLATFORM_WIDTH;
	extern unsigned int PLATFORM_WIDTH;
	extern const unsigned int PLATFORM_HEIGHT;
	extern const float PLATFORM_SPEED;

	extern const unsigned int BOX_WIDTH;
	extern const unsigned int BOX_HEIGHT;
	
	extern const int MAX_RECORDS_TABLE_SIZE;
	extern const char* PLAYER_NAME; // We need to define this constant in some CPP

	extern const std::string GAME_NAME;
}
