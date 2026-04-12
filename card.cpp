#include "Card.hpp"

Card::Card() : value(-1), state(CardState::hidden) {
}

void Card::setValue(int v) {
    value = v;
}

int Card::getValue() const {
    return value;
}

void Card::reveal() {
    if (state != CardState::matched) {
        state = CardState::revealed;
    }
}

void Card::hide() {
    if (state != CardState::matched) {
        state = CardState::hidden;
    }
}

void Card::match() {
    state = CardState::matched;
}

bool Card::isMatched() const {
    return state == CardState::matched;
}

bool Card::isRevealed() const {
    return state == CardState::revealed;
}

CardState Card::getState() const {
    return state;
}