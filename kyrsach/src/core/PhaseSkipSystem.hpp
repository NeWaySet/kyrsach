#pragma once
#include <QObject>
#include <array>
#include <chrono>
#include <shared_mutex>

class PhaseSkipSystem : public QObject {
    Q_OBJECT
public:
    enum class PhaseType : uint8_t {
        StartTurn = 0,    // Начало хода (анимации)
        MainPhase = 1,    // Основная фаза
        AttackPhase = 2,  // Фаза атаки
        EndTurn = 3       // Конец хода
    };
    
    PhaseSkipSystem();
    
    // Голосование за пропуск
    void setPlayerReady(int playerId, PhaseType phase, bool ready);
    [[nodiscard]] bool isPlayerReady(int playerId, PhaseType phase) const;
    [[nodiscard]] bool allPlayersReady(PhaseType phase) const;
    
    // Сброс состояний
    void resetForPhase(PhaseType phase);
    void resetAll();
    
    // Таймауты
    void setAutoSkipEnabled(bool enabled) { autoSkipEnabled_ = enabled; }
    void setAutoSkipTimeout(int ms) { autoSkipTimeout_ = ms; }
    [[nodiscard]] bool shouldAutoSkip(PhaseType phase) const;
    
    // Геттеры
    [[nodiscard]] PhaseType getCurrentPhase() const { return currentPhase_; }
    
signals:
    void skipReady(PhaseType phase);
    void playerVoteChanged(int playerId, PhaseType phase, bool ready);
    void autoSkipTriggered(PhaseType phase);
    
public slots:
    void setCurrentPhase(PhaseType phase);
    
private:
    struct PhaseVote {
        std::array<bool, 2> ready{false, false}; // Для 2 игроков
        std::chrono::steady_clock::time_point firstVoteTime;
        bool autoSkipTriggered = false;
    };
    
    std::array<PhaseVote, 4> votes_; // Для каждого типа фазы
    PhaseType currentPhase_ = PhaseType::StartTurn;
    mutable std::shared_mutex mutex_;
    
    // Настройки
    bool autoSkipEnabled_ = true;
    int autoSkipTimeout_ = 5000; // 5 секунд
};