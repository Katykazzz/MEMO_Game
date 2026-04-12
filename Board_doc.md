# Класс Board

## Поля
- `grid[8][8]` — статический массив карточек
- `rows`, `cols` — реальный размер поля

## Публичные методы

### Конструктор
`Board(int r, int c)` — создаёт поле r×c

### Геттеры
- `getRows()`, `getCols()`
- `getCardState(row, col)`
- `getCardValue(row, col)`

### Игровые методы
- `generatePairs()` — создаёт перемешанные пары
- `revealCard(row, col)` — открывает карточку
- `hideCard(row, col)` — закрывает карточку
- `removePair(r1,c1,r2,c2)` — удаляет пару
- `checkMatch(r1,c1,r2,c2)` — проверяет совпадение
- `allPairsFound()` — проверка окончания игры

### Для таймера и подсказок
- `getRevealedCount()` — сколько открыто
- `forceHideAllRevealed()` — закрыть все открытые
- `findAnyRemainingPair(...)` — найти любую пару для подсказки
