#pragma once
#include "Games.h"
#include <QGraphicsView>
#include <QLabel>
#include <QListWidget>
#include <QMainWindow>
#include <QPushButton>
#include <QStackedWidget>
#include <functional>

// Draws the background, header and footer shared by both screens
class Page : public QWidget {
public:
    QString subtitle;
protected:
    void paintEvent(QPaintEvent*) override;
};

class GameCard : public QAbstractButton {
public:
    GameCard(int id, QWidget* parent);
protected:
    void paintEvent(QPaintEvent*) override;
private:
    int id;
};

class BoardView : public QWidget {
public:
    using QWidget::QWidget;
    QVector<QStringList> cells;
    QPoint selected{-1, -1}, last{-1, -1};   // (row, column)
    std::function<void(int, int)> clicked;
protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent*) override;
private:
    QRectF cellRect(int row, int col) const;
};

// Scales the fixed 1672x915 design to any window size
class ScaledView : public QGraphicsView {
public:
    using QGraphicsView::QGraphicsView;
protected:
    void resizeEvent(QResizeEvent*) override { fitInView(sceneRect(), Qt::KeepAspectRatio); }
};

class MainWindow : public QMainWindow {
public:
    MainWindow();

private:
    void buildMenu();
    void buildGamePage();
    void chooseGame(int id);
    void showRules();
    void refresh();
    void cellClicked(int row, int col);
    void scheduleComputer();
    void showResult();

    QStackedWidget* stack;
    Page *menu, *game;
    BoardView* board;
    QLabel *matchLabel, *nameLabel, *chip1, *chip2, *status, *info1, *info2, *rules, *hint;
    QPushButton* undoButton;
    QListWidget* moves;

    std::unique_ptr<GameSession> session;
    PlayerSetup setup[2];
    int currentId = 0;
    int delayMs = 500;
    int generation = 0;   // cancels computer moves left over from an older position
};
