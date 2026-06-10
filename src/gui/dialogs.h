#ifndef CHESS_DIALOGS_H
#define CHESS_DIALOGS_H

#include <optional>
#include <string>

class QWidget;

namespace dialogs {

void showMessage(QWidget* parent, const std::string& message);
bool saveGame(QWidget* parent, const std::string& serialized);
std::optional<std::string> loadGame(QWidget* parent);

} // namespace dialogs

#endif // CHESS_DIALOGS_H
