#ifndef CARD_HPP
#define CARD_HPP

enum class CardState {
    hidden,
    revealed,
    matched
};

class Card {
private:
    int value;
    CardState state;

public:
    Card();
    void setValue(int v);
    int getValue() const;
    void reveal();
    void hide();
    void match();
    bool isMatched() const;
    bool isRevealed() const;
    CardState getState() const;
};

#endif