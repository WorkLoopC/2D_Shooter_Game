#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Window/Keyboard.hpp>
class Animation {
private:
    sf::Vector2u m_imageCount{};
    sf::Vector2u m_currentPic{};
    float m_totalTime{};
    float m_switchTime{};
public:
    Animation(sf::Vector2u imageCount, float switchTime);
    sf::IntRect m_Rect;
    sf::Vector2u getImageCount() const { return m_imageCount; };
    void update(int row, float dt);
    void setTextureSize(sf::Vector2u textureSize);
};
