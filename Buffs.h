
#pragma once
#include "SFML/Graphics.hpp"
#include "Boxes.hpp"

namespace ArkanoidGame
{
	class Buff
	{
	public:

		Buff() {};
		~Buff() {};

		sf::Sprite sprite;
		sf::Texture texture;
		sf::Vector2f direction;

		bool is_collected = false;
		int type = 1; // 1 - wider panel, 2 - bigger ball

	private:
	};

	class Buffs
	{
	public:
		
		Buffs() {};
		~Buffs() {};

		void Init();
		void Draw(sf::RenderWindow& window);
		void Update(float timeDelta);
		void spawn_on_break(Boxes boxes, int i);
		void collect();


		Buff buff;
	private:

	};
}
