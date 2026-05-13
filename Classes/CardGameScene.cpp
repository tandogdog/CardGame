#include "CardGameScene.h"
#include "GameConfig.h"

#include <cmath>
#include <string>

USING_NS_CC;
using namespace ui;

namespace {
const Color4B kBoardColor(184, 132, 72, 255);
const Color4B kBottomAreaColor(161, 38, 163, 255);
const float kDeskCardStepY = 128.0f;
const int kColumnCount = 5;
}

Scene* CardGameScene::createScene() {
    auto scene = Scene::create();
    auto layer = CardGameScene::create();
    scene->addChild(layer);
    return scene;
}

bool CardGameScene::init() {
    if (!Layer::init()) {
        return false;
    }

    initData();
    initLayout();
    refreshAllViews();
    setHint("Click the hand top card or a matching desk card.");
    return true;
}

void CardGameScene::initData() {
    buildFixedDemo();
    UndoManager::getInstance()->clear();
    _isAnimating = false;
    _animation = ActionAnimation();
}

void CardGameScene::buildFixedDemo() {
    _deskColumns.clear();
    _deskColumns.resize(kColumnCount);

    _deskColumns[0] = {
        CardModel(Suit::CLUB, 13)
    };
    _deskColumns[1] = {
        CardModel(Suit::SPADE, 6),
        CardModel(Suit::CLUB, 3),
        CardModel(Suit::DIAMOND, 3)
    };
    _deskColumns[2] = {
        CardModel(Suit::DIAMOND, 8),
        CardModel(Suit::HEART, 9)
    };
    _deskColumns[3] = {
        CardModel(Suit::CLUB, 4),
        CardModel(Suit::DIAMOND, 7)
    };
    _deskColumns[4] = {
        CardModel(Suit::CLUB, 11),
        CardModel(Suit::CLUB, 12),
        CardModel(Suit::SPADE, 2)
    };

    _handPile.clear();
    _handPile.push_back(CardModel(Suit::CLUB, 3));
    _handPile.push_back(CardModel(Suit::HEART, 1));

    _bottomPile.clear();
    _bottomPile.push_back(CardModel(Suit::CLUB, 4));
}

void CardGameScene::initLayout() {
    Size winSize = Director::getInstance()->getWinSize();
    _boardRoot = Node::create();
    _boardRoot->setContentSize(Size(DESIGN_WIDTH, DESIGN_HEIGHT));
    _boardRoot->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
    _boardRoot->setPosition(winSize.width * 0.5f, winSize.height * 0.5f);
    addChild(_boardRoot);

    auto frame = LayerColor::create(Color4B(170, 170, 170, 255), DESIGN_WIDTH, DESIGN_HEIGHT);
    _boardRoot->addChild(frame);

    _boardArea = LayerColor::create(kBoardColor, DESIGN_WIDTH - 40, 1500);
    _boardArea->setPosition(20, DESIGN_HEIGHT - 1520);
    _boardRoot->addChild(_boardArea);

    _bottomArea = LayerColor::create(kBottomAreaColor, DESIGN_WIDTH - 40, 580);
    _bottomArea->setPosition(20, 20);
    _boardRoot->addChild(_bottomArea);

    _hintLabel = Label::createWithSystemFont("", "Arial", 32);
    _hintLabel->setTextColor(Color4B::WHITE);
    _hintLabel->setAnchorPoint(Vec2(0.5f, 1.0f));
    _hintLabel->setDimensions(DESIGN_WIDTH - 80, 90);
    _hintLabel->setAlignment(TextHAlignment::CENTER);
    _hintLabel->setPosition(Vec2(DESIGN_WIDTH * 0.5f, DESIGN_HEIGHT - 12));
    _boardRoot->addChild(_hintLabel, 20);

    auto undoButton = Button::create();
    undoButton->setTitleText("UNDO");
    undoButton->setTitleFontSize(34);
    undoButton->setScale9Enabled(true);
    undoButton->setContentSize(Size(150, 86));
    undoButton->setPosition(Vec2(875.0f, 210.0f));
    undoButton->addClickEventListener(CC_CALLBACK_1(CardGameScene::onUndoClicked, this));
    _boardRoot->addChild(undoButton, 20);
    _undoButton = undoButton;

    auto restartButton = Button::create();
    restartButton->setTitleText("RESTART");
    restartButton->setTitleFontSize(26);
    restartButton->setScale9Enabled(true);
    restartButton->setContentSize(Size(170, 70));
    restartButton->setPosition(Vec2(875.0f, 110.0f));
    restartButton->addClickEventListener(CC_CALLBACK_1(CardGameScene::onRestartClicked, this));
    _boardRoot->addChild(restartButton, 20);
}

void CardGameScene::refreshAllViews() {
    refreshDeskArea();
    refreshHandArea();
    refreshBottomArea();
}

void CardGameScene::clearDeskViews() {
    for (auto& column : _deskCardViews) {
        for (auto* card : column) {
            if (card) {
                card->removeFromParent();
            }
        }
    }
    _deskCardViews.clear();
}

void CardGameScene::clearHandViews() {
    for (auto* card : _handPileViews) {
        if (card) {
            card->removeFromParent();
        }
    }
    _handPileViews.clear();
}

void CardGameScene::clearBottomView() {
    if (_bottomTopView) {
        _bottomTopView->removeFromParent();
        _bottomTopView = nullptr;
    }
}

void CardGameScene::refreshDeskArea() {
    clearDeskViews();
    _deskCardViews.resize(_deskColumns.size());

    for (int columnIndex = 0; columnIndex < static_cast<int>(_deskColumns.size()); ++columnIndex) {
        const auto& column = _deskColumns[columnIndex];
        for (int rowIndex = 0; rowIndex < static_cast<int>(column.size()); ++rowIndex) {
            auto* card = CardSprite::create(column[rowIndex]);
            bool faceUp = (rowIndex == static_cast<int>(column.size()) - 1);
            card->setFlipped(faceUp);
            card->setPosition(getDeskCardPosition(columnIndex, rowIndex));
            card->setOriginPos(card->getPosition());
            _boardRoot->addChild(card, 5 + rowIndex);
            _deskCardViews[columnIndex].push_back(card);

            if (faceUp) {
                auto listener = EventListenerTouchOneByOne::create();
                listener->setSwallowTouches(true);
                listener->onTouchBegan = [this, card, columnIndex](Touch* touch, Event*) {
                    if (_isAnimating) {
                        return false;
                    }
                    Vec2 local = card->convertToNodeSpace(touch->getLocation());
                    Rect bounds(-CARD_WIDTH * 0.5f, -CARD_HEIGHT * 0.5f, CARD_WIDTH, CARD_HEIGHT);
                    if (!bounds.containsPoint(local)) {
                        return false;
                    }
                    onDeskCardClicked(columnIndex);
                    return true;
                };
                _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, card);
            }
        }
    }
}

void CardGameScene::refreshHandArea() {
    clearHandViews();

    for (int i = 0; i < static_cast<int>(_handPile.size()); ++i) {
        auto* card = CardSprite::create(_handPile[i]);
        card->setFlipped(true);
        card->setPosition(getHandCardPosition(i));
        card->setOriginPos(card->getPosition());
        _boardRoot->addChild(card, 10 + i);
        _handPileViews.push_back(card);
    }

    if (!_handPileViews.empty()) {
        auto* topCard = _handPileViews.back();
        auto listener = EventListenerTouchOneByOne::create();
        listener->setSwallowTouches(true);
        listener->onTouchBegan = [this, topCard](Touch* touch, Event*) {
            if (_isAnimating) {
                return false;
            }
            Vec2 local = topCard->convertToNodeSpace(touch->getLocation());
            Rect bounds(-CARD_WIDTH * 0.5f, -CARD_HEIGHT * 0.5f, CARD_WIDTH, CARD_HEIGHT);
            if (!bounds.containsPoint(local)) {
                return false;
            }
            onHandTopClicked(nullptr);
            return true;
        };
        _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, topCard);
    }
}

void CardGameScene::refreshBottomArea() {
    clearBottomView();

    if (_bottomPile.empty()) {
        return;
    }

    _bottomTopView = CardSprite::create(_bottomPile.back());
    _bottomTopView->setFlipped(true);
    _bottomTopView->setPosition(getBottomTopPosition());
    _bottomTopView->setOriginPos(_bottomTopView->getPosition());
    _boardRoot->addChild(_bottomTopView, 15);
}

Vec2 CardGameScene::getDeskCardPosition(int columnIndex, int rowIndex) const {
    const float startX = 170.0f;
    const float stepX = 195.0f;
    const float baseY = 1260.0f;
    return Vec2(startX + stepX * columnIndex, baseY - kDeskCardStepY * rowIndex);
}

Vec2 CardGameScene::getHandCardPosition(int index) const {
    const float baseX = 260.0f;
    const float stepX = 120.0f;
    return Vec2(baseX + stepX * index, 230.0f);
}

Vec2 CardGameScene::getBottomTopPosition() const {
    return Vec2(680.0f, 230.0f);
}

bool CardGameScene::canMatch(const CardModel& a, const CardModel& b) const {
    int diff = std::abs(a.rank - b.rank);
    return diff == 1 || diff == 12;
}

void CardGameScene::setHint(const std::string& text) {
    if (_hintLabel) {
        _hintLabel->setString(text);
    }
}

GameStateSnapshot CardGameScene::captureSnapshot() const {
    GameStateSnapshot snapshot;
    snapshot.deskColumns = _deskColumns;
    snapshot.bottomPile = _bottomPile;
    snapshot.sparePile = _handPile;
    return snapshot;
}

void CardGameScene::applySnapshot(const GameStateSnapshot& snapshot) {
    _deskColumns = snapshot.deskColumns;
    _bottomPile = snapshot.bottomPile;
    _handPile = snapshot.sparePile;
}

void CardGameScene::saveSnapshotForUndo() {
    UndoManager::getInstance()->pushSnapshot(captureSnapshot());
}

void CardGameScene::animateMove(CardSprite* card, const Vec2& targetPos, const std::function<void()>& onComplete) {
    _isAnimating = true;
    auto move = MoveTo::create(CARD_MOVE_DURATION, targetPos);
    auto done = CallFunc::create([this, onComplete]() {
        _isAnimating = false;
        if (onComplete) {
            onComplete();
        }
    });
    card->runAction(Sequence::create(move, done, nullptr));
}

void CardGameScene::finishAnimation() {
    switch (_animation.type) {
    case ActionType::HAND_REPLACE:
        if (!_handPile.empty()) {
            CardModel moving = _handPile.back();
            _handPile.pop_back();
            _bottomPile.push_back(moving);
        }
        setHint("Hand top replaced the bottom top.");
        break;
    case ActionType::DESK_MATCH:
        if (_animation.deskColumn >= 0 &&
            _animation.deskColumn < static_cast<int>(_deskColumns.size()) &&
            !_deskColumns[_animation.deskColumn].empty()) {
            CardModel moving = _deskColumns[_animation.deskColumn].back();
            _deskColumns[_animation.deskColumn].pop_back();
            _bottomPile.push_back(moving);
        }
        setHint("Desk card moved to bottom top.");
        break;
    case ActionType::UNDO:
        applySnapshot(_undoTargetSnapshot);
        setHint("Undo complete.");
        break;
    case ActionType::NONE:
        break;
    }

    _animation = ActionAnimation();
    refreshAllViews();
}

void CardGameScene::onHandTopClicked(Ref* sender) {
    CC_UNUSED_PARAM(sender);
    if (_isAnimating || _handPile.empty() || _bottomPile.empty() || _handPileViews.empty()) {
        return;
    }

    saveSnapshotForUndo();

    auto* movingView = _handPileViews.back();
    _animation = ActionAnimation();
    _animation.type = ActionType::HAND_REPLACE;
    _animation.movingCard = _handPile.back();
    _animation.from = movingView->getPosition();
    _animation.to = getBottomTopPosition();

    movingView->retain();
    movingView->removeFromParent();
    _boardRoot->addChild(movingView, 30);
    animateMove(movingView, _animation.to, [this, movingView]() {
        movingView->removeFromParent();
        movingView->release();
        finishAnimation();
    });
}

void CardGameScene::onDeskCardClicked(int columnIndex) {
    if (_isAnimating || _bottomPile.empty()) {
        return;
    }

    if (columnIndex < 0 || columnIndex >= static_cast<int>(_deskColumns.size()) || _deskColumns[columnIndex].empty()) {
        return;
    }

    const CardModel& deskCard = _deskColumns[columnIndex].back();
    const CardModel& bottomTop = _bottomPile.back();
    if (!canMatch(deskCard, bottomTop)) {
        setHint("This desk card cannot match the bottom top.");
        return;
    }

    saveSnapshotForUndo();

    auto* movingView = _deskCardViews[columnIndex].back();
    _animation = ActionAnimation();
    _animation.type = ActionType::DESK_MATCH;
    _animation.movingCard = deskCard;
    _animation.from = movingView->getPosition();
    _animation.to = getBottomTopPosition();
    _animation.deskColumn = columnIndex;

    movingView->retain();
    movingView->removeFromParent();
    _boardRoot->addChild(movingView, 30);
    animateMove(movingView, _animation.to, [this, movingView]() {
        movingView->removeFromParent();
        movingView->release();
        finishAnimation();
    });
}

void CardGameScene::onUndoClicked(Ref* sender) {
    CC_UNUSED_PARAM(sender);
    if (_isAnimating) {
        return;
    }

    GameStateSnapshot snapshot;
    if (!UndoManager::getInstance()->popSnapshot(snapshot)) {
        setHint("Nothing to undo.");
        return;
    }

    CardSprite* movingView = nullptr;
    Vec2 targetPos = Vec2::ZERO;

    if (_bottomTopView && !_bottomPile.empty() && !snapshot.bottomPile.empty() &&
        !(_bottomPile.back() == snapshot.bottomPile.back())) {
        movingView = _bottomTopView;
        targetPos = getBottomTopPosition();
    } else if (_bottomTopView && _bottomPile.size() > snapshot.bottomPile.size()) {
        const CardModel& currentTop = _bottomPile.back();
        if (!_handPile.empty() && currentTop == _handPile.back()) {
            targetPos = getHandCardPosition(static_cast<int>(_handPile.size()) - 1);
        } else {
            for (int i = 0; i < static_cast<int>(_deskColumns.size()); ++i) {
                if (_deskColumns[i].empty() != snapshot.deskColumns[i].empty() ||
                    _deskColumns[i].size() < snapshot.deskColumns[i].size()) {
                    targetPos = getDeskCardPosition(i, static_cast<int>(snapshot.deskColumns[i].size()) - 1);
                    break;
                }
            }
        }
        movingView = _bottomTopView;
    }

    _undoTargetSnapshot = snapshot;
    _animation = ActionAnimation();
    _animation.type = ActionType::UNDO;

    if (!movingView) {
        applySnapshot(snapshot);
        refreshAllViews();
        setHint("Undo complete.");
        return;
    }

    movingView->retain();
    movingView->removeFromParent();
    _boardRoot->addChild(movingView, 30);
    animateMove(movingView, targetPos, [this, movingView]() {
        movingView->removeFromParent();
        movingView->release();
        finishAnimation();
    });
}

void CardGameScene::onRestartClicked(Ref* sender) {
    CC_UNUSED_PARAM(sender);
    if (_isAnimating) {
        return;
    }

    initData();
    refreshAllViews();
    setHint("Restarted.");
}
