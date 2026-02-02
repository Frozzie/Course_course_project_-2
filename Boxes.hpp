
#pragma once
#include "SFML/Graphics.hpp"

namespace ArkanoidGame
{
	class Box
	{
	public:
		
		Box() {};
		~Box() {};

		sf::Sprite sprite;
		sf::Texture texture;

		bool is_box_broken = false;
		bool was_hit = false;
		bool spawn_check = true;
		int durability = 1; // destroys in "durability" hits
		int colour = 1;

	private:
	};

	class Boxes
	{
	public:
		Boxes() {};
		~Boxes() {};

		void Gen();
		void Draw(sf::RenderWindow& window);

		int box_num = 40;
		Box box[40];
	private:
		
	};
}
