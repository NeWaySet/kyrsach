#include "GameEngine.hpp"
#include "network/BluetoothManager.hpp"
#include "cards/CardDatabase.hpp"
#include <QTimer>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

GameEngine::GameEngine() 
    : board_(std::make_unique<GameBoard>())
    , skipSystem_(std::make_unique<PhaseSkipSystem>()) {
    
    // Инициализация RNG
    std::random_device rd;
    rng_.seed(rd());
    
    // Подключение сигналов системы пропуска
    connect(skipSystem_.get(), &PhaseSkipSystem::skipReady,
            this, &GameEngine::onSkipReady);
}

void GameEngine::startGame(int player1Health, int player2Health, uint32_t seed) {
    if (seed != 0) {
        rng_.seed(seed);
    }
    
    player1_ = std::make_unique<Player>("Player 1", player1Health);
    player2_ = std::make_unique<Player>("Player 2", player2Health);
    
    // Загрузка стартовых колод
    auto mageDeck = CardDatabase::instance().getStarterMageDeck();
    auto warriorDeck = CardDatabase::instance().getStarterWarriorDeck();
    
    // Перемешивание колод
    std::shuffle(mageDeck.begin(), mageDeck.end(), rng_);
    std::shuffle(warriorDeck.begin(), warriorDeck.end(), rng_);
    
    // TODO: Инициализация колод игроков
    
    state_ = GameState::Mulligan;
    currentPlayerId_ = 1;
    turnNumber_ = 0;
    
    emit gameStateChanged(state_);
    
    // Стартовые карты в руку
    QTimer::singleShot(1000, this, [this]() {
        startTurn(1);
    });
}

void GameEngine::startTurn(int playerId) {
    currentPlayerId_ = playerId;
    turnNumber_++;
    
    Player* player = getPlayer(playerId);
    if (!player) return;
    
    // Восстановление маны
    player->refreshMana();
    
    // Взятие карты
    player->drawCard();
    
    // Сброс состояний пропуска
    skipSystem_->resetAll();
    skipSystem_->setCurrentPhase(PhaseSkipSystem::PhaseType::StartTurn);
    
    state_ = (playerId == 1) ? GameState::Player1Turn : GameState::Player2Turn;
    
    emit gameStateChanged(state_);
    emit turnChanged(playerId);
    
    // Автоматический пропуск фазы начала, если оба готовы
    QTimer::singleShot(100, this, [this, playerId]() {
        skipSystem_->setPlayerReady(playerId, 
            PhaseSkipSystem::PhaseType::StartTurn, true);
    });
}

bool GameEngine::playCard(int playerId, int cardIndex, const QPoint& position) {
    if (state_ != GameState::Player1Turn && state_ != GameState::Player2Turn) {
        return false;
    }
    
    if (currentPlayerId_ != playerId) {
        return false;
    }
    
    Player* player = getPlayer(playerId);
    if (!player) return false;
    
    // Получение карты из руки
    auto& hand = const_cast<std::vector<CardPtr>&>(player->getHand());
    if (cardIndex < 0 || cardIndex >= static_cast<int>(hand.size())) {
        return false;
    }
    
    CardPtr card = hand[cardIndex];
    if (!card) return false;
    
    // Проверка возможности розыгрыша
    if (!isValidPlay(playerId, card, position)) {
        return false;
    }
    
    // Трата маны
    if (!player->spendMana(card->getCost())) {
        return false;
    }
    
    // Розыгрыш карты
    card->play(*this, *player);
    
    // Удаление карты из руки
    player->removeFromHand(cardIndex);
    
    // Сигнал о розыгрыше
    emit cardPlayed(playerId, card, position);
    
    // Отправка по сети
    if (networkManager_) {
        PlayCardCommand cmd{playerId, cardIndex, position.x(), position.y()};
        QByteArray data = GameProtocol::serializePlayCard(cmd);
        networkManager_->sendData(GameProtocol::createPacket(
            CommandType::PlayCard, data));
    }
    
    return true;
}

void GameEngine::voteToSkipPhase(int playerId, PhaseSkipSystem::PhaseType phase, bool ready) {
    skipSystem_->setPlayerReady(playerId, phase, ready);
}

void GameEngine::onSkipReady(PhaseSkipSystem::PhaseType phase) {
    switch (phase) {
    case PhaseSkipSystem::PhaseType::StartTurn:
        // Переход к основной фазе
        skipSystem_->setCurrentPhase(PhaseSkipSystem::PhaseType::MainPhase);
        break;
        
    case PhaseSkipSystem::PhaseType::MainPhase:
        // Переход к фазе атаки
        state_ = GameState::AttackPhase;
        emit gameStateChanged(state_);
        skipSystem_->setCurrentPhase(PhaseSkipSystem::PhaseType::AttackPhase);
        processAttackPhase();
        break;
        
    case PhaseSkipSystem::PhaseType::AttackPhase:
        // Завершение хода
        endTurn(currentPlayerId_);
        break;
        
    case PhaseSkipSystem::PhaseType::EndTurn:
        // Начало хода следующего игрока
        startTurn(currentPlayerId_ == 1 ? 2 : 1);
        break;
    }
}

void GameEngine::processAttackPhase() {
    // Автоматическая атака всех доступных миньонов
    Player* currentPlayer = getCurrentPlayer();
    Player* opponent = getOpponent(currentPlayerId_);
    
    if (!currentPlayer || !opponent) return;
    
    // Получение всех миньонов текущего игрока
    auto minionPositions = board_->getMinionPositions(currentPlayerId_);
    
    for (const auto& [x, y] : minionPositions) {
        auto minion = board_->getMinionAt(x, y);
        if (!minion || !minion->canAttack()) continue;
        
        // Поиск целей для атаки
        auto targets = board_->findValidAttackTargets(x, y);
        if (targets.empty()) continue;
        
        // Выбор случайной цели
        std::uniform_int_distribution<> dist(0, targets.size() - 1);
        auto [targetX, targetY] = targets[dist(rng_)];
        
        // Атака
        auto targetMinion = board_->getMinionAt(targetX, targetY);
        if (targetMinion) {
            minion->attack(*targetMinion);
            emit minionAttacked(minion, targetMinion);
        }
    }
    
    // Переход к фазе конца хода
    skipSystem_->setCurrentPhase(PhaseSkipSystem::PhaseType::EndTurn);
    skipSystem_->setPlayerReady(currentPlayerId_,
        PhaseSkipSystem::PhaseType::EndTurn, true);
}