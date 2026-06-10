#pragma once 
#include "Animation.h"
#include "Projectile.h"
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Graphics.hpp>
#include <math.h>
class Player {
private:
    sf::Texture m_playerCharacter;
    float m_speed{};
    float m_hp{ 100 };
    Animation animation;
public:
    Player();
    sf::RectangleShape m_rect;

    float getSpeed() const { return m_speed; };
    float get_player_HP() const { return m_hp; };
    float set_player_HP(float player_HP) { return m_hp -= player_HP; };

    void update(float dt, bool& isPlayerHit, sf::RenderWindow& window, sf::View view);
    void shoot(sf::Vector2f enemy_position, std::vector<Projectile>& projectile_arr, Projectile& projectile);
    void draw(sf::RenderWindow& window);
};

