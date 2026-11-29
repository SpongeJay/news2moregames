#include <Geode/Geode.hpp>
#include "WorldLevel.hpp"

using namespace geode::prelude;

// Ported to the Geode v6 Popup (no longer a template, no setup()/initAnchored()).
class WorldLevelPopup : public geode::Popup {
protected:
    bool init(std::string const& value) {
        if (!Popup::init(300.f, 260.f)) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        this->setID("worldLevelPopup"_spr);

        this->setTitle("");

        auto label = CCLabelBMFont::create(value.c_str(), "bigFont.fnt");
        label->setPosition(winSize / 2);
        this->addChild(label);

        return true;
    }

public:
    static WorldLevelPopup* create(std::string const& text) {
        auto ret = new WorldLevelPopup();
        if (ret->init(text)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};
