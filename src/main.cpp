#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/utils/web.hpp>

using namespace geode::prelude;

class $modify(MoreGamesMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto bottomMenu = this->getChildByID("bottom-menu");
        if (!bottomMenu) return true;

        auto newsBtn = bottomMenu->getChildByID("more-games-button");
        if (!newsBtn) return true;

        auto winSize = CCDirector::get()->getWinSize();

        // 1. Move the News button to the top right
        auto topRightMenu = CCMenu::create();
        topRightMenu->setID("top-right-menu"_spr);
        topRightMenu->setContentSize({60.f, 60.f});
        topRightMenu->setPosition({winSize.width - 35.f, winSize.height - 35.f});

        newsBtn->retain();
        newsBtn->removeFromParent();
        newsBtn->setPosition({0.f, 0.f});
        newsBtn->setScale(0.8f);
        topRightMenu->addChild(newsBtn);
        newsBtn->release();
        this->addChild(topRightMenu);

        // 2. Add a More Games button back in the bottom menu
        CCNode* spr = nullptr;
        if (CCSpriteFrameCache::get()->spriteFrameByName("GJ_moreGamesBtn_001.png")) {
            spr = CCSprite::createWithSpriteFrameName("GJ_moreGamesBtn_001.png");
        } else {
            // Fallback if the classic sprite is missing in this GD version
            spr = ButtonSprite::create("More Games");
        }

        if (spr) {
            auto moreBtn = CCMenuItemSpriteExtra::create(
                spr, this, menu_selector(MoreGamesMenuLayer::onRobtopGames)
            );
            moreBtn->setID("robtop-games-button"_spr);
            bottomMenu->addChild(moreBtn);
        }

        bottomMenu->updateLayout();
        return true;
    }

    void onRobtopGames(CCObject*) {
        web::openLinkInBrowser("https://www.robtopgames.com/");
    }
};
