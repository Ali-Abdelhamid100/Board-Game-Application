#include "MainWindow.h"
#include <QApplication>
#include <QDir>
#include <QFile>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    app.setStyleSheet("QMessageBox, QDialog { background:#0e2d54; }"
                      "QMessageBox QLabel, QDialog QLabel { color:white; }");

    // WordBoard opens "dic.txt" from the working directory, so find its folder
    QDir dir(app.applicationDirPath());
    for (int i = 0; i < 4 && !QFile::exists(dir.filePath("dic.txt")); ++i) dir.cdUp();
    if (QFile::exists(dir.filePath("dic.txt"))) QDir::setCurrent(dir.path());

    MainWindow window;
    window.show();
    return app.exec();
}
