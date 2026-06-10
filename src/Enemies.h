#pragma once
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Graphics.hpp>
#include <boost/random.hpp>
#include "Animation.h"
#include <iostream>
class Enemies {
private:
    float m_speed{};
    Animation animation;
public:
    Enemies(sf::Texture& enemy_texture);
    sf::RectangleShape m_rect;

    float getSpeed() const { return m_speed; };

    void update(sf::Vector2f player_position, float dt);
    void draw(sf::RenderWindow& window);
};
void enemy_collision(std::vector<Enemies>& enemy_arr, float dt);
sf::Vector2i set_spawn(sf::Vector2f player_position, sf::RenderWindow& window);