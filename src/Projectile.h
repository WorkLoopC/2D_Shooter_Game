#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Window/Keyboard.hpp>
class Projectile {
private:
    float m_speed{};
public:
    Projectile(sf::Vector2f position);
    sf::Vector2f m_velocity{};
    sf::RectangleShape m_rect;
    float getSpeed() const { return m_speed; };
    void draw(sf::RenderWindow& window);
    void update(sf::Vector2f angle, float dt);
};
bool isOutsideBorders(sf::Vector2f player_position, Projectile& bullet);