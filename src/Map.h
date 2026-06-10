#pragma once
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Graphics.hpp>
#include <boost/random.hpp>
#include <iostream>
#include <vector>

constexpr int sides = 4;

class Map {
private:
    sf::Texture m_map_grass_texture;
    sf::Sprite m_map_grass_sprite;

    sf::Texture m_map_props_texture;
    sf::Sprite m_map_props_sprite;
    std::vector<sf::Sprite> m_map_props_vector;

    sf::Texture m_map_trees_texture;
    sf::Sprite m_map_trees_sprite;

    sf::IntRect m_Rect;
public:
    Map();
    void add_props();
    void draw(sf::RenderWindow& window);
};


