#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#include <memory>

enum GameId { SUS, FOUR, FIVE, WORD, MISERE, DIAMOND, FOURX4, PYRAMID, NUMERICAL, INFINITY_XO, MEMORY };
enum Kind { HUMAN_P, RANDOM_P, SMART_P };

struct PlayerSetup { QString name; Kind kind = HUMAN_P; };

struct GameInfo {
    QString title;
    QStringList preview;   // menu picture: '.' = empty cell, ' ' = no cell
    bool smart;            // has a usable Smart AI
    QString rules;         // one rule per line
};
const GameInfo& gameInfo(int id);

// value = letter code or number to place; fx/fy = origin (4x4 only)
struct Step { int x = 0, y = 0, value = 0, fx = -1, fy = -1; };

// Hides the template type (char / int) of bgf::GameEngine from the GUI
class GameSession {
public:
    static std::unique_ptr<GameSession> create(int id, const PlayerSetup& p1, const PlayerSetup& p2);
    virtual ~GameSession() = default;

    virtual bool play(const Step& s) = 0;
    virtual bool playComputer() = 0;
    virtual void restart() = 0;
    virtual void undo() = 0;

    virtual int turn() const = 0;          // 0 or 1
    virtual bool over() const = 0;
    virtual bool draw() const = 0;
    virtual QString message() const = 0;
    virtual QVector<QStringList> cells() const = 0;   // "" empty, "#" hidden/blocked
    virtual QVector<Step> history() const = 0;
};
