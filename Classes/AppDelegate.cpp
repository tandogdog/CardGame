#include "AppDelegate.h"
#include "CardGameScene.h"
#include "GameConfig.h"

USING_NS_CC;

AppDelegate::AppDelegate() {}
AppDelegate::~AppDelegate() {}

bool AppDelegate::applicationDidFinishLaunching() {
    auto director = Director::getInstance();
    auto glview = director->getOpenGLView();

    if (!glview) {
        glview = GLViewImpl::createWithRect("CardGame",
            Rect(0, 0, DESIGN_WIDTH, DESIGN_HEIGHT), 0.5f);
        director->setOpenGLView(glview);
    }

    glview->setDesignResolutionSize(DESIGN_WIDTH, DESIGN_HEIGHT,
        ResolutionPolicy::FIXED_WIDTH);

    director->setDisplayStats(true);
    director->setAnimationInterval(1.0f / 60);

    FileUtils::getInstance()->addSearchPath("Resources");
    FileUtils::getInstance()->addSearchPath("Resources/res");

    auto scene = CardGameScene::createScene();
    director->runWithScene(scene);

    return true;
}

void AppDelegate::applicationDidEnterBackground() {
    Director::getInstance()->stopAnimation();
}

void AppDelegate::applicationWillEnterForeground() {
    Director::getInstance()->startAnimation();
}
