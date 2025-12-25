#pragma once
#include <QObject>
#include <QBluetoothDeviceDiscoveryAgent>
#include <QBluetoothServer>
#include <QBluetoothSocket>
#include <memory>

class BluetoothManager : public QObject {
    Q_OBJECT
public:
    enum class Role { None, Host, Client };
    
    BluetoothManager(QObject* parent = nullptr);
    ~BluetoothManager();
    
    // Поиск и подключение
    void startDiscovery();
    void stopDiscovery();
    void createServer();
    void connectToDevice(const QBluetoothAddress& address);
    void disconnect();
    
    // Отправка данных
    void sendData(const QByteArray& data);
    
    // Геттеры
    [[nodiscard]] Role getRole() const { return role_; }
    [[nodiscard]] bool isConnected() const { return socket_ && socket_->state() == QBluetoothSocket::ConnectedState; }
    [[nodiscard]] QString getPeerName() const;
    
signals:
    void discoveryStarted();
    void discoveryFinished();
    void deviceDiscovered(const QString& name, const QString& address);
    void connected(const QString& peerName);
    void disconnected();
    void dataReceived(const QByteArray& data);
    void errorOccurred(const QString& error);
    
private slots:
    void onDeviceDiscovered(const QBluetoothDeviceInfo& device);
    void onDiscoveryFinished();
    void onServerNewConnection();
    void onSocketConnected();
    void onSocketDisconnected();
    void onSocketReadyRead();
    void onSocketError(QBluetoothSocket::SocketError error);
    
private:
    Role role_ = Role::None;
    std::unique_ptr<QBluetoothDeviceDiscoveryAgent> discoveryAgent_;
    std::unique_ptr<QBluetoothServer> server_;
    std::unique_ptr<QBluetoothSocket> socket_;
    QBluetoothAddress peerAddress_;
    QString peerName_;
    
    void cleanup();
};