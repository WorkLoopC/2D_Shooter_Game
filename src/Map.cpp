#include "Map.h"

Map::Map() {
    if (!m_map_grass_texture.loadFromFile("resources/grass.jpg")) {
        std::cerr << "Error loading map" << '\n';
    }
    m_map_grass_texture.setRepeated(true);
    m_map_grass_sprite.setTexture(m_map_grass_texture);
    m_map_grass_sprite.setTextureRect(sf::IntRect(0, 0, 3500, 3500));

    if (!m_map_props_texture.loadFromFile("resources/trees.jpg")) {
        std::cerr << "Error loading trees" << '\n';
    }
    m_map_props_sprite.setTexture(m_map_trees_texture);

    if (!m_map_props_texture.loadFromFile("resources/props.jpg")) {
        std::cerr << "Error loading bald spots" << '\n';
    }
    m_map_props_sprite.setTexture(m_map_props_texture);
    add_props();
}

void Map::add_props() { //Adding bald spots/flowers/rocks randomly at a random locations
    m_Rect.width = m_map_props_texture.getSize().x / 3; //3 pictures
    m_Rect.height = m_map_props_texture.getSize().y;
    std::array<std::function<void()>, 4>prop_spawn_position;
    //Spawn positions PRNG
    boost::random::mt19937 rng_spawn_modulo;
    rng_spawn_modulo.seed(static_cast<u_int>(std::time(nullptr)));
    //Choosing which one of the spots gets drawn
    boost::random::mt19937 rng_spawn;
    rng_spawn.seed(static_cast<u_int>(std::time(nullptr)));
    boost::random::uniform_real_distribution<> three(0, 3);
    prop_spawn_position[0] = { [&]() {m_Rect.left = 0; m_Rect.top = 0;} };
    prop_spawn_position[1] = { [&]() {m_Rect.left = 500; m_Rect.top = 0;} };
    prop_spawn_position[2] = { [&]() {m_Rect.left = 1000; m_Rect.top = 0;} };
    for (uint8_t i{}; i < 10u; i++) {
        u_int randomizer = three(rng_spawn);
        prop_spawn_position[randomizer]();
        m_map_props_sprite.setTextureRect(m_Rect);
        m_map_props_sprite.setPosition(static_cast<float>(rng_spawn_modulo() % 3000), static_cast<float>(rng_spawn_modulo() % 3000));
        m_map_props_vector.push_back(m_map_props_sprite);
        if (i > sides) {
            m_map_trees_sprite.setPosition(3000, 3000);
        }
    }
}

void Map::draw(sf::RenderWindow& window) {
    window.draw(m_map_grass_sprite);
    for (auto& props : m_map_props_vector) {
        window.draw(props);
    }
}
