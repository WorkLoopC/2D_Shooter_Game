#include "Player.h"
Player::Player() : animation(sf::Vector2u(8, 4), 0.05f) {
    m_playerCharacter.loadFromFile("resources/player.png");
    animation.setTextureSize(m_playerCharacter.getSize());
    m_rect.setTexture(&m_playerCharacter);
    m_rect.setSize(sf::Vector2f{ 100.f, 100.f });
    m_rect.setPosition(1500.f, 1500.f);
    m_rect.setOrigin(m_rect.getSize().x / 2.f, m_rect.getSize().y / 2.f);
    m_speed = 1200;
}

void Player::update(float dt, bool& isPlayerHit, sf::RenderWindow& window, sf::View view) {
    bool isWalking{ false };    //bool that is used so that walking animations dont overwrite taking damage animation
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
        m_rect.move(0.f, -getSpeed() * dt);
        isWalking = true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
        m_rect.move(0.f, getSpeed() * dt);
        isWalking = true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
        m_rect.move(-getSpeed() * dt, 0.f);
        isWalking = true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
        m_rect.move(getSpeed() * dt, 0.f);
        isWalking = true;
    }

    if (isPlayerHit) {
        animation.update(3.f, dt);
        isPlayerHit = false;
    }
    else {
        if (isWalking) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
                animation.update(2, dt);
            }
            else animation.update(1, dt);
        }
        else {
            animation.update(0, dt);
        }
    }
    m_rect.setTextureRect(animation.m_Rect);
    //Sets view so camera updates with player moving
    view.setCenter(m_rect.getPosition());
    window.setView(view);
}

void Player::shoot(sf::Vector2f enemy_position,
    std::vector<Projectile>& projectile_arr, Projectile& projectile) {
    sf::Vector2f direction{ enemy_position - m_rect.getPosition() };    //Find X,Y at which the enemy is at
    float angle_radians{ std::atan2(direction.y, direction.x) };        //Calculates the angle in which the projectile should move
    projectile.m_velocity.x = projectile.getSpeed() * cos(angle_radians);//Getting the velocity of bullet by multiplying it with speed
    projectile.m_velocity.y = projectile.getSpeed() * sin(angle_radians);
    projectile.m_rect.setRotation(angle_radians * 180.f / M_PI);        //Must translate degrees(180) into radians because of SFML
    projectile.m_rect.setPosition(m_rect.getPosition());                //Starting position is at position of player
    projectile_arr.push_back(projectile);
}

void Player::draw(sf::RenderWindow& window) {
    window.draw(m_rect);
}
