#pragma once
#include <QObject>
#include <vector>
#include <memory>
#include "Minion.hpp"

class GameBoard : public QObject {
    Q_OBJECT
public:
    static constexpr int WIDTH = 7;
    static constexpr int HEIGHT = 2; // 2 ряда для каждого игрока
    
    struct Cell {
        bool occupied = false;
        MinionPtr minion;
        int playerId = -1;
    };
    
    GameBoard();
    
    // Размещение юнитов
    bool placeMinion(int playerId, const MinionPtr& minion, int x, int y);
    bool moveMinion(int fromX, int fromY, int toX, int toY);
    bool removeMinion(int x, int y);
    
    // Проверки
    [[nodiscard]] bool isValidPosition(int x, int y, int playerId) const;
    [[nodiscard]] bool isCellOccupied(int x, int y) const;
    [[nodiscard]] bool canAttack(int attackerX, int attackerY, int targetX, int targetY) const;
    
    // Поиск целей
    std::vector<std::pair<int, int>> findTauntMinions(int enemyPlayerId) const;
    std::vector<std::pair<int, int>> findValidAttackTargets(int attackerX, int attackerY) const;
    std::vector<std::pair<int, int>> findAdjacentCells(int x, int y) const;
    
    // Геттеры
    [[nodiscard]] const Cell& getCell(int x, int y) const { return board_[y][x]; }
    [[nodiscard]] MinionPtr getMinionAt(int x, int y) const;
    [[nodiscard]] int getMinionCount(int playerId) const;
    [[nodiscard]] std::vector<std::pair<int, int>> getMinionPositions(int playerId) const;
    
    // Очистка
    void clear();
    
signals:
    void boardChanged();
    void minionPlaced(const MinionPtr& minion, int x, int y);
    void minionMoved(int fromX, int fromY, int toX, int toY);
    void minionRemoved(int x, int y);
    
private:
    std::vector<std::vector<Cell>> board_;
    
    // Вспомогательные методы
    [[nodiscard]] bool isInBounds(int x, int y) const;
    [[nodiscard]] bool isPlayerSide(int y, int playerId) const;
    [[nodiscard]] int getDistance(int x1, int y1, int x2, int y2) const;
};