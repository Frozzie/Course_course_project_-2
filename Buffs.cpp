
#include "Sprite.h"
#include "GameSettings.h"
#include "Buffs.h"
#include "Boxes.hpp"
#include "Ball.h"
#include "Platform.h"
#include <assert.h>

namespace
{
	// id textures
	const std::string TEXTURE_ID = "Buff_";
}

namespace ArkanoidGame
{
	void Buffs::Init()
	{
		buff.texture.loadFromFile(TEXTURES_PATH + TEXTURE_ID + std::to_string(buff.type) + ".png");
		InitSprite(buff.sprite, BUFF_SIZE, BUFF_SIZE, buff.texture);
		buff.sprite.setPosition(-15, -15);
	}

	void Buffs::Draw(sf::RenderWindow& window)
	{
		if (!buff.is_collected)
		{
			assert(buff.texture.loadFromFile(TEXTURES_PATH + TEXTURE_ID + std::to_string(buff.type) + ".png"));

			buff.sprite.setTexture(buff.texture);

			DrawSprite(buff.sprite, window);
		}
	}

	void Buffs::Update(float timeDelta)
	{
		const auto pos = buff.sprite.getPosition() + BUFF_SPEED * timeDelta * buff.direction;
		buff.sprite.setPosition(pos);
	}

	void Buffs::spawn_on_break(Boxes boxes, int i)
	{
		int r = 1;

		if (boxes.box[i].is_box_broken && boxes.box[i].spawn_check)
		{
			boxes.box[i].spawn_check = false;
			r = rand() % 3;

			//if (r == 0)
			{
				buff.sprite.setPosition(boxes.box[i].sprite.getPosition());
				r = rand() % 2;
				r++;

				buff.type = r;
				buff.direction.x = 0;
				buff.direction.y = 1;
				buff.is_collected = false;
				// spawn buff in box's center
			}
		}
	}

	void Buffs::collect()
	{
		buff.sprite.setPosition(-100, -100);
		buff.direction.x = 0;
		buff.direction.y = 0;

		if (buff.type == 1 && PLATFORM_WIDTH < 100)
		{
			PLATFORM_WIDTH += 20;
		}
		else if (buff.type == 2)
		{
			BALL_SIZE += 10;
		}

		buff.is_collected = true;
	}
}