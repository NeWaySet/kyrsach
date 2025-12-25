#pragma once
#include <QWidget>
#include <QScrollArea>
#include <QHBoxLayout>
#include <vector>
#include <memory>
#include "Card.hpp"

class CardWidget;

class HandWidget : public QWidget {
    Q_OBJECT
public:
    explicit HandWidget(QWidget* parent = nullptr);
    ~HandWidget();
    
    // Управление картами
    void addCard(const CardPtr& card);
    void removeCard(const QString& cardId);
    void clear();
    void updateCardPositions();
    
    // Настройки
    void setCardSize(int width, int height);
    void setSpacing(int spacing);
    void setMaxVisibleCards(int count) { maxVisibleCards_ = count; }
    
    // Геттеры
    [[nodiscard]] int cardCount() const { return cards_.size(); }
    [[nodiscard]] CardPtr getCardAt(int index) const;
    [[nodiscard]] CardWidget* getCardWidget(const QString& cardId) const;
    
    // Визуальные эффекты
    void highlightPlayableCards(int availableMana);
    void clearHighlights();
    
signals:
    void cardClicked(const CardPtr& card);
    void cardDoubleClicked(const CardPtr& card);
    void cardDragStarted(const CardPtr& card, const QPoint& pos);
    void cardHoverEnter(const CardPtr& card);
    void cardHoverLeave(const CardPtr& card);
    
protected:
    void resizeEvent(QResizeEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    
private slots:
    void onCardClicked();
    void onCardDoubleClicked();
    void onCardHoverEnter();
    void onCardHoverLeave();
    
private:
    // Виджеты
    QScrollArea* scrollArea_;
    QWidget* scrollWidget_;
    QHBoxLayout* cardsLayout_;
    
    // Данные
    std::vector<CardWidget*> cardWidgets_;
    std::vector<CardPtr> cards_;
    
    // Настройки
    int cardWidth_ = 100;
    int cardHeight_ = 140;
    int cardSpacing_ = 5;
    int maxVisibleCards_ = 10;
    bool cardsSelectable_ = true;
    
    // Приватные методы
    void setupUi();
    void adjustScrollArea();
    CardWidget* createCardWidget(const CardPtr& card);
    void removeCardWidget(CardWidget* widget);
    
    // Эффекты
    void applyCardHighlight(CardWidget* widget, bool playable);
};