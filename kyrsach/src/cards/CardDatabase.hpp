#pragma once
#include <vector>
#include <memory>
#include "Card.hpp"
#include "Minion.hpp"
#include "Spell.hpp"

// База данных карт (хардкод для MVP, позже загружать из JSON)
class CardDatabase {
public:
    static CardDatabase& instance();
    
    void initialize();
    
    // Получение карт
    [[nodiscard]] std::vector<CardPtr> getAllCards() const;
    [[nodiscard]] std::vector<CardPtr> getCardsByRarity(Card::Rarity rarity) const;
    [[nodiscard]] std::vector<CardPtr> getCardsByType(Card::Type type) const;
    [[nodiscard]] std::vector<CardPtr> getCardsByTribe(Card::Tribe tribe) const;
    [[nodiscard]] CardPtr getCardById(const QString& id) const;
    
    // Предустановленные колоды
    [[nodiscard]] std::vector<CardPtr> getStarterMageDeck() const;
    [[nodiscard]] std::vector<CardPtr> getStarterWarriorDeck() const;
    [[nodiscard]] std::vector<CardPtr> getStarterPriestDeck() const;
    [[nodiscard]] std::vector<CardPtr> getStarterRogueDeck() const;
    
private:
    CardDatabase() = default;
    ~CardDatabase() = default;
    
    // Запрет копирования
    CardDatabase(const CardDatabase&) = delete;
    CardDatabase& operator=(const CardDatabase&) = delete;
    
    // Инициализация карт
    void initializeNeutralCards();
    void initializeMageCards();
    void initializeWarriorCards();
    void initializePriestCards();
    void initializeRogueCards();
    
    // Хранилище
    std::vector<CardPtr> allCards_;
    
    // Вспомогательные методы
    template<typename T, typename... Args>
    CardPtr createAndStoreCard(Args&&... args) {
        auto card = std::make_shared<T>(std::forward<Args>(args)...);
        allCards_.push_back(card);
        return card;
    }
};