#pragma once
#include "Card.hpp"
#include <vector>
#include <deque>
#include <memory>

class Player : public QObject {
    Q_OBJECT
public:
    Player(const QString& name, int maxHealth = 30);
    
    // Управление здоровьем
    void takeDamage(int amount);
    void heal(int amount);
    void setArmor(int armor);
    [[nodiscard]] bool isDead() const { return health_ <= 0; }
    
    // Управление маной
    bool spendMana(int amount);
    void refreshMana();
    void increaseMaxMana();
    
    // Управление картами
    void drawCard(int count = 1);
    bool playCard(int handIndex, const QPoint& boardPosition = QPoint());
    void addToHand(const CardPtr& card);
    void removeFromHand(int index);
    
    // Управление существующими юнитами
    void summonMinion(const MinionPtr& minion, const QPoint& position);
    MinionPtr getMinionAt(const QPoint& position) const;
    void removeMinion(const QPoint& position);
    
    // Геттеры
    [[nodiscard]] QString getName() const { return name_; }
    [[nodiscard]] int getHealth() const { return health_; }
    [[nodiscard]] int getMaxHealth() const { return maxHealth_; }
    [[nodiscard]] int getArmor() const { return armor_; }
    [[nodiscard]] int getMana() const { return mana_; }
    [[nodiscard]] int getMaxMana() const { return maxMana_; }
    [[nodiscard]] const std::vector<CardPtr>& getHand() const { return hand_; }
    [[nodiscard]] const std::deque<CardPtr>& getDeck() const { return deck_; }
    [[nodiscard]] const std::vector<std::pair<QPoint, MinionPtr>>& getBoard() const { return board_; }
    
    // Статистика
    [[nodiscard]] int cardsPlayedThisTurn() const { return cardsPlayedThisTurn_; }
    [[nodiscard]] int minionsKilledThisGame() const { return minionsKilled_; }
    
signals:
    void healthChanged(int newHealth);
    void manaChanged(int current, int max);
    void cardDrawn(const CardPtr& card);
    void cardPlayed(const CardPtr& card);
    void minionSummoned(const MinionPtr& minion, const QPoint& position);
    void minionDied(const MinionPtr& minion);
    
private:
    QString name_;
    int health_;
    int maxHealth_;
    int armor_ = 0;
    int mana_ = 0;
    int maxMana_ = 0;
    int overloadedMana_ = 0; // Заблокированная мана следующего хода
    
    // Карты
    std::deque<CardPtr> deck_;          // Колода
    std::vector<CardPtr> hand_;         // Рука (до 10 карт, но можно больше)
    std::vector<CardPtr> graveyard_;    // Кладбище
    
    // Поле
    std::vector<std::pair<QPoint, MinionPtr>> board_; // Позиция -> миньон
    
    // Статистика
    int cardsPlayedThisTurn_ = 0;
    int minionsKilled_ = 0;
    int heroesKilled_ = 0;
    
    // Приватные методы
    void shuffleDeck();
    void millCard(); // Сброс карты при переполнении руки
};