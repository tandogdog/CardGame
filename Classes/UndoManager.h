#ifndef UNDO_MANAGER_H
#define UNDO_MANAGER_H

#include "CardModel.h"
#include <vector>

struct GameStateSnapshot {
    std::vector<std::vector<CardModel>> deskColumns;
    std::vector<CardModel> bottomPile;
    std::vector<CardModel> sparePile;
};

class UndoManager {
public:
    static UndoManager* getInstance();
    void pushSnapshot(const GameStateSnapshot& snapshot);
    bool popSnapshot(GameStateSnapshot& outSnapshot);
    bool canUndo() const { return !_snapshots.empty(); }
    void clear() { _snapshots.clear(); }

private:
    UndoManager() {}
    std::vector<GameStateSnapshot> _snapshots;
};

#endif
