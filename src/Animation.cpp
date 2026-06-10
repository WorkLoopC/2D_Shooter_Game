#include "Animation.h"

Animation::Animation(sf::Vector2u imageCount, float switchTime) : m_imageCount{ imageCount }, m_switchTime{ switchTime } {

}

void Animation::update(int row, float dt) { //Updates each picture in a certain time so it creates an animation
    m_currentPic.y = row;               //This chooses specific row depending on which animation is asked
    m_totalTime += dt;
    if (m_totalTime >= m_switchTime) {  //Checks if picture should be switch to another to create an animation
        m_totalTime -= m_switchTime;
        m_currentPic.x++;
        if (m_currentPic.x >= m_imageCount.x) {
            m_currentPic.x = 0;
        }
    }
    //Calculates current left and top position of picture
    m_Rect.left = m_currentPic.x * m_Rect.width;
    m_Rect.top = m_currentPic.y * m_Rect.height;
}

void Animation::setTextureSize(sf::Vector2u textureSize) {  //Calculates width and height of each picture
    m_Rect.width = textureSize.x / m_imageCount.x;
    m_Rect.height = textureSize.y / m_imageCount.y;
}