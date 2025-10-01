//
// Created by Carl Cosmos on 9/19/25.
//

#include "Limb.h"
#include "EndEffector.h"

Limb::Limb(sf::Vector2f limb_root, sf::RenderWindow& window) {
    root = limb_root;

    float limb_segment_length = 200;
    float sum = 0;
    sf::Vector2u window_size = window.getSize();
    float width = window_size.x;
    float height = window_size.y;

    for (int i = 0 ; i < numEffectors; i++) {
        sf::Vector2f position(width/2, height - sum);
        segments.push_back(new EndEffector(position, limb_segment_length));
        sum += limb_segment_length;
        limb_segment_length *= .8;
    }
}


void Limb::Display(sf::RenderWindow& window) {
    // First he sets up the width of the line - we're going to use rectangles here

    // Then he defines two positions - 'current and next'
    sf::Vector2f current_position = segments[0]->position;
    sf::Vector2f next_position;

    // Draw a circle at current position as the base of the limb
    sf::CircleShape circle(joint_radius);
    circle.setOrigin(sf::Vector2f(joint_radius, joint_radius));
    circle.setPosition(current_position);
    circle.setFillColor(sf::Color::Green);
    window.draw(circle);

    // Iterate through the sigments, draw a line (using a rectangle I think)
    // and then draw the next circle at the end of the segment
    for (int i = 0; i < segments.size() - 1; i++) {
        current_position = segments[i]->position;
        next_position = segments[i+1]->position;
        // line - looks like this in java:  line(c.x,c.y,n.x, n.y)
        // vertex array lines can be 1 px thick.  To do a rectangle, we'd need to
        // calculate the angle to rotate the rectangle
        DrawLine(current_position, next_position, 5.0, window);
        // So we need to draw a new circle, do we need to store the pointers?
        sf::CircleShape next_joint(joint_radius);
        next_joint.setOrigin(sf::Vector2f(joint_radius, joint_radius));
        next_joint.setPosition(next_position);
        next_joint.setFillColor(sf::Color::Green);
        window.draw(next_joint);
    }
}

void Limb::Update() {
    FabrikForward();
    FabrikBackward();
}

void Limb::FabrikForward() {
    EndEffector* next = segments[segments.size() - 1];
    // XXX he does a 'copy' here - i'm assuming because it would pass a ref back in java
    // might need to revisit

    // XXX some notes as i'm relearning vector math.  Positional vectors are relative to the origin
    // and displacement vectors will be relative to the positions.  We move the last node in the chain
    // to the target, then use that to calculate displacement and ultimately move the node behind it
    // until we get to the end of the chain.  Noting that as the target moves around the directions will
    // change at each join.
    next->position = target;
    for (int i = segments.size() - 2; i >= 0; i--) {
        EndEffector* current = segments[i];
        // Calculate the displacement vector between the vector in front of us
        // and the vector where we are
        sf::Vector2f direction = next->position - current->position;
        // This displacement magnitude may be more/less than the length of the limb, so adjust
        // the magnitude to the limb length.
        setMagnitude(direction, current->length);
        // use the displacement vector relative to the next position to determine the new
        // location for the current position.
        current->position = next->position - direction;
        next = current;
    }
}

void Limb::FabrikBackward() {
    EndEffector* prev = segments[0];
    prev->position = root;
    for (int i = 1; i < segments.size(); i++) {
        EndEffector* current = segments[i];
        sf::Vector2f direction = current->position - prev->position;
        setMagnitude(direction, prev->length);
        current->position = prev->position + direction;
        prev = current;
    }
}

void DrawLine(sf::Vector2f start, sf::Vector2f end, float thickness, sf::RenderWindow& window) {
    // draw a retangle of distance d and rotate it
    float angle_radians =  atan2(end.y - start.y, end.x - start.x);
    float distance = sqrt(pow(end.x-start.x,2) + pow(end.y-start.y,2));
    sf::RectangleShape line({distance, thickness});
    line.setPosition({start.x - thickness/2, start.y});
    line.setRotation(sf::radians(angle_radians));
    window.draw(line);
}

void setMagnitude(sf::Vector2f& vec, float newMagnitude) {
    float currentMagnitude = std::sqrt(vec.x * vec.x + vec.y * vec.y);
    if (currentMagnitude != 0) { // Prevent division by zero
        vec.x = (vec.x / currentMagnitude) * newMagnitude;
        vec.y = (vec.y / currentMagnitude) * newMagnitude;
    } else {
        // Handle the case of a zero vector if necessary
        // For example, you might set a default direction or do nothing
        vec.x = 0;
        vec.y = 0;
    }
}


