#pragma once
#include "Card.hpp"
#include <QPoint>

class Minion : public Card {
    Q_OBJECT
public:
    Minion(const QString& id, const QString& name, int cost, 
           int attack, int health, Rarity rarity, Tribe tribe = Tribe::None);
    
    void play(GameEngine& engine, Player& player) override;
    [[nodiscard]] bool canPlay(const GameState& state) const override;
    
    // Боевые методы
    bool attack(Minion& target);
    bool attackHero(Player& target);
    void takeDamage(int damage);
    void heal(int amount);
    void destroy();
    
    // Статусы
    bool canAttack() const;
    bool isAlive() const;
    bool hasAttack() const { return attack_ > 0; }
    
    // Геттеры
    [[nodiscard]] int getAttack() const noexcept { return attack_; }
    [[nodiscard]] int getHealth() const noexcept { return health_; }
    [[nodiscard]] int getMaxHealth() const noexcept { return maxHealth_; }
    [[nodiscard]] QPoint getBoardPosition() const noexcept { return boardPosition_; }
    
    // Сеттеры
    void setAttack(int attack) { attack_ = attack; }
    void setHealth(int health) { health_ = health; }
    void setBoardPosition(const QPoint& pos) { boardPosition_ = pos; }
    
    // Модификаторы
    void buff(int attackDelta, int healthDelta);
    void silence(); // Снятие всех эффектов
    
private:
    int attack_;
    int health_;
    int maxHealth_;
    QPoint boardPosition_{-1, -1};
    int attacksThisTurn_ = 0;
    bool exhausted_ = true; // Усталость после атаки/появления
    bool frozen_ = false;   // Заморожен
    bool silenced_ = false; // Заглушен
    
    // Эффекты
    std::vector<std::function<void()>> deathrattles_;
    std::vector<std::function<void()>> battlecries_;
    
    QString generateDescription() const override;
};

using MinionPtr = std::shared_ptr<Minion>;