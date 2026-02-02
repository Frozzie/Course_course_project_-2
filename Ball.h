#pragma once
#include "SFML/Graphics.hpp"
#include "Boxes.hpp"
#include "Buffs.h"

namespace ArkanoidGame
{
	class Ball
	{
	public:
		void Init();
		void upd_size();
		void Update(float timeDelta);
		void Draw(sf::RenderWindow& window);

		void ReboundFromPlatform();
		void CollisionWithBox(Boxes& boxes, Buffs& buffs);

		const sf::Vector2f& GetPosition() const { return sprite.getPosition(); }

	private:
		sf::Sprite sprite;
		sf::Texture texture;
		
		sf::Vector2f direction;
	};
}


