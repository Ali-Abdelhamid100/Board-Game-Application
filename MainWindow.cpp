#include "MainWindow.h"
#include <QApplication>
#include <QButtonGroup>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QVBoxLayout>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QGraphicsProxyWidget>
#include <QGraphicsScene>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPainter>
#include <QTimer>

namespace {
const QColor BLUE("#6cc4ff"), GOLD("#ffc857"), RED("#ff6b7d"), EDGE("#4a90d9");

QFont font(int px, bool bold = false, bool italic = false) {
    QFont f("Segoe UI");
    f.setPixelSize(px);
    f.setBold(bold);
    f.setItalic(italic);
    return f;
}

void text(QPainter& p, QRectF r, const QString& s, int px, QColor c = Qt::white,
          int align = Qt::AlignCenter, bool bold = false, bool italic = false) {
    p.setFont(font(px, bold, italic));
    p.setPen(c);
    p.drawText(r, align, s);
}

void box(QPainter& p, QRectF r, qreal radius, QColor edge = EDGE, QColor fill = QColor(14, 45, 84, 215)) {
    p.setPen(QPen(edge, 1.6));
    p.setBrush(fill);
    p.drawRoundedRect(r, radius, radius);
}

void mark(QPainter& p, QRectF r, const QString& s, QColor o = GOLD) {
    QPointF c = r.center();
    qreal k = r.width() * 0.26;
    p.setBrush(Qt::NoBrush);
    if (s == "X") {
        p.setPen(QPen(BLUE, r.width() * 0.11, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(c + QPointF(-k, -k), c + QPointF(k, k));
        p.drawLine(c + QPointF(-k, k), c + QPointF(k, -k));
    } else if (s == "O") {
        p.setPen(QPen(o, r.width() * 0.11));
        p.drawEllipse(c, k, k);
    } else {
        bool even = s.toInt() > 0 && s.toInt() % 2 == 0;
        text(p, r, s, int(r.height() * 0.6), even ? GOLD : s == "#" ? BLUE : QColor("#e8f4ff"),
             Qt::AlignCenter, true);
    }
}

QLabel* label(QWidget* parent, QRect r, const QString& s, int px, const QString& color = "white") {
    auto l = new QLabel(s, parent);
    l->setGeometry(r);
    l->setWordWrap(true);
    l->setStyleSheet(QString("color:%1; font-size:%2px; background:transparent;").arg(color).arg(px));
    return l;
}

QPushButton* button(QWidget* parent, QRect r, const QString& s, std::function<void()> action) {
    auto b = new QPushButton(s, parent);
    b->setGeometry(r);
    b->setCursor(Qt::PointingHandCursor);
    b->setStyleSheet(QString(
        "QPushButton{color:white; background:#102f57; border:1px solid #4a90d9; border-radius:%1px;"
        "font-size:21px; font-weight:600;} QPushButton:hover{background:#18437a;}"
        "QPushButton:disabled{color:#5f7fa6; border-color:#2a4a74;}").arg(r.height() / 2 - 2));
    QObject::connect(b, &QPushButton::clicked, action);
    return b;
}

// Themed tile picker: tap a tile, or just press the key on the keyboard
class Picker : public QDialog {
public:
    QString result;
    Picker(QWidget* parent, const QString& title, const QStringList& items,
           const QStringList& allowed, int perRow) : QDialog(parent), allowed(allowed) {
        setWindowTitle(title);
        auto root = new QVBoxLayout(this);
        auto head = new QLabel(title);
        head->setAlignment(Qt::AlignCenter);
        head->setStyleSheet("color:#ffc857; font-size:24px; font-weight:700; font-style:italic;");
        root->addWidget(head);
        auto grid = new QGridLayout;
        grid->setSpacing(8);
        for (int i = 0; i < items.size(); ++i) {
            auto b = new QPushButton(items[i]);
            b->setFixedSize(58, 58);
            b->setFocusPolicy(Qt::NoFocus);
            b->setCursor(Qt::PointingHandCursor);
            b->setEnabled(allowed.contains(items[i]));
            b->setStyleSheet(
                "QPushButton{color:#ffc857; background:#143e6c; border:2px solid #4a90d9;"
                "border-radius:10px; font-size:26px; font-weight:700; padding:0; min-width:0;}"
                "QPushButton:hover{border-color:#ffc857; background:#1b4a80;}"
                "QPushButton:disabled{color:#3d5b82; background:#0d2a4c; border-color:#22416a;}");
            connect(b, &QPushButton::clicked, this, [this, t = items[i]] { result = t; accept(); });
            grid->addWidget(b, i / perRow, i % perRow);
        }
        root->addLayout(grid);
        auto tip = new QLabel("Tip: press the key on your keyboard");
        tip->setAlignment(Qt::AlignCenter);
        tip->setStyleSheet("color:#6cc4ff; font-size:14px;");
        root->addWidget(tip);
    }

protected:
    void keyPressEvent(QKeyEvent* e) override {
        const QString k = e->text().toUpper();
        if (!k.isEmpty() && allowed.contains(k)) { result = k; accept(); return; }
        QDialog::keyPressEvent(e);
    }

private:
    QStringList allowed;
};
}  // namespace

// ---------------- painting ----------------

void Page::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    QRadialGradient g(836, 420, 950);
    g.setColorAt(0, QColor("#0c2647"));
    g.setColorAt(1, QColor("#040d1e"));
    p.fillRect(rect(), g);

    p.setPen(QPen(QColor(60, 120, 190, 60), 1.4));   // circuit traces
    for (int i = 0; i < 6; ++i) {
        int y = 135 + i * 24;
        QPolygon left({{0, y}, {40 + i * 12, y}, {80 + i * 12, y + 40}});
        QPolygon right({{1672, y + 500}, {1600 - i * 14, y + 500}, {1560 - i * 14, y + 540}});
        p.drawPolyline(left);
        p.drawPolyline(right);
        p.drawEllipse(left.last(), 4, 4);
        p.drawEllipse(right.last(), 4, 4);
    }
    p.setPen(QColor("#2b5a8f"));
    p.drawLine(0, 103, 1672, 103);
    p.drawLine(0, 826, 1672, 826);

    p.setPen(QPen(QColor("#2f9be0"), 6));
    p.setBrush(QColor("#0b2342"));
    p.drawEllipse(QPoint(75, 52), 41, 41);
    p.setPen(QPen(GOLD, 2));
    p.drawEllipse(QPoint(75, 52), 35, 35);
    text(p, {34, 11, 82, 82}, "FCAI", 25, GOLD, Qt::AlignCenter, true);

    int left = Qt::AlignLeft | Qt::AlignVCenter;
    text(p, {138, 8, 380, 28}, "Cairo University", 22, Qt::white, left);
    text(p, {138, 35, 380, 22}, "Faculty of Computers and", 18, Qt::white, left);
    text(p, {138, 55, 380, 22}, "Artificial Intelligence", 18, Qt::white, left);
    text(p, {138, 76, 400, 20}, "CS213 - Object Oriented Programming | Assignment 3 (Version 6.0)", 12, Qt::white, left);
    text(p, {436, 12, 800, 50}, "CS213 – Board Game Application", 36, Qt::white, Qt::AlignCenter, true);
    text(p, {636, 58, 400, 34}, subtitle, 26, GOLD, Qt::AlignCenter, false, true);
    text(p, {636, 852, 400, 34}, "Think   •   Code   •   Innovate", 24, GOLD, Qt::AlignCenter, false, true);
    p.setPen(QPen(GOLD, 1.4));
    p.drawLine(545, 74, 688, 74);
    p.drawLine(985, 74, 1125, 74);
    p.drawLine(312, 869, 650, 869);
    p.drawLine(1020, 869, 1360, 869);
    text(p, {30, 888, 600, 22}, "Connected to bgf::GameEngine | Framework: Active", 14, Qt::white, left);
    text(p, {1040, 888, 600, 22}, QString("Qt %1 | Cairo University FCAI - 2026-2027").arg(qVersion()),
         14, Qt::white, Qt::AlignRight | Qt::AlignVCenter);
}

GameCard::GameCard(int id, QWidget* parent) : QAbstractButton(parent), id(id) {
    setCursor(Qt::PointingHandCursor);
    setAttribute(Qt::WA_Hover);
}

void GameCard::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    box(p, QRectF(rect()).adjusted(1, 1, -1, -1), 14, underMouse() ? GOLD : EDGE);
    const GameInfo& info = gameInfo(id);
    ::text(p, {0, 16, qreal(width()), 36}, info.title, 22);

    int rows = info.preview.size(), cols = info.preview[0].size();
    qreal s = qMin(58.0, qMin(204.0 / cols, 186.0 / rows));
    qreal x0 = (width() - s * cols) / 2, y0 = 68 + (184 - s * rows) / 2;
    bool tiles = id == NUMERICAL || id == MEMORY;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c) {
            QChar ch = info.preview[r][c];
            if (ch == ' ') continue;
            QRectF cell(x0 + c * s, y0 + r * s, s, s);
            if (tiles) box(p, cell.adjusted(3, 3, -3, -3), 5);
            else if (id != INFINITY_XO) box(p, cell, 1, BLUE, Qt::transparent);
            if (ch != '.') mark(p, cell, ch, id == FIVE ? RED : GOLD);
        }
    if (id == INFINITY_XO) {
        p.setPen(QPen(BLUE, 2));
        for (int i = 1; i < 3; ++i) {
            p.drawLine(QPointF(x0 + i * s, y0), QPointF(x0 + i * s, y0 + 3 * s));
            p.drawLine(QPointF(x0, y0 + i * s), QPointF(x0 + 3 * s, y0 + i * s));
        }
    }
}

QRectF BoardView::cellRect(int row, int col) const {
    int rows = cells.size(), cols = cells[0].size();
    qreal gap = rows > 5 ? 6 : 14;
    qreal s = qMin(126.0, qMin((width() - 40.0) / cols - gap, (height() - 90.0) / rows - gap));
    qreal x0 = (width() - cols * (s + gap) + gap) / 2;
    qreal y0 = (height() - 50 - rows * (s + gap) + gap) / 2 + 10;
    return {x0 + col * (s + gap), y0 + row * (s + gap), s, s};
}

void BoardView::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    box(p, QRectF(rect()).adjusted(1, 1, -1, -1), 16);
    for (int r = 0; r < cells.size(); ++r)
        for (int c = 0; c < cells[r].size(); ++c) {
            const QString v = cells[r][c];
            if (v == "-") continue;
            QRectF cell = cellRect(r, c);
            bool glow = selected == QPoint(r, c) || last == QPoint(r, c);
            box(p, cell, 10, glow ? GOLD : EDGE, QColor(20, 62, 108));
            if (glow) box(p, cell.adjusted(-3, -3, 3, 3), 12, QColor(255, 200, 87, 90), Qt::transparent);
            text(p, cell.adjusted(0, 3, -8, 0), QString::number(c), 16, BLUE, Qt::AlignTop | Qt::AlignRight);
            if (!v.isEmpty()) mark(p, cell, v);
        }
    text(p, {0, height() - 52.0, qreal(width()), 30},
         selected.x() < 0 ? "Select an empty square to place your mark" : "Select an adjacent empty square", 20);
}

void BoardView::mousePressEvent(QMouseEvent* e) {
    for (int r = 0; r < cells.size(); ++r)
        for (int c = 0; c < cells[r].size(); ++c)
            if (cells[r][c] != "-" && cellRect(r, c).contains(e->pos()) && clicked) {
                clicked(r, c);
                return;
            }
}

// ---------------- window ----------------

MainWindow::MainWindow() {
    setup[0].name = "Player 1";
    setup[1].name = "Player 2";
    stack = new QStackedWidget;
    stack->setFixedSize(1672, 916);
    buildMenu();
    buildGamePage();

    auto scene = new QGraphicsScene(this);
    scene->addWidget(stack);
    auto view = new ScaledView(scene);
    view->setFrameShape(QFrame::NoFrame);
    view->setBackgroundBrush(QColor("#040d1e"));
    view->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setCentralWidget(view);
    setWindowTitle("Cairo University : FCAI | CS213 - Object Oriented Programming | Board Suite v6.0");
    resize(1280, 701);
}

void MainWindow::buildMenu() {
    menu = new Page;
    menu->subtitle = "Choose a Game to Play";
    stack->addWidget(menu);
    const int x[] = {32, 304, 575, 847, 1118, 1389, 165, 437, 710, 983, 1256};
    for (int i = 0; i < 11; ++i) {
        auto card = new GameCard(i, menu);
        card->setGeometry(x[i], i < 6 ? 199 : 491, 250, i < 6 ? 271 : 266);
        connect(card, &QAbstractButton::clicked, this, [this, i] { chooseGame(i); });
    }
    button(menu, {1228, 26, 209, 52}, "❓  Rules && Help", [this] {
        QString all;
        for (int i = 0; i < 11; ++i) all += "<b>" + gameInfo(i).title + "</b><br>" +
            QString(gameInfo(i).rules).replace("\n", " ") + "<br>";
        QMessageBox::information(this, "Rules & Help", all);
    });
    button(menu, {1460, 26, 176, 52}, "👤  Player ▾", [this] {
        for (int i = 0; i < 2; ++i) {
            bool ok;
            QString n = QInputDialog::getText(this, "Player", QString("Name of player %1:").arg(i + 1),
                                              QLineEdit::Normal, setup[i].name, &ok);
            if (ok && !n.trimmed().isEmpty()) setup[i].name = n.trimmed();
        }
    });
    button(menu, {30, 839, 181, 45}, "⚙  Settings", [this] {
        delayMs = QInputDialog::getInt(this, "Settings", "Computer move delay (ms):", delayMs, 100, 3000, 100);
    });
    button(menu, {1504, 839, 136, 45}, "Exit", [this] { close(); });
}

void MainWindow::buildGamePage() {
    game = new Page;
    stack->addWidget(game);
    auto back = [this] { ++generation; session.reset(); stack->setCurrentWidget(menu); };
    button(game, {1225, 23, 210, 52}, "←  Back to Menu", back);
    button(game, {1457, 23, 185, 52}, "❓  Rules && Help", [this] { showRules(); });
    button(game, {30, 839, 181, 45}, "⚙  Settings", [this] {
        delayMs = QInputDialog::getInt(this, "Settings", "Computer move delay (ms):", delayMs, 100, 3000, 100);
    });
    button(game, {1504, 839, 136, 45}, "Exit", [this] { close(); });

    matchLabel = label(game, {453, 130, 768, 50}, "", 32);
    matchLabel->setAlignment(Qt::AlignCenter);

    for (QRect r : {QRect(30, 201, 396, 556), QRect(1250, 201, 392, 556)}) {
        auto panel = new QWidget(game);
        panel->setGeometry(r);
        panel->setAttribute(Qt::WA_StyledBackground);
        panel->setStyleSheet("background:rgba(14,45,84,215); border:1px solid #4a90d9; border-radius:16px;");
    }
    label(game, {30, 222, 396, 34}, "Game Status && Settings", 24)->setAlignment(Qt::AlignCenter);
    nameLabel = label(game, {55, 287, 350, 52}, "", 20);
    label(game, {55, 353, 300, 28}, "Current Turn:", 20);
    chip1 = label(game, {55, 385, 165, 43}, "", 18);
    chip2 = label(game, {236, 385, 167, 43}, "", 18);
    status = label(game, {55, 442, 350, 80}, "", 20);
    info1 = label(game, {55, 525, 165, 100}, "", 20);
    info2 = label(game, {236, 525, 167, 100}, "", 20);
    button(game, {55, 642, 174, 40}, "⟳ Restart Game", [this] {
        ++generation; session->restart(); refresh(); scheduleComputer();
    });
    undoButton = button(game, {242, 642, 161, 40}, "↶ Undo Move", [this] {
        ++generation; session->undo(); refresh(); scheduleComputer();
    });
    button(game, {55, 693, 348, 42}, "🏠  Main Menu", back);

    label(game, {1250, 222, 392, 34}, "Game Information && Rules", 24)->setAlignment(Qt::AlignCenter);
    rules = label(game, {1272, 287, 350, 195}, "", 18);
    rules->setAlignment(Qt::AlignTop);
    moves = new QListWidget(game);
    moves->setGeometry(1272, 492, 347, 244);
    moves->setStyleSheet("QListWidget{color:white; font-size:18px; background:#0d2a4c;"
                         "border:1px solid #3a6ea8; border-radius:8px; padding:4px;}");

    board = new BoardView(game);
    board->setGeometry(453, 201, 768, 556);
    board->clicked = [this](int r, int c) { cellClicked(r, c); };
}

// Ask for names and player types, then start
void MainWindow::chooseGame(int id) {
    const GameInfo& info = gameInfo(id);
    const QString marks[2] = {id == SUS ? "S" : id == NUMERICAL ? "Odd numbers" : "X",
                              id == SUS ? "U" : id == NUMERICAL ? "Even numbers" : "O"};
    const QString colors[2] = {"#6cc4ff", "#ffc857"};

    QDialog d(this);
    d.setWindowTitle(info.title);
    d.setMinimumWidth(470);
    auto root = new QVBoxLayout(&d);
    root->setSpacing(10);
    auto title = new QLabel(info.title);
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("color:#ffc857; font-size:28px; font-weight:700; font-style:italic;");
    root->addWidget(title);

    QLineEdit* names[2];
    QButtonGroup* kinds[2];
    const QStringList labels = {"Human", "Random Computer", "Smart AI"};
    for (int i = 0; i < 2; ++i) {
        auto head = new QLabel(QString("Player %1  (%2)").arg(i + 1).arg(marks[i]));
        head->setStyleSheet(QString("color:%1; font-size:20px; font-weight:600;").arg(colors[i]));
        root->addWidget(head);
        names[i] = new QLineEdit(setup[i].name);
        root->addWidget(names[i]);

        auto row = new QHBoxLayout;
        kinds[i] = new QButtonGroup(&d);
        const int count = info.smart ? 3 : 2;
        for (int k = 0; k < count; ++k) {
            auto btn = new QPushButton(labels[k]);
            btn->setCheckable(true);
            btn->setCursor(Qt::PointingHandCursor);
            btn->setStyleSheet(QString(
                "QPushButton{color:white; background:#102f57; border:2px solid #2a4a74; border-radius:10px;"
                "padding:9px 6px; font-size:16px; min-width:0;}"
                "QPushButton:hover{border-color:#4a90d9;}"
                "QPushButton:checked{background:#1b4a80; border-color:%1; color:%1; font-weight:700;}")
                .arg(colors[i]));
            btn->setChecked(k == qMin(int(setup[i].kind), count - 1));
            kinds[i]->addButton(btn, k);
            row->addWidget(btn);
        }
        root->addLayout(row);
    }
    QDialogButtonBox ok(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    ok.button(QDialogButtonBox::Ok)->setText("Start Game");
    root->addWidget(&ok);
    connect(&ok, &QDialogButtonBox::accepted, &d, &QDialog::accept);
    connect(&ok, &QDialogButtonBox::rejected, &d, &QDialog::reject);
    if (d.exec() != QDialog::Accepted) return;

    for (int i = 0; i < 2; ++i) {
        setup[i].name = names[i]->text().isEmpty() ? QString("Player %1").arg(i + 1) : names[i]->text();
        setup[i].kind = Kind(kinds[i]->checkedId());
    }
    currentId = id;
    ++generation;
    session = GameSession::create(id, setup[0], setup[1]);
    game->subtitle = gameInfo(id).title;
    game->update();
    stack->setCurrentWidget(game);
    refresh();
    scheduleComputer();
}

void MainWindow::showRules() {
    QMessageBox::information(this, gameInfo(currentId).title, gameInfo(currentId).rules);
}

void MainWindow::refresh() {
    const QString s1 = currentId == SUS ? "S" : currentId == NUMERICAL ? "Odd" : "X";
    const QString s2 = currentId == SUS ? "U" : currentId == NUMERICAL ? "Even" : "O";
    const QStringList kinds = {"Human", "Computer", "Smart AI"};

    matchLabel->setText(setup[0].name + " vs " + setup[1].name);
    nameLabel->setText("Game Name:\n" + gameInfo(currentId).title);
    chip1->setText(QString("  %1 (%2)").arg(setup[0].name, s1));
    chip2->setText(QString("  %1 (%2)").arg(setup[1].name, s2));
    auto style = [this](QLabel* l, int i, const QString& color) {
        bool active = session->turn() == i;
        l->setStyleSheet(QString("color:%1; font-size:18px; border-radius:8px; border:%2px solid %1;"
                                 "background:%3;").arg(color).arg(active ? 2 : 1).arg(active ? "#1b4a80" : "#102f57"));
    };
    style(chip1, 0, "#6cc4ff");
    style(chip2, 1, "#ffc857");
    status->setText("Score / Status:\n" + session->message());
    info1->setText(QString("Player 1:\n%1 (%2)\n%3").arg(kinds[setup[0].kind], s1, setup[0].name));
    info2->setText(QString("Player 2:\n%1 (%2)\n%3").arg(kinds[setup[1].kind], s2, setup[1].name));
    rules->setText("<b>" + gameInfo(currentId).title + " Rules:</b><br>• " +
                   QString(gameInfo(currentId).rules).replace("\n", "<br>• "));

    moves->clear();
    const auto log = session->history();
    for (int i = 0; i < log.size(); ++i) {
        const Step& m = log[i];
        QString where = currentId == MEMORY && !session->over() ? "(hidden)"
                        : QString("(%1,%2)").arg(m.x).arg(m.y);
        if (m.fx >= 0) where = QString("(%1,%2) → ").arg(m.fx).arg(m.fy) + where;
        if (currentId == WORD || currentId == NUMERICAL)
            where += " = " + (currentId == WORD ? QString(QChar(m.value)).toUpper() : QString::number(m.value));
        moves->addItem(QString("Move %1: P%2 (%3)    %4").arg(i + 1).arg(i % 2 + 1)
                           .arg(i % 2 ? s2 : s1, where));
    }
    moves->scrollToBottom();
    undoButton->setEnabled(!log.isEmpty());

    board->cells = session->cells();
    // "-" means no cell here; Memory uses "#" for a hidden mark
    if (currentId == DIAMOND || currentId == PYRAMID)
        for (auto& row : board->cells) row.replaceInStrings("#", "-");
    board->selected = {-1, -1};
    board->last = log.isEmpty() || currentId == MEMORY ? QPoint(-1, -1) : QPoint(log.last().x, log.last().y);
    board->update();
}

void MainWindow::cellClicked(int r, int c) {
    if (!session || session->over() || setup[session->turn()].kind != HUMAN_P) return;
    Step s{r, c};
    const QString mine = session->turn() == 0 ? "X" : "O";
    s.value = mine[0].unicode();

    if (currentId == SUS) {
        s.value = session->turn() == 0 ? 'S' : 'U';
    } else if (currentId == FOURX4) {
        if (board->cells[r][c] == mine) {           // first click: pick a token
            board->selected = {r, c};
            board->update();
            return;
        }
        if (board->selected.x() < 0) return;
        s.fx = board->selected.x();
        s.fy = board->selected.y();
    } else if ((currentId == WORD || currentId == NUMERICAL) && board->cells[r][c].isEmpty()) {
        QStringList all, allowed;
        if (currentId == WORD) {
            for (char ch = 'A'; ch <= 'Z'; ++ch) all << QString(QChar(ch));
            allowed = all;
        } else {
            for (int n = 1; n <= 9; ++n) {
                const QString t = QString::number(n);
                all << t;
                bool used = false;
                for (const auto& row : board->cells) used |= row.contains(t);
                if (n % 2 == (session->turn() == 0 ? 1 : 0) && !used) allowed << t;
            }
        }
        Picker pick(this, currentId == WORD ? "Type or tap a letter" : "Choose your number",
                    all, allowed, currentId == WORD ? 7 : 3);
        if (pick.exec() != QDialog::Accepted) return;
        s.value = currentId == WORD ? pick.result[0].unicode() : pick.result.toInt();
    }

    if (!session->play(s)) {
        QMessageBox::warning(this, "Invalid move", "That move is not allowed. Try another square.");
        return;
    }
    ++generation;
    refresh();
    if (session->over()) showResult();
    else scheduleComputer();
}

// Themed end-of-game window: winner (or draw) with Play Again / Main Menu
void MainWindow::showResult() {
    const QStringList lines = session->message().split('\n');
    const bool isDraw = session->draw();
    const QString marks[2] = {currentId == SUS ? "S" : currentId == NUMERICAL ? "Odd" : "X",
                              currentId == SUS ? "U" : currentId == NUMERICAL ? "Even" : "O"};
    const QString colors[2] = {"#6cc4ff", "#ffc857"};

    QString name = lines[0];
    if (name.endsWith(" wins!")) name.chop(6);
    const int win = (!isDraw && name == setup[1].name && name != setup[0].name) ? 1 : 0;

    QDialog d(this);
    d.setWindowTitle("Game Over");
    d.setFixedSize(470, 370);
    d.setStyleSheet("QDialog{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #12325c,stop:1 #061428);"
                    "border:2px solid #ffc857;}");
    auto root = new QVBoxLayout(&d);
    root->setContentsMargins(30, 24, 30, 24);
    root->setSpacing(10);

    auto text = [&](const QString& s, int px, const QString& color, bool bold) {
        auto l = new QLabel(s);
        l->setAlignment(Qt::AlignCenter);
        l->setWordWrap(true);
        l->setStyleSheet(QString("color:%1; font-size:%2px; font-weight:%3; background:transparent;")
                             .arg(color).arg(px).arg(bold ? 700 : 400));
        return l;
    };
    auto tile = [&](const QString& mark, const QString& color, int size) {
        auto l = new QLabel(mark);
        l->setAlignment(Qt::AlignCenter);
        l->setFixedSize(size, size);
        l->setStyleSheet(QString("color:%1; background:#143e6c; border:3px solid %1; border-radius:18px;"
                                 "font-size:%2px; font-weight:700;")
                             .arg(color).arg(mark.size() > 1 ? size / 4 : size / 2));
        return l;
    };

    auto title = text(isDraw ? "IT'S A DRAW" : "VICTORY!", 36, "#ffc857", true);
    title->setStyleSheet(title->styleSheet() + "font-style:italic; letter-spacing:3px;");
    root->addWidget(title);

    auto row = new QHBoxLayout;
    row->addStretch();
    if (isDraw) {
        row->addWidget(tile(marks[0], colors[0], 84));
        row->addWidget(tile(marks[1], colors[1], 84));
    } else {
        row->addWidget(tile(marks[win], colors[win], 110));
    }
    row->addStretch();
    root->addLayout(row);

    root->addWidget(text(isDraw ? "Nobody wins this round" : name, isDraw ? 20 : 30,
                         isDraw ? "#ffffff" : colors[win], !isDraw));
    if (!isDraw) root->addWidget(text("wins the game", 18, "#ffffff", false));
    if (lines.size() > 1) root->addWidget(text(lines[1], 20, "#6cc4ff", true));
    root->addStretch();

    auto buttons = new QHBoxLayout;
    auto again = new QPushButton("↻  Play Again");
    auto menuBtn = new QPushButton("🏠  Main Menu");
    for (auto b : {again, menuBtn}) {
        b->setCursor(Qt::PointingHandCursor);
        b->setMinimumHeight(44);
    }
    again->setDefault(true);
    again->setStyleSheet("QPushButton{color:#ffc857; background:#1b4a80; border:2px solid #ffc857;"
                         "border-radius:12px; font-size:18px; font-weight:700;}"
                         "QPushButton:hover{background:#245c9c;}");
    menuBtn->setStyleSheet("QPushButton{color:white; background:#102f57; border:2px solid #4a90d9;"
                           "border-radius:12px; font-size:18px; font-weight:600;}"
                           "QPushButton:hover{background:#18437a; border-color:#ffc857;}");
    connect(again, &QPushButton::clicked, &d, [&d] { d.done(1); });
    connect(menuBtn, &QPushButton::clicked, &d, [&d] { d.done(2); });
    buttons->addWidget(again);
    buttons->addWidget(menuBtn);
    root->addLayout(buttons);

    const int choice = d.exec();
    if (choice == 1) {
        ++generation;
        session->restart();
        refresh();
        scheduleComputer();
    } else if (choice == 2) {
        ++generation;
        session.reset();
        stack->setCurrentWidget(menu);
    }
}

void MainWindow::scheduleComputer() {
    if (!session || session->over() || setup[session->turn()].kind == HUMAN_P) return;
    const int ticket = generation;
    QTimer::singleShot(delayMs, this, [this, ticket] {
        if (ticket != generation || !session) return;
        if (!session->playComputer()) return;
        refresh();
        if (session->over()) showResult();
        else scheduleComputer();
    });
}
