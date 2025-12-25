#pragma once
#include <QObject>
#include <memory>
#include <random>
#include "Player.hpp"
#include "GameBoard.hpp"
#include "GameState.hpp"
#include "PhaseSkipSystem.hpp"

class BluetoothManager;

class GameEngine : public QObject {
    Q_OBJECT
public:
    enum class GameState {
        MainMenu,
        Connecting,
        DeckSelection,
        HeroSelection,
        Mulligan,       // Выбор стартовой руки
        Player1Turn,
        Player2Turn,
        AttackPhase,
        GameOver
    };
    Q_ENUM(GameState)
    
    GameEngine();
    ~GameEngine();
    
    // Управление игрой
    void startGame(int player1Health, int player2Health, uint32_t seed = 0);
    void endGame(int winnerId);
    void concede(int playerId);
    
    // Игровые действия
    bool playCard(int playerId, int cardIndex, const QPoint& position);
    bool attack(int attackerPlayerId, const QPoint& attackerPos, const QPoint& targetPos);
    bool endTurn(int playerId);
    bool useHeroPower(int playerId);
    
    // Система пропуска
    void voteToSkipPhase(int playerId, PhaseSkipSystem::PhaseType phase, bool ready);
    
    // Геттеры
    [[nodiscard]] GameState getState() const { return state_; }
    [[nodiscard]] Player* getPlayer(int id) const;
    [[nodiscard]] Player* getCurrentPlayer() const;
    [[nodiscard]] Player* getOpponent(int playerId) const;
    [[nodiscard]] const GameBoard& getBoard() const { return *board_; }
    [[nodiscard]] int getTurnNumber() const { return turnNumber_; }
    
    // Сеттеры
    void setNetworkManager(BluetoothManager* manager) { networkManager_ = manager; }
    
signals:
    void gameStateChanged(GameState newState);
    void turnChanged(int playerId);
    void cardPlayed(int playerId, const CardPtr& card, const QPoint& position);
    void minionAttacked(const MinionPtr& attacker, const MinionPtr& target);
    void heroAttacked(int playerId, int damage);
    void playerDefeated(int playerId);
    void gameOver(int winnerId);
    void errorOccurred(const QString& error);
    
public slots:
    void processNetworkCommand(const QByteArray& data);
    
private:
    // Состояние игры
    GameState state_ = GameState::MainMenu;
    std::unique_ptr<Player> player1_;
    std::unique_ptr<Player> player2_;
    std::unique_ptr<GameBoard> board_;
    std::unique_ptr<PhaseSkipSystem> skipSystem_;
    
    // Текущий ход
    int currentPlayerId_ = 1;
    int turnNumber_ = 0;
    
    // Сеть
    BluetoothManager* networkManager_ = nullptr;
    
    // RNG
    std::mt19937 rng_;
    
    // Приватные методы
    void startTurn(int playerId);
    void processAttackPhase();
    void processDeaths();
    void checkGameOver();
    
    // Сетевые методы
    void sendGameState();
    void validateAndApplyCommand(const QByteArray& data);
    
    // Вспомогательные
    [[nodiscard]] bool isValidPlay(int playerId, const CardPtr& card, const QPoint& position) const;
    [[nodiscard]] bool isValidAttack(int attackerPlayerId, const QPoint& attackerPos, const QPoint& targetPos) const;
};