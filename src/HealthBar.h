#pragma once
#include <SFML/Graphics.hpp>
class Health_Bar {
private:
    sf::Vector2f m_HP_bar{};
    static constexpr float m_height_ratio{ 0.1f };
public:
    Health_Bar(float get_player_hp, sf::Vector2f player_size);
    sf::RectangleShape m_rect;

    float getHP() const { return m_HP_bar.x; };
    float setHP(float HP) { return m_HP_bar.x = HP; };

    void update(sf::Vector2f player_size, sf::Vector2f player_position, float get_player_hp, sf::Vector2f player_origin);
    void draw(sf::RenderWindow& window);
};