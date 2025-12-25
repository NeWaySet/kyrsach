#pragma once
#include "Card.hpp"
#include <variant>
#include <vector>

// Эффекты заклинаний
struct DamageEffect {
    int amount;
    enum class TargetType { Any, Minion, Hero, Random, All } target;
    bool canTargetFriendly = false;
};

struct HealEffect {
    int amount;
    enum class TargetType { Any, Minion, Hero } target;
};

struct SummonEffect {
    QString minionId;
    int count = 1;
    bool withTaunt = false;
    bool withRush = false;
};

struct DrawEffect {
    int count = 1;
    bool fromDeck = true;
};

struct BuffEffect {
    int attackBonus;
    int healthBonus;
    bool permanent = true;
};

using SpellEffect = std::variant<
    DamageEffect,
    HealEffect,
    SummonEffect,
    DrawEffect,
    BuffEffect,
    std::function<void(class GameEngine&, class Player&)> // Кастомный эффект
>;

class Spell : public Card {
    Q_OBJECT
public:
    Spell(const QString& id, const QString& name, int cost, 
          Rarity rarity, const std::vector<SpellEffect>& effects);
    
    void play(GameEngine& engine, Player& player) override;
    [[nodiscard]] bool canPlay(const GameState& state) const override;
    
private:
    std::vector<SpellEffect> effects_;
    
    // Обработчики эффектов
    void applyDamageEffect(const DamageEffect& effect, GameEngine& engine, Player& caster);
    void applyHealEffect(const HealEffect& effect, GameEngine& engine, Player& caster);
    void applySummonEffect(const SummonEffect& effect, GameEngine& engine, Player& caster);
    void applyDrawEffect(const DrawEffect& effect, Player& caster);
    void applyBuffEffect(const BuffEffect& effect, GameEngine& engine, Player& caster);
    
    QString generateDescription() const override;
};

using SpellPtr = std::shared_ptr<Spell>;