#include "MainWindow.h"
#include <QApplication>
#include <QDir>
#include <QFile>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    app.setStyleSheet(
        "QDialog, QMessageBox { background:#0e2d54; }"
        "QDialog QLabel, QMessageBox QLabel { color:white; font-size:16px; }"
        "QDialog QLineEdit, QDialog QSpinBox { background:#0b2342; color:white; border:2px solid #4a90d9;"
        "  border-radius:8px; padding:7px; font-size:17px; selection-background-color:#ffc857;"
        "  selection-color:#0b2342; }"
        "QDialog QLineEdit:focus, QDialog QSpinBox:focus { border-color:#ffc857; }"
        "QDialog QPushButton, QMessageBox QPushButton { background:#102f57; color:white;"
        "  border:2px solid #4a90d9; border-radius:10px; padding:8px 20px; font-size:16px; min-width:90px; }"
        "QDialog QPushButton:hover, QMessageBox QPushButton:hover { background:#18437a; border-color:#ffc857; }"
        "QDialog QPushButton:default, QMessageBox QPushButton:default { border-color:#ffc857; }");

    // WordBoard opens "dic.txt" from the working directory, so find its folder
    QDir dir(app.applicationDirPath());
    for (int i = 0; i < 4 && !QFile::exists(dir.filePath("dic.txt")); ++i) dir.cdUp();
    if (QFile::exists(dir.filePath("dic.txt"))) QDir::setCurrent(dir.path());

    MainWindow window;
    window.show();
    return app.exec();
}
