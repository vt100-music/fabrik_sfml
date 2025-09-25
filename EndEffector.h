//
// Created by Carl Cosmos on 9/19/25.
//

#ifndef FABRIK_1_ENDEFFECTOR_H
#define FABRIK_1_ENDEFFECTOR_H

#include <SFML/Graphics.hpp>

class EndEffector {
public:
    sf::Vector2f position;
    float length;

    EndEffector(sf::Vector2f position, float length): position(position), length(length) {};

};


#endif //FABRIK_1_ENDEFFECTOR_H