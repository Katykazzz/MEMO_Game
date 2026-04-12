#include <iostream>
#include <locale.h>
#include <conio.h>
#include <string>
#include "Board.hpp"

using namespace std;

void showBoard(Board& board) {
    cout << "\n ";
    for (int j = 0; j < board.getCols(); j++) {
        cout << " " << j << " ";
    }
    cout << endl;
    for (int i = 0; i < board.getRows(); i++) {
        cout << i << " ";
        for (int j = 0; j < board.getCols(); j++) {
            if (board.getCardState(i, j) == CardState::revealed) {
                cout << "[" << board.getCardValue(i, j) << "]";
            }
            else if (board.getCardState(i, j) == CardState::matched) {
                cout << " . ";
            }
            else {
                cout << "[?]";
            }
        }
        cout << endl;
    }
    cout << endl;
}
void showStats(int moves, int pairsFound, int totalPairs) {
    cout << "=== СТАТИСТИКА ===" << endl;
    cout << "Ходов сделано: " << moves << endl;
    cout << "Найдено пар: " << pairsFound << " из " << totalPairs << endl;
    cout << "==================" << endl;
}
bool checkWin(Board& board, int totalPairs) {
    if (board.allPairsFound()) {
        cout << "\n****************************************" << endl;
        cout << "*                                      *" << endl;
        cout << "*            ПОБЕДА!!!                 *" << endl;
        cout << "*     Вы нашли все пары!               *" << endl;
        cout << "*                                      *" << endl;
        cout << "****************************************" << endl;
        return true;
    }
    return false;
}

int main() {
    setlocale(LC_ALL, "Rus");

    cout << "========================================" << endl;
    cout << "||        ИГРА МЕМО (Найди пару)      ||" << endl;
    cout << "========================================" << endl;
    cout << "Правила:" << endl;
    cout << "- Вводите координаты карточек (строка и столбец)" << endl;
    cout << "- Например: 0 0 - первая карточка, 0 1 - вторая" << endl;
    cout << "- Нажмите q для выхода из игры" << endl;
    cout << "========================================\n" << endl;

    int level;
    cout << "Выберите уровень сложности:" << endl;
    cout << "1 - ЛЁГКИЙ" << endl;
    cout << "2 - СРЕДНИЙ" << endl;
    cout << "3 - СЛОЖНЫЙ" << endl;
    cout << "Ваш выбор: ";
    cin >> level;
    
    int rows, cols;
    switch (level) {
    case 1: {
        rows = 4;
        cols = 4;
        break;
    }
    case 2: {
        rows = 6;
        cols = 6;
        break;
    }
    case 3: {
        rows = 8;
        cols = 8;
        break;
    }
    default: {
        cout<< "Неверный выбор. Запускаем лёгкий уровень." << endl;
        rows = 4; cols = 4;
    }
    }
    Board board(rows, cols);
    board.generatePairs();
    int totalPairs = (rows * cols) / 2;
    int moves = 0;
    int pairsFound = 0;
    int firstRow, firstCol = -1;
    bool waitingForSecond = false;

    while (true) {
        system("cls");
        showBoard(board);
        showStats(moves, pairsFound, totalPairs);
        if (waitingForSecond) {
            cout << "Выберите ВТОРУЮ карточку (или q для выхода): ";
        }
        else {
            cout << "Выберите ПЕРВУЮ карточку (или q для выхода): ";
        }

        string input;
        cin >> input;

        if (input == "q" || input == "Q") {
            cout << "До свидания!" << endl;
            break;
        }

        int row, col;
        try {
            row = stoi(input);
            cin >> col;
        }
        catch (...) {
            cout << "Ошибка ввода! Введите два числа через пробел." << endl;
            system("pause");
            continue;
        }

        // Проверка корректности координат
        if (row < 0 || row >= rows || col < 0 || col >= cols) {
            cout << "Неверные координаты! Попробуйте снова." << endl;
            system("pause");
            continue;
        }

        // Проверка, можно ли открыть карточку
        if (board.getCardState(row, col) != CardState::hidden) {
            cout << "Эту карточку уже нельзя открыть!" << endl;
            system("pause");
            continue;
        }

        if (!waitingForSecond) {
            // Первая карточка
            board.revealCard(row, col);
            firstRow = row;
            firstCol = col;
            waitingForSecond = true;
        }
        else {
            // Вторая карточка
            board.revealCard(row, col);
            moves++;

            // Проверяем совпадение
            if (board.checkMatch(firstRow, firstCol, row, col)) {
                cout << "\n*** СОВПАДЕНИЕ! ***" << endl;
                board.removePair(firstRow, firstCol, row, col);
                pairsFound++;

                // Проверяем победу
                if (checkWin(board, totalPairs)) {
                    showBoard(board);
                    cout << "Вы выиграли за " << moves << " ходов!" << endl;
                    cout << "Нажмите любую клавишу для выхода...";
                    _getch();
                    break;
                }
            }
            else {
                cout << "\n*** НЕ СОВПАДАЕТ! ***" << endl;
                cout << "Запомните эти карточки!" << endl;

                // Показываем несовпавшие карточки на секунду
                showBoard(board);
                cout << "Карточки закроются через 2 секунды..." << endl;

                // Ждём 2 секунды (чтобы игрок запомнил)
                for (int i = 0; i < 2; i++) {
                    cout << ".";
                    // system("timeout 1 > nul");  // другой вариант
                }

                // Закрываем карточки
                board.hideCard(firstRow, firstCol);
                board.hideCard(row, col);
            }

            // Сбрасываем состояние
            waitingForSecond = false;
            firstRow = -1;
            firstCol = -1;

            cout << "Нажмите любую клавишу для продолжения...";
            _getch();
        }
    }

    return 0;
    
}