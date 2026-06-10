#include "Enemies.h"

Enemies::Enemies(sf::Texture& enemy_texture) : animation(sf::Vector2u(4, 2), 0.1f) {
    animation.setTextureSize(enemy_texture.getSize());
    m_rect.setTexture(&enemy_texture);
    m_rect.setSize(sf::Vector2f{ 100.f, 100.f });
    m_rect.setOrigin(m_rect.getSize().x / 2.f, m_rect.getSize().y / 2.f);
    m_speed = 3.f;
}

void Enemies::update(sf::Vector2f player_position, float dt) {
    sf::Vector2f player_pos{ player_position - m_rect.getPosition() };
    m_rect.move(player_pos * (dt / m_speed));
    animation.update(0, dt);
    m_rect.setTextureRect(animation.m_Rect);
}

void Enemies::draw(sf::RenderWindow& window) {
    window.draw(m_rect);
}

void enemy_collision(std::vector<Enemies>& enemy_arr, float dt) {   //Checks if enemies run into each other, if they overlap than push each other aside
    for (size_t i{}; i < enemy_arr.size(); i++) {
        for (size_t j{ i + 1 }; j < enemy_arr.size() - 1u; j++) {
            float x = enemy_arr[i].m_rect.getPosition().x - enemy_arr[j].m_rect.getPosition().x;
            float y = enemy_arr[i].m_rect.getPosition().y - enemy_arr[j].m_rect.getPosition().y;
            if (float distance = (x * x) + (y * y); distance < 70.f * 70.f) {   //70 is just about right distance to make them push each other out
                float overlap = enemy_arr[i].m_rect.getSize().x - distance;
                float push_x = (x / distance) * (overlap * 0.2f);
                float push_y = (y / distance) * (overlap * 0.2f);
                enemy_arr[i].m_rect.move(-push_x * dt, -push_y * dt);
                enemy_arr[j].m_rect.move(push_x * dt, push_y * dt);
            }
        }
    }
}


sf::Vector2i set_spawn(sf::Vector2f player_position, sf::RenderWindow& window) {
    int x{}, y{};
    int player_x{ static_cast<int>(player_position.x) };
    int player_y{ static_cast<int>(player_position.y) };
    //(800, 600)
    int window_x{ static_cast<int>(window.getSize().x) };
    int window_y{ static_cast<int>(window.getSize().y) };
    boost::random::mt19937 rng_spawn_modulo;
    rng_spawn_modulo.seed(static_cast<u_int>(std::time(nullptr)));
    std::array<std::function<void()>, 4>spawn_position;
    spawn_position[0] = { [&]() {x = rng_spawn_modulo() % player_x + window_x; y = rng_spawn_modulo() % player_x - window_x;} };
    spawn_position[1] = { [&]() {x = rng_spawn_modulo() % player_x + window_x; y = rng_spawn_modulo() % player_x + window_x;} };
    spawn_position[2] = { [&]() {x = rng_spawn_modulo() % player_x - window_x; y = rng_spawn_modulo() % player_x + window_x;} };
    spawn_position[3] = { [&]() {x = rng_spawn_modulo() % player_x - window_x; y = rng_spawn_modulo() % player_x - window_x;} };
    //Choosing random index based on time seed (for now) 
    boost::random::mt19937 choose_index;
    choose_index.seed(static_cast<u_int>(std::time(nullptr)));
    boost::random::uniform_real_distribution<> four(0, 4);
    u_int randomizer = four(choose_index);
    spawn_position[randomizer]();
    //Incase of enemy spawning in the players FOV 
    if (x > player_x - (window_x / 2) && x < player_x + (window_x / 2)) {
        x = player_x + window_x;
    }
    if (y > player_y - (window_y / 2) && y < player_y + (window_y / 2)) {
        y = player_y + window_y;
    }
    return sf::Vector2i{ x,y };
}

