
#include "Ball.h"
#include "GameSettings.h"
#include "Sprite.h"
#include "Boxes.hpp"
#include "Buffs.h"
#include <assert.h>

namespace
{
	// id textures
	const std::string TEXTURE_ID = "ball";
}

namespace ArkanoidGame
{
	void Ball::Init()
	{
		assert(texture.loadFromFile(TEXTURES_PATH + TEXTURE_ID + ".png"));

		InitSprite(sprite, BALL_SIZE, BALL_SIZE, texture);
		sprite.setPosition({ SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT - PLATFORM_HEIGHT - BALL_SIZE / 2.f });

		const float angle = 50.f + rand() % 80; // [50, 130] degree
		const auto pi = std::acos(-1.f);
		direction.x = std::cos(pi / 180.f * angle);
		direction.y = std::sin(pi / 180.f * angle);
	}
	void Ball::upd_size()
	{
		sf::Vector2f scale = sprite.getScale();
		scale.x += 0.2;
		scale.y += 0.2;
		sprite.setScale(scale);
	}

	void Ball::Update(float timeDelta)
	{
		const auto pos = sprite.getPosition() + BALL_SPEED * timeDelta * direction;
		sprite.setPosition(pos);

		if (pos.x <= 0 || pos.x >= SCREEN_WIDTH) {
			direction.x *= -1;
		}

		if (pos.y <= 0 || pos.y >= SCREEN_HEIGHT) {
			direction.y *= -1;
		}
	}

	void Ball::Draw(sf::RenderWindow& window)
	{
		DrawSprite(sprite, window);
	}

	void Ball::ReboundFromPlatform()
	{
		direction.y *= -1;
	}

	void Ball::CollisionWithBox(Boxes& boxes, Buffs& buffs)
	{
		sf::Vector2f ballPos = {0.f, 0.f};
		ballPos = sprite.getPosition();
		bool collision = false;

		int cur_box = 0, r = 1;

		auto sqr = [](float x) 
		{
			return x * x;
		};

		for (int i = 0; i < boxes.box_num; i++)
		{
			if (!boxes.box[i].is_box_broken)
			{
				cur_box = i;

				auto boxPos = boxes.box[i].sprite.getPosition();

				float box_y, box_y1, box_x, box_x1;
				float ball_x, ball_y, ball_r, ball_r2, dx, dy, distance2;
				box_y = boxPos.y - BOX_HEIGHT / 2.0f;
				box_y1 = boxPos.y + BOX_HEIGHT / 2.0f;
				box_x = boxPos.x - BOX_WIDTH / 2.0f;
				box_x1 = boxPos.x + BOX_WIDTH / 2.0f;
				ball_r = BALL_SIZE / 2.0f;
				ball_x = ballPos.x + ball_r;
				ball_y = ballPos.y + ball_r;
				ball_r2 = ball_r * ball_r;

				if (direction.y > 0.0f) // ball is moving downwards
				{
					if (ball_x >= box_x && ball_x <= box_x1)
					{
						if (ball_y + ball_r >= box_y && ball_y + ball_r < box_y1) // Collision with lower half of box
						{
							direction.y = -direction.y;

							collision = true;

							break;
						}
					}
				}
				else // if (ball.direction.y < 0.0f) // ball is moving upwards
				{
					if (ball_x >= box_x && ball_x <= box_x1)
					{
						if (ball_y - ball_r <= box_y1 && ball_y - ball_r > box_y) // Collision with lower half of box
						{
							direction.y = -direction.y;

							collision = true;

							break;
						}
					}
				}


				if (direction.x > 0.f) // ball is moving to the right
				{

					if (ball_y >= box_y && ball_y < box_y1)
					{
						if (ball_x + ball_r >= box_x && ball_x + ball_r < box_x1) // Collision with lower half of box
						{
							direction.x = -direction.x;

							collision = true;

							break;
						}
					}
				}
				else // ball is moving to the left
				{
					if (ball_y >= box_y && ball_y < box_y1)
					{
						if (ball_x - ball_r <= box_x1 && ball_x - ball_r > box_x) // Collision with lower half of box
						{
							direction.x = -direction.x;

							collision = true;

							break;
						}
					}
				}

				if (direction.y < 0.0f
					|| (direction.y >= 0.0f && direction.x > 0.0f)) // Moving to x, y1 from left and down
				{
					if (ball_x >= box_x - ball_r
						&& ball_x <= box_x
						&& ball_y <= box_y1 + ball_r
						&& ball_y >= box_y1)
					{
						dx = box_x - ball_x;
						dy = box_y1 - ball_y;
						distance2 = dx * dx + dy * dy;
						if (distance2 <= ball_r2)	 // Collision with x, y1 corner of box
						{
							direction.y = -direction.y;
							direction.x = -direction.x;

							collision = true;

							break;
						}
					}
				}
				if (direction.y < 0.0f
					|| (direction.y >= 0.0f && direction.x < 0.0f)) // moving to x1, y1 from right and down
				{
					if (ball_x >= box_x1 + ball_r
						&& ball_x <= box_x1
						&& ball_y <= box_y1 + ball_r
						&& ball_y >= box_y1)
					{
						dx = box_x1 - ball_x;
						dy = box_y1 - ball_y;
						distance2 = dx * dx + dy * dy;
						if (distance2 <= ball_r2)
						{
							direction.y = -direction.y;
							direction.x = -direction.x;

							collision = true;

							break;
						}
					}
				}

				if (direction.y > 0.0f
					|| (direction.y <= 0.0f && direction.x > 0.0f)) // Moving to x, y from left and up
				{
					if (ball_x >= box_x - ball_r
						&& ball_x <= box_x
						&& ball_y <= box_y - ball_r
						&& ball_y >= box_y)
					{
						dx = box_x - ball_x;
						dy = box_y - ball_y;
						distance2 = dx * dx + dy * dy;
						if (distance2 <= ball_r2)
						{
							direction.y = -direction.y;
							direction.x = -direction.x;

							collision = true;

							break;
						}
					}
				}

				if (direction.y > 0.0f
					|| (direction.y >= 0.0f && direction.x < 0.0f)) // moving to x1, y from right up
				{
					if (ball_x >= box_x1 + ball_r
						&& ball_x <= box_x1
						&& ball_y <= box_y - ball_r
						&& ball_y >= box_y)
					{
						dx = box_x1 - ball_x;
						dy = box_y - ball_y;
						distance2 = dx * dx + dy * dy;
						if (distance2 <= ball_r2)
						{
							direction.y = -direction.y;
							direction.x = -direction.x;

							collision = true;

							break;
						}
					}
				}
			}
		}

		if (collision)
		{
			boxes.box[cur_box].durability--;

			if (boxes.box[cur_box].durability <= 0)
			{
				boxes.box[cur_box].is_box_broken = true;

				if (boxes.box[cur_box].spawn_check)
				{
					buffs.spawn_on_break(boxes, cur_box);
				}
			}

			boxes.box[cur_box].was_hit = true;
		}
	}
}