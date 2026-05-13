#ifndef CARD_SPRITE_H
#define CARD_SPRITE_H

#include "cocos2d.h"
#include "CardModel.h"

class CardSprite : public cocos2d::Sprite {
public:
    static CardSprite* create(const CardModel& model);
    virtual bool init(const CardModel& model);

    const CardModel& getCardModel() const { return _model; }
    void setOriginPos(const cocos2d::Vec2& pos) { _originPos = pos; }
    cocos2d::Vec2 getOriginPos() const { return _originPos; }
    void setFlipped(bool flipped);
    bool isFlipped() const { return _isFlipped; }
    void setCardModel(const CardModel& model);

private:
    CardModel _model;
    cocos2d::Vec2 _originPos;
    bool _isFlipped;
    cocos2d::Label* _rankLabel;
    cocos2d::Label* _suitLabel;
    cocos2d::Label* _centerLabel;
    void updateDisplay();
    std::string getSuitSymbol() const;
};

#endif
