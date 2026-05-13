#ifndef CARD_GAME_SCENE_H
#define CARD_GAME_SCENE_H

#include "CardModel.h"
#include "CardSprite.h"
#include "UndoManager.h"
#include "cocos2d.h"
#include "ui/CocosGUI.h"
#include <vector>

class CardGameScene : public cocos2d::Layer {
public:
    static cocos2d::Scene* createScene();
    virtual bool init() override;
    CREATE_FUNC(CardGameScene);

private:
    enum class ActionType {
        NONE,
        HAND_REPLACE,
        DESK_MATCH,
        UNDO
    };

    struct ActionAnimation {
        ActionType type = ActionType::NONE;
        CardModel movingCard;
        cocos2d::Vec2 from;
        cocos2d::Vec2 to;
        int deskColumn = -1;
    };

    std::vector<std::vector<CardModel>> _deskColumns;
    std::vector<CardModel> _handPile;
    std::vector<CardModel> _bottomPile;

    std::vector<std::vector<CardSprite*>> _deskCardViews;
    std::vector<CardSprite*> _handPileViews;
    CardSprite* _bottomTopView = nullptr;

    cocos2d::Node* _boardRoot = nullptr;
    cocos2d::LayerColor* _boardArea = nullptr;
    cocos2d::LayerColor* _bottomArea = nullptr;
    cocos2d::ui::Button* _undoButton = nullptr;
    cocos2d::Label* _hintLabel = nullptr;

    bool _isAnimating = false;
    ActionAnimation _animation;
    GameStateSnapshot _undoTargetSnapshot;

    void initData();
    void initLayout();
    void buildFixedDemo();
    void refreshAllViews();
    void refreshDeskArea();
    void refreshHandArea();
    void refreshBottomArea();
    void clearDeskViews();
    void clearHandViews();
    void clearBottomView();

    cocos2d::Vec2 getDeskCardPosition(int columnIndex, int rowIndex) const;
    cocos2d::Vec2 getHandCardPosition(int index) const;
    cocos2d::Vec2 getBottomTopPosition() const;

    bool canMatch(const CardModel& a, const CardModel& b) const;
    void setHint(const std::string& text);
    void saveSnapshotForUndo();
    GameStateSnapshot captureSnapshot() const;
    void applySnapshot(const GameStateSnapshot& snapshot);
    void animateMove(CardSprite* card, const cocos2d::Vec2& targetPos, const std::function<void()>& onComplete);
    void finishAnimation();

    void onHandTopClicked(cocos2d::Ref* sender);
    void onDeskCardClicked(int columnIndex);
    void onUndoClicked(cocos2d::Ref* sender);
    void onRestartClicked(cocos2d::Ref* sender);
};

#endif
