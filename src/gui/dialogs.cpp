#include "dialogs.h"

#include <QFile>
#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>

namespace dialogs {

void showMessage(QWidget* parent, const std::string& message) {
    QMessageBox::information(parent, "Chess", QString::fromStdString(message));
}

bool saveGame(QWidget* parent, const std::string& serialized) {
    const QString fileName =
        QFileDialog::getSaveFileName(parent, "Save game", {}, "Chess Game (*.chess);;All Files (*)");
    if (fileName.isEmpty()) {
        return false;
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(parent, "Unable to save game", file.errorString());
        return false;
    }
    QTextStream output(&file);
    output << QString::fromStdString(serialized);
    return true;
}

std::optional<std::string> loadGame(QWidget* parent) {
    const QString fileName =
        QFileDialog::getOpenFileName(parent, "Load game", {}, "Chess Game (*.chess);;All Files (*)");
    if (fileName.isEmpty()) {
        return std::nullopt;
    }

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(parent, "Unable to load game", file.errorString());
        return std::nullopt;
    }
    QTextStream input(&file);
    return input.readAll().toStdString();
}

} // namespace dialogs
