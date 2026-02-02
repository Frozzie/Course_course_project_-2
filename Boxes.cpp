
#include "GameSettings.h"
#include "Sprite.h"
#include "Boxes.hpp"
#include <assert.h>

namespace
{
	// id textures
	const std::string TEXTURE_ID = "Box_";
}

namespace ArkanoidGame
{
	void Boxes::Gen()
	{
		for (int i = 0; i < 4; ++i)
		{
			bool flag = true;
			for (int j = 0; j < 10; ++j)
			{
				int index = i * 10 + j;
				
				bool is_durable = false;

				if (rand() % 3 == 1)
				{
					is_durable = true;
				}

				if (flag)
				{
					box[index].colour = rand() % 5 + 1;
					flag = false;
				}

				if (is_durable)
				{
					box[index].durability = 3;

					box[index].texture.loadFromFile(TEXTURES_PATH + TEXTURE_ID + std::to_string(box[index].colour) + "_dur_" + std::to_string(box[index].durability) + ".png");
				}
				else
				{
					box[index].texture.loadFromFile(TEXTURES_PATH + TEXTURE_ID + std::to_string(box[index].colour) + ".png");
				}
				
				InitSprite(box[index].sprite, BOX_WIDTH, BOX_HEIGHT, box[index].texture);

				box[index].sprite.setPosition(60.f + j * 75.f, 50.f + i * 55.f);

				flag = true;
			}
		}
	}

	void Boxes::Draw(sf::RenderWindow& window)
	{
		for (int i = 0; i < 40; i++)
		{
			if (!box[i].is_box_broken)
			{
				if (box[i].was_hit)
				{
					box[i].texture.loadFromFile(TEXTURES_PATH + TEXTURE_ID + std::to_string(box[i].colour) + "_dur_" + std::to_string(box[i].durability) + ".png");

					box[i].sprite.setTexture(box[i].texture);
					
					box[i].was_hit = false;
				}

				DrawSprite(box[i].sprite, window);

			}
		}
	} 
}