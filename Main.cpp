#include <iostream>

void testCard();
void testValidation();
void testBoard();
void testTimer();
void testHint();

int main()
{
    std::cout << "Starting tests...\n";

    testCard();
    testValidation();
    testBoard();
    testTimer();
    testHint();

    std::cout << "All tests passed \n";

    return 0;
}