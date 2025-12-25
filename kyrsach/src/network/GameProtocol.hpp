#pragma once
#include <QByteArray>
#include <vector>
#include <cstdint>
#include <optional>

#pragma pack(push, 1)
struct PacketHeader {
    uint16_t magic = 0xCCBB;     // Magic number
    uint8_t version = 1;
    uint8_t type;
    uint16_t size;
    uint32_t sequence;
    uint16_t checksum;
};
#pragma pack(pop)

// Типы команд
enum class CommandType : uint8_t {
    Hello = 0x01,           // Приветствие
    DeckSelect = 0x02,      // Выбор колоды и HP
    PlayCard = 0x03,        // Розыгрыш карты
    Attack = 0x04,          // Атака
    EndTurn = 0x05,         // Завершение хода
    ReadySkip = 0x06,       // Готовность пропустить
    StateSync = 0x07,       // Синхронизация состояния
    Concede = 0x08,         // Сдача
    ChatMessage = 0x09,     // Сообщение чата
    Ping = 0x0A,            // Пинг
    Pong = 0x0B             // Понг
};

// Структуры команд
struct HelloCommand {
    QString playerName;
    int version = 1;
};

struct PlayCardCommand {
    int playerId;
    int cardIndex;
    int positionX;
    int positionY;
};

struct AttackCommand {
    int attackerPlayerId;
    int attackerX;
    int attackerY;
    int targetX;
    int targetY;
};

struct SkipPhaseCommand {
    int playerId;
    uint8_t phaseType;
    bool ready;
};

class GameProtocol {
public:
    static QByteArray createPacket(CommandType type, const QByteArray& data, uint32_t sequence = 0);
    static std::optional<std::pair<CommandType, QByteArray>> parsePacket(const QByteArray& rawData);
    
    // Сериализация команд
    static QByteArray serializeHello(const HelloCommand& cmd);
    static QByteArray serializePlayCard(const PlayCardCommand& cmd);
    static QByteArray serializeAttack(const AttackCommand& cmd);
    static QByteArray serializeSkipPhase(const SkipPhaseCommand& cmd);
    static QByteArray serializeStateSync(const QByteArray& gameState);
    
    // Десериализация
    static std::optional<HelloCommand> deserializeHello(const QByteArray& data);
    static std::optional<PlayCardCommand> deserializePlayCard(const QByteArray& data);
    static std::optional<AttackCommand> deserializeAttack(const QByteArray& data);
    static std::optional<SkipPhaseCommand> deserializeSkipPhase(const QByteArray& data);
    
private:
    static uint16_t calculateChecksum(const char* data, size_t size);
    static bool validatePacket(const PacketHeader& header, const QByteArray& data);
};