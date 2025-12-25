#pragma once
#include <QObject>
#include <QString>
#include <vector>
#include <memory>
#include <functional>

class GameEngine;
class Player;

class Card : public QObject {
    Q_OBJECT
public:
    enum class Type { Minion, Spell, Weapon, HeroPower };
    enum class Rarity { Free, Common, Rare, Epic, Legendary };
    enum class Tribe { None, Beast, Mech, Murloc, Dragon, Pirate, Demon, Totem, Elemental };
    
    struct Keywords {
        bool taunt = false;      // Провокация
        bool charge = false;     // Заряд
        bool rush = false;       // Стремительность
        bool divineShield = false; // Божественный щит
        bool lifesteal = false;  // Вампиризм
        bool poisonous = false;  // Ядовитость
        bool windfury = false;   // Порыв ветра
        bool battlecry = false;  // Боевой клич
        bool deathrattle = false;// Предсмертный хрип
        bool stealth = false;    // Незаметность
        bool spellDamage = false;// Усиление заклинаний
        bool overload = false;   // Перегрузка
        bool discover = false;   // Обнаружение
        bool echo = false;       // Эхо
        bool magnetic = false;   // Магнетизм
        bool reborn = false;     // Возрождение
        bool outcast = false;    // Изгой
        bool frenzy = false;     // Бешенство
        bool corrupt = false;    // Осквернение
        bool freeze = false;     // Заморозка
        bool immune = false;     // Неуязвимость
        bool megaWindfury = false; // Мега-порыв ветра
    };
    
    Card(const QString& id, const QString& name, int cost, 
         Type type, Rarity rarity, Tribe tribe = Tribe::None);
    virtual ~Card() = default;
    
    [[nodiscard]] virtual bool canPlay(const class GameState& state) const;
    virtual void play(GameEngine& engine, Player& player) = 0;
    virtual QString getDescription() const;
    
    // Геттеры
    [[nodiscard]] QString getId() const noexcept { return id_; }
    [[nodiscard]] QString getName() const noexcept { return name_; }
    [[nodiscard]] int getCost() const noexcept { return cost_; }
    [[nodiscard]] Type getType() const noexcept { return type_; }
    [[nodiscard]] Rarity getRarity() const noexcept { return rarity_; }
    [[nodiscard]] Tribe getTribe() const noexcept { return tribe_; }
    [[nodiscard]] Keywords getKeywords() const noexcept { return keywords_; }
    
    // Сеттеры ключевых слов
    void setTaunt(bool value) { keywords_.taunt = value; }
    void setCharge(bool value) { keywords_.charge = value; }
    void setDivineShield(bool value) { keywords_.divineShield = value; }
    // ... остальные сеттеры
    
protected:
    QString id_;
    QString name_;
    int cost_;
    Type type_;
    Rarity rarity_;
    Tribe tribe_;
    Keywords keywords_;
    
    // Вспомогательные методы
    [[nodiscard]] virtual QString generateDescription() const;
};

using CardPtr = std::shared_ptr<Card>;