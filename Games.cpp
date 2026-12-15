#include "Games.h"
#include "BoardGame_Framework.h"
#include "Pyramid_XO_Game.h"
#include "Infinity_Game.h"
#include "4_x_4_XO_Game.h"
#include "Numerical_Game.h"
#include "Memory_Game.h"
#include "SUS_Game.h"
#include "Four-in-a-row_Game.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "5_5_XO_Game.h"
#include "Word_Game.h"
#include <functional>
#include <type_traits>

const GameInfo& gameInfo(int id) {
    static const QVector<GameInfo> list = {
        {"SUS", {"SUS", "SUS", "USS"}, true,
         "Player 1 places S, Player 2 places U.\nEach S-U-S you complete scores 1 point.\nMost points on a full board wins."},
        {"Four-in-a-row", {".......", ".......", ".......", "..OXO..", ".XOXOX.", "OXOXOXO"}, true,
         "6 x 7 board.\nA mark falls to the lowest free square.\nFour in a row wins."},
        {"5x5 Tic-Tac-Toe", {".OXX.", "..O.X", "XOO..", "XXX.O", ".X.O."}, false,
         "Play until 24 squares are filled.\nMost three-in-a-row sequences wins."},
        {"Word Tic-Tac-Toe", {"CAT", "DEF", "GHI"}, false,
         "Place one letter per turn.\nComplete a valid 3-letter word to win."},
        {"Misère Tic-Tac-Toe", {"XOX", "OXO", "XOX"}, false,
         "Making three in a row LOSES.\nA full board with no line is a draw."},
        {"Diamond Tic-Tac-Toe", {"   O   ", "  X.O  ", " OXO.X ", "XOXOXOX", " O.XOX ", "  XO.  ", "   X   "}, false,
         "Complete a line of 3 and a line of 4.\nThe lines must have different directions."},
        {"4x4 Tic-Tac-Toe", {"X.X.", ".O.O", "..OO", "XX.."}, true,
         "Click your token, then an adjacent empty square.\nNo diagonal moves.\nThree in a row wins."},
        {"Pyramid Tic-Tac-Toe", {"  O  ", " XOX ", "XOXOX"}, true,
         "Board shape: 1 cell on top, 3 in middle, 5 at base.\nFirst to align 3 marks wins.\nAlternate placing X and O."},
        {"Numerical Tic-Tac-Toe", {"123", "456", "789"}, false,
         "Player 1 uses odd numbers, Player 2 even.\nEach number is used once.\nA line that sums to 15 wins."},
        {"Infinity Tic-Tac-Toe", {"X.O", ".XO", "X.O"}, false,
         "Only 3 marks per player stay on the board.\nThe oldest one vanishes.\nThree in a row wins."},
        {"Memory Tic-Tac-Toe", {"###", "###", "###"}, false,
         "Marks are hidden once placed.\nThree in a row wins."}};
    return list[id];
}

namespace {

template <class T>
class Session : public GameSession {
    using PlayerPtr = std::shared_ptr<bgf::Player<T>>;
    std::function<std::shared_ptr<bgf::Board<T>>()> make;
    std::array<PlayerPtr, 2> players;
    std::shared_ptr<bgf::Board<T>> board;
    std::unique_ptr<bgf::GameEngine<T>> engine;
    QVector<Step> log;
    int id;

public:
    Session(int id, std::function<std::shared_ptr<bgf::Board<T>>()> make, std::array<PlayerPtr, 2> players)
        : make(make), players(players), id(id) { restart(); }

    void restart() override {
        log.clear();
        board = make();
        engine = std::make_unique<bgf::GameEngine<T>>(board, players);
    }

    bool play(const Step& s) override {
        T v = static_cast<T>(s.value);
        bgf::Move<T> move = s.fx < 0 ? bgf::Move<T>(s.x, s.y, v)
                                     : bgf::Move<T>(s.x, s.y, v, s.fx, s.fy);
        auto before = board->get_board_matrix();
        if (!engine->submit_move(move)) return false;
        Step done = s;
        if (id == FOUR)   // record the row where the mark landed
            for (int r = 0; r < board->get_rows(); ++r)
                if (before[r][s.y] != board->get_cell(r, s.y)) done.x = r;
        log.push_back(done);
        return true;
    }

    bool playComputer() override {
        auto move = players[turn()]->choose_move();
        if (!move) return false;
        Step s{move->get_x(), move->get_y(), static_cast<int>(move->get_symbol())};
        if (move->has_origin()) {
            s.fx = move->get_from_x().value();
            s.fy = move->get_from_y().value();
        }
        return play(s);
    }

    // Replays the game without the last move, so it works for every board
    void undo() override {
        QVector<Step> old = log;
        if (old.isEmpty()) return;
        old.removeLast();
        // against a computer, go back to the human's turn
        auto human = [&](int i) { return players[i]->get_type() == bgf::PlayerType::HUMAN; };
        if (human(0) != human(1))
            while (!old.isEmpty() && !human(old.size() % 2)) old.removeLast();
        restart();
        for (const Step& s : old) play(s);
    }

    int turn() const override { return &engine->get_current_player() == players[0].get() ? 0 : 1; }
    bool over() const override { return engine->get_status() != bgf::GameStatus::IN_PROGRESS; }
    bool draw() const override { return engine->get_status() == bgf::GameStatus::DRAW; }
    QVector<Step> history() const override { return log; }

    QString message() const override {
        QString text = over() ? QString::fromStdString(engine->get_status_message()) : QString("In Progress");
        if (auto sus = dynamic_cast<const SUSBoard*>(board.get()))
            text += QString("\nS: %1   U: %2").arg(sus->get_score('S')).arg(sus->get_score('U'));
        return text;
    }

    QVector<QStringList> cells() const override {
        // Memory marks are revealed only when the game ends
        auto m = over() && id == MEMORY ? board->get_board_matrix() : board->get_display_matrix();
        QVector<QStringList> out;
        for (const auto& row : m) {
            QStringList line;
            for (T v : row) {
                if constexpr (std::is_same_v<T, int>)
                    line << (v == 0 ? QString() : QString::number(v));
                else
                    line << (v == ' ' || v == '\0' ? QString() : QString(QChar(v)));
            }
            out << line;
        }
        if (id == PYRAMID)
            for (int r = 0; r < out.size(); ++r)
                for (int c = 0; c < out[r].size(); ++c)
                    if (c < 2 - r || c > 2 + r) out[r][c] = "#";
        return out;
    }
};

template <class T, class B, class AI = void>
std::unique_ptr<GameSession> build(int id, const PlayerSetup (&p)[2], T first, T second) {
    auto player = [](const PlayerSetup& s, T symbol) -> std::shared_ptr<bgf::Player<T>> {
        std::string name = s.name.toStdString();
        if (s.kind == RANDOM_P) return std::make_shared<bgf::RandomPlayer<T>>(name, symbol);
        if constexpr (!std::is_void_v<AI>)
            if (s.kind == SMART_P) return std::make_shared<AI>(name, symbol);
        return std::make_shared<bgf::Player<T>>(name, symbol, bgf::PlayerType::HUMAN);
    };
    auto make = [] { return std::shared_ptr<bgf::Board<T>>(std::make_shared<B>()); };
    return std::make_unique<Session<T>>(id, make,
        std::array<std::shared_ptr<bgf::Player<T>>, 2>{player(p[0], first), player(p[1], second)});
}

}  // namespace

std::unique_ptr<GameSession> GameSession::create(int id, const PlayerSetup& p1, const PlayerSetup& p2) {
    const PlayerSetup p[2] = {p1, p2};
    switch (id) {
    case SUS:       return build<char, SUSBoard, SUSMinimaxPlayer>(id, p, 'S', 'U');
    case FOUR:      return build<char, FourBoard, FourMinimaxPlayer>(id, p, 'X', 'O');
    case FIVE:      return build<char, five_by_five_XOBoard>(id, p, 'X', 'O');
    case WORD:      return build<char, WordBoard>(id, p, 'X', 'O');
    case MISERE:    return build<char, MisereBoard>(id, p, 'X', 'O');
    case DIAMOND:   return build<char, DiamondBoard>(id, p, 'X', 'O');
    case FOURX4:    return build<char, four_x_four_XOBoard, four_x_four_XOMinimaxPlayer>(id, p, 'X', 'O');
    case PYRAMID:   return build<char, Pyramid_XOBoard, Pyramid_XOMinimaxPlayer>(id, p, 'X', 'O');
    case NUMERICAL: return build<int, NumericalBoard>(id, p, 1, 2);
    case INFINITY_XO: return build<char, InfinityBoard>(id, p, 'X', 'O');
    default:        return build<char, MemoryBoard>(id, p, 'X', 'O');
    }
}
