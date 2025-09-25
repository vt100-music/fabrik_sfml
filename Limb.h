//
// Created by Carl Cosmos on 9/19/25.
//

#ifndef FABRIK_1_LIMB_H
#define FABRIK_1_LIMB_H

#include <SFML/Graphics.hpp>
#include <vector>

class EndEffector;

class Limb {

public:
    std::vector<EndEffector *> segments;
    int numEffectors = 8;
    sf::Vector2f target;
    sf::Vector2f root;
    float joint_radius = 20;

    Limb(sf::Vector2f limb_root, sf::RenderWindow& window);
    void Display(sf::RenderWindow& window);
    void Update();
    void FabrikForward();
    void FabrikBackward();
};

void DrawLine(sf::Vector2f start, sf::Vector2f end, float thickness, sf::RenderWindow& window);
void setMagnitude(sf::Vector2f& vec, float newMagnitude);

#endif //FABRIK_1_LIMB_H