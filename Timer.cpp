#include "Timer.h"

Timer::Timer(float limit)
{
    this->limit = limit;
}

void Timer::start()
{
    clock.restart();
}

void Timer::reset()
{
    clock.restart();
}

float Timer::getElapsed() const
{
    return clock.getElapsedTime().asSeconds();
}

float Timer::getRemaining() const
{
    if (limit == 0)
        return 0;

    float remaining = limit - getElapsed();
    return (remaining > 0) ? remaining : 0;
}

bool Timer::isTimeUp() const
{
    if (limit == 0)
        return false;

    return getElapsed() >= limit;
}