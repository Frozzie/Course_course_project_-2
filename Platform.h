#pragma once
#include "SFML/Graphics.hpp"
#include "Ball.h"
#include "Buffs.h"

namespace ArkanoidGame
{
	class Platform
	{
	public:
		void Init();
		void upd_size();
		void Update(float timeDelta);
		void Draw(sf::RenderWindow& window);

		sf::FloatRect GetRect() const { return sprite.getGlobalBounds(); }

		bool CheckCollisionWithBall(const Ball& ball);
		bool CheckCollisionWithBuff(Buff& buff);

	private:
		void Move(float speed);

	private:
		sf::Sprite sprite;
		sf::Texture texture;
	};
}


