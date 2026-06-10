#include "Player.h"
#include "Enemies.h"
#include "Projectile.h"
#include "Animation.h"
#include "HealthBar.h"
#include "Map.h"
#include <vector>
#include <iostream>
#include <limits>
#include <float.h>
#include <filesystem>
inline float sqr(sf::RectangleShape player_m_rect, sf::RectangleShape enemy_m_rect) {
    float x{ enemy_m_rect.getPosition().x - player_m_rect.getPosition().x };
    float y{ enemy_m_rect.getPosition().y - player_m_rect.getPosition().y };
    return (x * x) + (y * y);
}

int main()
{
    sf::RenderWindow window(sf::VideoMode(800, 600), "Demo");
    window.setFramerateLimit(144);
    bool quit{ false };
    while (!quit) {
        sf::Clock clock;
        //Enemy
        sf::Texture enemy_texture;
        if (!enemy_texture.loadFromFile("resources/blob.png")) {
            std::cerr << "Error loading enemy" << '\n';
        }
        //Map
        Map map;
        //Player
        Player player;
        //Health bar
        Health_Bar health_bar{ player.get_player_HP(), player.m_rect.getSize() };

        sf::Event event;
        sf::View view;
        sf::Time time;
        sf::Clock spawn_clock;
        sf::Clock shooting_clock;
        std::vector<Projectile> projectile_arr;
        std::vector<Enemies> enemy_arr;

        bool isPlayerHit{ false };
        while (window.isOpen()) {
            float dt = clock.restart().asSeconds(); //delta_time, important, used in calculations so the game doesnt differ depending on CPU speed. Uses time instaed of FPS
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    window.close();
                    quit = true;
                }
            }
            if (spawn_clock.getElapsedTime().asSeconds() > 0.5f) {  //Spawn enemy and push object inside vector
                Enemies enemies{ enemy_texture };
                enemies.m_rect.setPosition(static_cast<sf::Vector2f>(set_spawn(player.m_rect.getPosition(), window)));
                enemy_arr.push_back(enemies);
                spawn_clock.restart();
            }
            if (shooting_clock.getElapsedTime().asSeconds() > 0.5f) {   //Shoot projectile
                Projectile projectile{ player.m_rect.getPosition() };
                Enemies* closest_enemy{ nullptr };
                for (auto enemy : enemy_arr) {
                    float shooting_distance{ 150000 };
                    if (float distance{ sqr(player.m_rect,enemy.m_rect) };distance < shooting_distance) {
                        closest_enemy = &enemy;
                        if (closest_enemy != nullptr) {
                            player.shoot(closest_enemy->m_rect.getPosition(), projectile_arr, projectile);  //Bullet calculations and push inside vector
                            break;
                        }
                    }
                }
                shooting_clock.restart();
            }
            for (auto enemy{ enemy_arr.begin() }; enemy < enemy_arr.end(); enemy++) {
                for (auto bullet{ projectile_arr.begin() }; bullet < projectile_arr.end(); bullet++) {
                    if (bullet->m_rect.getGlobalBounds().intersects(enemy->m_rect.getGlobalBounds())) { //Check if bullet hits enemy, if so than erase both
                        enemy = enemy_arr.erase(enemy);
                        bullet = projectile_arr.erase(bullet);
                        break;
                    }
                    if (isOutsideBorders(player.m_rect.getPosition(), *bullet)) {   //If bullet is outside vision than erase from vector
                        bullet = projectile_arr.erase(bullet);
                    }
                }
            }
            window.clear();
            //Draw and update functions
            map.draw(window);
            player.draw(window);
            health_bar.draw(window);
            player.update(dt, isPlayerHit, window, view);
            health_bar.update(player.m_rect.getSize(), player.m_rect.getPosition(), player.get_player_HP(), player.m_rect.getOrigin());

            for (auto& enemy : enemy_arr) { //Iterate over objects to check for collision and to draw each enemy
                enemy.update(player.m_rect.getPosition(), dt);
                enemy_collision(enemy_arr, dt);
                enemy.draw(window);
                //Checks if enemy collides with player, if so than player takes damage
                if (float distance{ sqr(player.m_rect,enemy.m_rect) }; distance < (player.m_rect.getSize().x / 1.5f) * (player.m_rect.getSize().y / 1.5f)) {
                    isPlayerHit = true;
                    health_bar.setHP(player.set_player_HP(1.f));
                }
            }
            for (auto& bullet : projectile_arr) {   //Draws and updates each bullet
                bullet.update(bullet.m_velocity, dt);
                bullet.draw(window);
            }
            //If R is pressed or player HP goes to zero than jump out of loop to implicitely call destructors, so game is restarted
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::R) || player.get_player_HP() <= 0.f) {
                break;
            }
            window.display();
        }
    }
}
