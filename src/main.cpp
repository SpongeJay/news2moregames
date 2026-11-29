#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

// Recursively find a node whose ID contains one of the given words
static CCNode* findNodeByIDPart(CCNode* root, std::vector<std::string> const& parts) {
    for (auto child : root->getChildrenExt()) {
        auto id = child->getID();
        for (auto const& p : parts) {
            if (!id.empty() && id.find(p) != std::string::npos) return child;
        }
        if (auto found = findNodeByIDPart(child, parts)) return found;
    }
    return nullptr;
}

// Log every node ID so we can see what 2.209 actually uses
static void logTree(CCNode* node, int depth) {
    for (auto child : node->getChildrenExt()) {
        log::info("[MoreGames] {}{}", std::string(depth * 2, ' '), child->getID());
        if (depth < 2) logTree(child, depth + 1);
    }
}

class $modify(MoreGamesMenuLayer, MenuLayer) {
    struct Fields {
        // Keeps the News button alive while it is off the main menu
        Ref<CCNode> m_newsBtn;
    };

    bool init() {
        if (!MenuLayer::init()) return false;

        logTree(this, 0);

        // Find the News button: try exact IDs first, then anything with "news" or "more-games"
        CCNode* newsBtn = nullptr;
        for (auto id : {"news-button", "more-games-button"}) {
            newsBtn = findNodeByIDPart(this, {id});
            if (newsBtn) break;
        }
        if (!newsBtn) newsBtn = findNodeByIDPart(this, {"news", "more-games", "moregames"});

        if (!newsBtn) {
            log::warn("[MoreGames] Could not find the News button. See the ID list above.");
            return true;
        }
        log::info("[MoreGames] Found news button with ID '{}'", newsBtn->getID());

        auto oldParent = newsBtn->getParent();
        if (!oldParent) return true;

        // Take the News button off the main menu, but keep it alive
        m_fields->m_newsBtn = newsBtn;
        newsBtn->removeFromParent();

#if defined(GEODE_IS_MACOS) || defined(GEODE_IS_ANDROID)
        // These platforms open the game's own More Games screen, which we can't
        // put the News button into, so keep it in the top right instead.
        {
            auto winSize = CCDirector::get()->getWinSize();
            auto topRightMenu = CCMenu::create();
            topRightMenu->setID("top-right-menu"_spr);
            topRightMenu->setContentSize({60.f, 60.f});
            topRightMenu->setPosition({winSize.width - 35.f, winSize.height - 35.f});
            newsBtn->setPosition({0.f, 0.f});
            newsBtn->setScale(0.8f);
            topRightMenu->addChild(newsBtn);
            this->addChild(topRightMenu);
        }
#endif

        // Put a More Games button where the News button was
        CCNode* spr = nullptr;
        if (CCSpriteFrameCache::get()->spriteFrameByName("GJ_moreGamesBtn_001.png")) {
            spr = CCSprite::createWithSpriteFrameName("GJ_moreGamesBtn_001.png");
        } else {
            log::warn("[MoreGames] Classic More Games sprite missing, using text button.");
            spr = ButtonSprite::create("More Games");
        }

        if (spr) {
            auto moreBtn = CCMenuItemSpriteExtra::create(
                spr, this, menu_selector(MoreGamesMenuLayer::onRobtopGames)
            );
            moreBtn->setID("robtop-games-button"_spr);
            oldParent->addChild(moreBtn);
        }

        oldParent->updateLayout();
        return true;
    }

    void onRobtopGames(CCObject* sender) {
#if defined(GEODE_IS_MACOS) || defined(GEODE_IS_ANDROID)
        // These platforms still have the original More Games screen in the game
        MenuLayer::onMoreGames(sender);
#else
        // GD 2.209+ removed the More Games screen from the Windows build, so rebuild
        // it with the same drop-down layer the old version used. It opens the same
        // way the old code did: add to the running scene, then showLayer(false).
        auto winSize = CCDirector::get()->getWinSize();

        auto layer = GJDropDownLayer::create("More Games");
        if (!layer) return;

        auto header = CCLabelBMFont::create("More games by RobTop Games", "goldFont.fnt");
        header->setScale(0.8f);
        header->setPosition({winSize.width / 2.f, winSize.height / 2.f + 60.f});
        layer->m_mainLayer->addChild(header);

        float y = winSize.height / 2.f + 20.f;
        for (auto name : {
            "Geometry Dash Lite",
            "Geometry Dash Meltdown",
            "Geometry Dash World",
            "Geometry Dash SubZero"
        }) {
            auto label = CCLabelBMFont::create(name, "bigFont.fnt");
            label->setScale(0.6f);
            label->setPosition({winSize.width / 2.f, y});
            layer->m_mainLayer->addChild(label);
            y -= 32.f;
        }

        // Move the News button inside the More Games screen
        if (auto news = m_fields->m_newsBtn) {
            news->removeFromParent(); // in case the screen was opened before
            news->setPosition({0.f, 0.f});
            news->setScale(1.f);

            auto newsMenu = CCMenu::create();
            newsMenu->setID("news-menu"_spr);
            newsMenu->setPosition({winSize.width / 2.f, winSize.height / 2.f - 110.f});
            newsMenu->addChild(news);
            layer->m_mainLayer->addChild(newsMenu);
        }

        CCDirector::get()->getRunningScene()->addChild(layer, 1000);
        layer->showLayer(false);
#endif
    }
};
