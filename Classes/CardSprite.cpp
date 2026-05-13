#include "CardSprite.h"
#include "GameConfig.h"
#include <vector>
#include <algorithm>

USING_NS_CC;

CardSprite* CardSprite::create(const CardModel& model) {
    auto sprite = new CardSprite();
    if (sprite && sprite->init(model)) {
        sprite->autorelease();
        return sprite;
    }
    CC_SAFE_DELETE(sprite);
    return nullptr;
}

bool CardSprite::init(const CardModel& model) {
    if (!Sprite::init()) return false;

    _model = model;
    _originPos = Vec2::ZERO;
    _isFlipped = true;
    _rankLabel = nullptr;
    _suitLabel = nullptr;
    _centerLabel = nullptr;

    this->setAnchorPoint(Vec2(0.5f, 0.5f));
    this->setContentSize(Size(CARD_WIDTH, CARD_HEIGHT));
    updateDisplay();
    return true;
}

void CardSprite::updateDisplay() {
    if (_rankLabel) { _rankLabel->removeFromParent(); _rankLabel = nullptr; }
    if (_suitLabel) { _suitLabel->removeFromParent(); _suitLabel = nullptr; }
    if (_centerLabel) { _centerLabel->removeFromParent(); _centerLabel = nullptr; }

    // Remove all old children except background
    std::vector<Node*> toRemove;
    for (auto child : this->getChildren()) {
        if (child->getTag() != 999) toRemove.push_back(child);
    }
    for (auto child : toRemove) child->removeFromParent();

    float cw = CARD_WIDTH;
    float ch = CARD_HEIGHT;
    float halfW = cw * 0.5f;
    float halfH = ch * 0.5f;

    auto cardBase = Sprite::create("res/card_general.png");
    if (cardBase) {
        cardBase->setScaleX(cw / cardBase->getContentSize().width);
        cardBase->setScaleY(ch / cardBase->getContentSize().height);
        cardBase->setPosition(Vec2::ZERO);
        cardBase->setTag(999);
        this->addChild(cardBase);
    }

    auto border = DrawNode::create();
    Vec2 corners[4] = {
        Vec2(-halfW + 2.0f, -halfH + 2.0f),
        Vec2(-halfW + 2.0f, halfH - 2.0f),
        Vec2(halfW - 2.0f, halfH - 2.0f),
        Vec2(halfW - 2.0f, -halfH + 2.0f)
    };
    border->drawPoly(corners, 4, true, Color4F(0.25f, 0.33f, 0.38f, 0.75f));
    border->setTag(999);
    this->addChild(border, 2);

    auto innerGlow = DrawNode::create();
    Vec2 innerCorners[4] = {
        Vec2(-halfW + 5.0f, -halfH + 5.0f),
        Vec2(-halfW + 5.0f, halfH - 5.0f),
        Vec2(halfW - 5.0f, halfH - 5.0f),
        Vec2(halfW - 5.0f, -halfH + 5.0f)
    };
    innerGlow->drawPoly(innerCorners, 4, true, Color4F(1.0f, 1.0f, 1.0f, 0.35f));
    innerGlow->setTag(999);
    this->addChild(innerGlow, 2);

    if (!_isFlipped) {
        auto backTint = LayerColor::create(Color4B(66, 151, 226, 210), (int)(cw - 16.0f), (int)(ch - 16.0f));
        backTint->setIgnoreAnchorPointForPosition(false);
        backTint->setAnchorPoint(Vec2(0.5f, 0.5f));
        backTint->setPosition(Vec2::ZERO);
        backTint->setTag(999);
        this->addChild(backTint, 1);

        for (int i = 0; i < 4; i++) {
            auto line = LayerColor::create(Color4B(120, 190, 245, 180), (int)(cw - 28.0f), 4);
            line->setIgnoreAnchorPointForPosition(false);
            line->setAnchorPoint(Vec2(0.5f, 0.5f));
            line->setPosition(0.0f, -halfH + 24.0f + i * 34.0f);
            line->setTag(999);
            this->addChild(line, 2);
        }
        return;
    }

    // Build paths
    std::string rankStr = _model.getRankStr();
    bool isRed = (_model.suit == Suit::HEART || _model.suit == Suit::DIAMOND);
    std::string color = isRed ? "red" : "black";
    std::string numSmallPath = "res/number/small_" + color + "_" + rankStr + ".png";
    std::string numBigPath = "res/number/big_" + color + "_" + rankStr + ".png";

    std::string suitPath;
    switch (_model.suit) {
    case Suit::SPADE:   suitPath = "res/suits/spade.png"; break;
    case Suit::HEART:   suitPath = "res/suits/heart.png"; break;
    case Suit::CLUB:    suitPath = "res/suits/club.png"; break;
    case Suit::DIAMOND: suitPath = "res/suits/diamond.png"; break;
    }

    float left = -halfW + 10.0f;
    float right = halfW - 10.0f;
    float top = halfH - 8.0f;

    auto topL_rank = Sprite::create(numSmallPath);
    if (topL_rank) {
        float scale = 24.0f / topL_rank->getContentSize().width;
        topL_rank->setScale(scale);
        topL_rank->setAnchorPoint(Vec2(0, 1));
        topL_rank->setPosition(left + 1.0f, top);
        topL_rank->setTag(999);
        this->addChild(topL_rank, 3);
    }
    auto topR_suit = Sprite::create(suitPath);
    if (topR_suit) {
        float scale = 17.0f / topR_suit->getContentSize().width;
        topR_suit->setScale(scale);
        topR_suit->setAnchorPoint(Vec2(1, 1));
        topR_suit->setPosition(right - 1.0f, top - 1.0f);
        topR_suit->setTag(999);
        this->addChild(topR_suit, 3);
    }

    auto centerRank = Sprite::create(numBigPath);
    if (centerRank) {
        float maxW = cw * 0.64f;
        float maxH = ch * 0.62f;
        float scale = std::min(maxW / centerRank->getContentSize().width,
            maxH / centerRank->getContentSize().height);
        centerRank->setScale(scale);
        centerRank->setPosition(0.0f, -8.0f);
        centerRank->setTag(999);
        this->addChild(centerRank, 3);
    }
}

std::string CardSprite::getSuitSymbol() const {
    switch (_model.suit) {
    case Suit::SPADE:   return "\xE2\x99\xA0";
    case Suit::HEART:   return "\xE2\x99\xA5";
    case Suit::CLUB:    return "\xE2\x99\xA3";
    case Suit::DIAMOND: return "\xE2\x99\xA6";
    default: return "";
    }
}

void CardSprite::setCardModel(const CardModel& model) {
    _model = model;
    updateDisplay();
}

void CardSprite::setFlipped(bool flipped) {
    if (_isFlipped == flipped) {
        return;
    }

    _isFlipped = flipped;
    updateDisplay();
}
