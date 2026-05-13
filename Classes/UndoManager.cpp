#include "UndoManager.h"

UndoManager* UndoManager::getInstance() {
    static UndoManager instance;
    return &instance;
}

void UndoManager::pushSnapshot(const GameStateSnapshot& snapshot) {
    _snapshots.push_back(snapshot);
}

bool UndoManager::popSnapshot(GameStateSnapshot& outSnapshot) {
    if (_snapshots.empty()) return false;
    outSnapshot = _snapshots.back();
    _snapshots.pop_back();
    return true;
}
