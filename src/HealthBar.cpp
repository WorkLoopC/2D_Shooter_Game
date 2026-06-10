#include "HealthBar.h"

Health_Bar::Health_Bar(float get_player_hp, sf::Vector2f player_size) {
    m_HP_bar = { (100.f / player_size.x) * get_player_hp, m_height_ratio * player_size.y };
    m_rect.setSize(m_HP_bar);
    m_rect.setFillColor(sf::Color::Red);
}

void Health_Bar::draw(sf::RenderWindow& window) {
    window.draw(m_rect);
}

void Health_Bar::update(sf::Vector2f player_size, sf::Vector2f player_position, float get_player_hp, sf::Vector2f player_origin) {
    m_rect.setPosition(player_position.x - player_origin.x, player_position.y + player_origin.y);
    m_HP_bar.x = (100.f / player_size.x) * get_player_hp; //calculation works because player hp will always be 100 tops
    m_rect.setSize(m_HP_bar);
}