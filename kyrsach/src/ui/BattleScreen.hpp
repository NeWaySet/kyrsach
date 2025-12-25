#pragma once
#include <QMainWindow>
#include <memory>
#include "GameEngine.hpp"
#include "HandWidget.hpp"

class GameBoardWidget;
class ConnectionDialog;
class QLabel;
class QPushButton;
class QProgressBar;

class BattleScreen : public QMainWindow {
    Q_OBJECT
public:
    explicit BattleScreen(QWidget* parent = nullptr);
    ~BattleScreen();
    
    void startGame(const QString& playerName, const QString& opponentName,
                   int playerHealth, int opponentHealth);
    
public slots:
    void onCardPlayed(int playerId, const CardPtr& card, const QPoint& position);
    void onMinionAttacked(const MinionPtr& attacker, const MinionPtr& target);
    void onGameStateChanged(GameEngine::GameState state);
    void onGameOver(int winnerId);
    void onNetworkDataReceived(const QByteArray& data);
    void onConnected(const QString& peerName);
    void onDisconnected();
    
private slots:
    void onEndTurnClicked();
    void onConcedeClicked();
    void onSkipPhaseClicked();
    void onCardClicked(const CardPtr& card);
    void onCardDoubleClicked(const CardPtr& card);
    void onMinionClicked(const MinionPtr& minion, const QPoint& position);
    
private:
    // Игровые компоненты
    std::unique_ptr<GameEngine> gameEngine_;
    std::unique_ptr<BluetoothManager> bluetoothManager_;
    
    // Виджеты
    GameBoardWidget* boardWidget_;
    HandWidget* playerHandWidget_;
    HandWidget* opponentHandWidget_;
    QLabel* playerHealthLabel_;
    QLabel* opponentHealthLabel_;
    QLabel* playerManaLabel_;
    QLabel* opponentManaLabel_;
    QLabel* turnLabel_;
    QLabel* phaseLabel_;
    QProgressBar* playerHealthBar_;
    QProgressBar* opponentHealthBar_;
    QPushButton* endTurnButton_;
    QPushButton* concedeButton_;
    QPushButton* skipPhaseButton_;
    QLabel* logLabel_;
    
    // Диалоги
    ConnectionDialog* connectionDialog_;
    
    // Состояние UI
    CardPtr selectedCard_;
    MinionPtr selectedMinion_;
    bool isPlayerTurn_ = false;
    
    // Приватные методы
    void setupUi();
    void setupConnections();
    void updateUI();
    void updatePlayerInfo();
    void updateOpponentInfo();
    void updateTurnInfo();
    void addLogMessage(const QString& message);
    
    // Сетевые методы
    void sendCommand(CommandType type, const QByteArray& data);
    void processNetworkCommand(const QByteArray& data);
    
    // Вспомогательные
    void showWinnerDialog(int winnerId);
    void showErrorDialog(const QString& error);
};