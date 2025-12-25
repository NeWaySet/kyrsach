#include "HandWidget.hpp"
#include "ui/CardWidget.hpp"
#include <QScrollBar>
#include <QResizeEvent>
#include <QWheelEvent>
#include <QPropertyAnimation>
#include <QParallelAnimationGroup>

HandWidget::HandWidget(QWidget* parent) 
    : QWidget(parent) {
    setupUi();
}

void HandWidget::setupUi() {
    scrollArea_ = new QScrollArea(this);
    scrollArea_->setWidgetResizable(true);
    scrollArea_->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea_->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea_->setFrameStyle(QFrame::NoFrame);
    
    scrollWidget_ = new QWidget;
    cardsLayout_ = new QHBoxLayout(scrollWidget_);
    cardsLayout_->setSpacing(cardSpacing_);
    cardsLayout_->setContentsMargins(10, 0, 10, 0);
    
    scrollArea_->setWidget(scrollWidget_);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(scrollArea_);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    
    setLayout(mainLayout);
}

void HandWidget::addCard(const CardPtr& card) {
    if (!card) return;
    
    cards_.push_back(card);
    CardWidget* cardWidget = createCardWidget(card);
    cardWidgets_.push_back(cardWidget);
    
    updateCardPositions();
}

CardWidget* HandWidget::createCardWidget(const CardPtr& card) {
    CardWidget* widget = new CardWidget(card, scrollWidget_);
    widget->setFixedSize(cardWidth_, cardHeight_);
    
    connect(widget, &CardWidget::clicked, this, &HandWidget::onCardClicked);
    connect(widget, &CardWidget::doubleClicked, this, &HandWidget::onCardDoubleClicked);
    connect(widget, &CardWidget::hoverEnter, this, &HandWidget::onCardHoverEnter);
    connect(widget, &CardWidget::hoverLeave, this, &HandWidget::onCardHoverLeave);
    
    cardsLayout_->addWidget(widget);
    
    // Анимация появления
    QPropertyAnimation* anim = new QPropertyAnimation(widget, "geometry");
    anim->setDuration(300);
    anim->setStartValue(QRect(widget->x(), widget->y() + 50, 
                             widget->width(), widget->height()));
    anim->setEndValue(widget->geometry());
    anim->setEasingCurve(QEasingCurve::OutBack);
    anim->start(QPropertyAnimation::DeleteWhenStopped);
    
    return widget;
}

void HandWidget::updateCardPositions() {
    // Рассчет общей ширины
    int totalWidth = cards_.size() * (cardWidth_ + cardSpacing_) + 20;
    scrollWidget_->setMinimumWidth(totalWidth);
    
    // Центрирование, если карт мало
    if (cards_.size() * cardWidth_ < width()) {
        scrollArea_->horizontalScrollBar()->setValue(0);
    }
}

void HandWidget::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    adjustScrollArea();
}

void HandWidget::wheelEvent(QWheelEvent* event) {
    QScrollBar* scrollBar = scrollArea_->horizontalScrollBar();
    int step = event->angleDelta().y() > 0 ? -50 : 50;
    scrollBar->setValue(scrollBar->value() + step);
    event->accept();
}

void HandWidget::highlightPlayableCards(int availableMana) {
    for (auto* widget : cardWidgets_) {
        if (widget && widget->getCard()) {
            bool playable = widget->getCard()->getCost() <= availableMana;
            applyCardHighlight(widget, playable);
        }
    }
}

void HandWidget::applyCardHighlight(CardWidget* widget, bool playable) {
    if (!widget) return;
    
    if (playable) {
        widget->setStyleSheet("border: 2px solid #00FF00; border-radius: 5px;");
        widget->setGraphicsEffect(nullptr);
    } else {
        widget->setStyleSheet("border: 1px solid #666; border-radius: 5px;");
        
        QGraphicsOpacityEffect* effect = new QGraphicsOpacityEffect(widget);
        effect->setOpacity(0.5);
        widget->setGraphicsEffect(effect);
    }
}