#pragma once
#include <SFML/System.hpp>

class Timer
{
private:
    sf::Clock clock;
    float limit; // лимит времени (сек)

public:
    Timer(float limit = 0.0f);

    void start();
    void reset();

    float getElapsed() const;
    float getRemaining() const;

    bool isTimeUp() const;
};