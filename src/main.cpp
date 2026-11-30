#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/LoadingLayer.hpp>
#include <Geode/modify/EndLevelLayer.hpp>
#include <Geode/modify/GJGarageLayer.hpp>
#include <Geode/modify/LevelTools.hpp>
#include <Geode/modify/LocalLevelManager.hpp>
#include "hooks/MoreGamesLayer.hpp"
#include "hooks/MoreGamesLayer.cpp"
#include "Meltdown/MeltdownSelectLayer.h"
#include "SubZero/SubZeroSelectLayer.h"
#include "World/ownWorldSelectLayer.h"

using namespace geode::prelude;

#include <iostream>
#include <filesystem> 
using namespace more;




void updateGroundColorM(CCSpriteBatchNode* batch, const cocos2d::ccColor3B& color)
{

	for (int i = 0; i < batch->getChildren()->count(); ++i) {
		auto sprite = (CCSprite*)batch->getChildren()->objectAtIndex(i);
		sprite->setColor(color);
		for (int o = 0; o < sprite->getChildren()->count(); ++o) {
			auto spriteChild = (CCSprite*)sprite->getChildren()->objectAtIndex(o);
			spriteChild->setColor(color);
		}
	}

}


class $modify(LoadingLayer)
{
	void loadAssets()
	{
		
		LoadingLayer::loadAssets();


		auto resDir = geode::Mod::get()->getResourcesDir();
		auto zipPath = resDir / "SpinOffGames.zip";
		auto unzipPath = resDir / "SpinOffGames";
		std::string unzipDir = unzipPath.string();

		auto result = geode::utils::file::Unzip::intoDir(zipPath, unzipPath);
		if (result.isErr()) {
			geode::log::error("[MoreGames] Could not unzip SpinOffGames.zip: {}", result.unwrapErr());
		}

		CCFileUtils::get()->addTexturePack(CCTexturePack{
		  .m_id = this->getID(),
		  .m_paths = { unzipDir }
			});

		// Make sure the songs inside the zip (The7Seas.mp3, Payload.mp3, ...) can be found too
		CCFileUtils::get()->addSearchPath(unzipDir.c_str());

		auto* textureCache = CCTextureCache::sharedTextureCache();
		auto* spriteFrameCache = CCSpriteFrameCache::sharedSpriteFrameCache();

		textureCache->addImage("WorldSheet.png", false);
		spriteFrameCache->addSpriteFramesWithFile("WorldSheet.plist");

		// Diagnostics: where do the songs resolve to, and which file does the game want?
		geode::log::info("[MoreGames] unzip dir: {}", unzipDir);
		for (auto track : { 23, 27, 37 }) {
			auto file = LevelTools::getAudioFileName(track);
			auto full = CCFileUtils::get()->fullPathForFilename(file.c_str(), false);
			geode::log::info("[MoreGames] audio track {} -> '{}' -> '{}'", track, file, full);
		}
		}

	
	
};

class $modify(LevelTools)
{
	static GJGameLevel* getLevel(int levelID, bool getString)
	{
		

		GJGameLevel* level = GJGameLevel::create();


		switch (levelID) {
		case 1001: //Meltdown
			level->m_levelName = getAudioTitle(23);
			level->m_audioTrack = 23;
			level->m_coins = 3;
			level->m_stars = 1;
			level->m_difficulty = GJDifficulty::Easy;
			break;
		case 1002:
			level->m_levelName = getAudioTitle(24);
			level->m_audioTrack = 24;
			level->m_coins = 3;
			level->m_stars = 2;
			level->m_difficulty = GJDifficulty::Normal;
			break;
		case 1003:
			level->m_levelName = getAudioTitle(25);
			level->m_audioTrack = 25;
			level->m_coins = 3;
			level->m_stars = 3;
			level->m_difficulty = GJDifficulty::Hard;
			break;
		case 2001: //World
			level->m_levelName = getAudioTitle(27);
			level->m_audioTrack = 27;
			level->m_coins = 0;
			level->m_requiredCoins = 0;
			level->m_stars = 2;
			level->m_difficulty = GJDifficulty::Easy;
			break;
		case 2002:
			level->m_levelName = getAudioTitle(28);
			level->m_audioTrack = 28;
			level->m_coins = 0;
			level->m_requiredCoins = 0;
			level->m_stars = 2;
			level->m_difficulty = GJDifficulty::Easy;
			break;
		case 2003:
			level->m_levelName = getAudioTitle(29);
			level->m_audioTrack = 29;
			level->m_coins = 0;
			level->m_requiredCoins = 0;
			level->m_stars = 3;
			level->m_difficulty = GJDifficulty::Normal;
			break;
		case 2004:
			level->m_levelName = getAudioTitle(30);
			level->m_audioTrack = 30;
			level->m_coins = 0;
			level->m_requiredCoins = 0;
			level->m_stars = 3;
			level->m_difficulty = GJDifficulty::Normal;
			break;
		case 2005:
			level->m_levelName = getAudioTitle(31);
			level->m_audioTrack = 31;
			level->m_coins = 0;
			level->m_requiredCoins = 0;
			level->m_stars = 3;
			level->m_difficulty = GJDifficulty::Normal;
			break;
		case 2006:
			level->m_levelName = getAudioTitle(32);
			level->m_audioTrack = 32;
			level->m_coins = 0;
			level->m_requiredCoins = 0;
			level->m_stars = 3;
			level->m_difficulty = GJDifficulty::Normal;
			break;
		case 2007:
			level->m_levelName = getAudioTitle(33);
			level->m_audioTrack = 33;
			level->m_coins = 0;
			level->m_requiredCoins = 0;
			level->m_stars = 3;
			level->m_difficulty = GJDifficulty::Normal;
			break;
		case 2008:
			level->m_levelName = getAudioTitle(34);
			level->m_audioTrack = 34;
			level->m_coins = 0;
			level->m_requiredCoins = 0;
			level->m_stars = 3;
			level->m_difficulty = GJDifficulty::Normal;
			break;
		case 2009:
			level->m_levelName = getAudioTitle(35);
			level->m_audioTrack = 35;
			level->m_coins = 0;
			level->m_requiredCoins = 0;
			level->m_stars = 3;
			level->m_difficulty = GJDifficulty::Normal;
			break;
		case 2010:
			level->m_levelName = getAudioTitle(36);
			level->m_audioTrack = 36;
			level->m_coins = 0;
			level->m_requiredCoins = 0;
			level->m_stars = 3;
			level->m_difficulty = GJDifficulty::Normal;
			break;
		case 4001: //SubZero
			level->m_levelName = getAudioTitle(37);
			level->m_audioTrack = 37;
			level->m_coins = 3;
			level->m_stars = 4;
			level->m_difficulty = GJDifficulty::Normal;
			break;
		case 4002:
			level->m_levelName = getAudioTitle(38);
			level->m_audioTrack = 38;
			level->m_coins = 3;
			level->m_stars = 6;
			level->m_difficulty = GJDifficulty::Hard;
			break;
		case 4003:
			level->m_levelName = getAudioTitle(39);
			level->m_audioTrack = 39;
			level->m_coins = 3;
			level->m_stars = 8;
			level->m_difficulty = GJDifficulty::Harder;
			break;
		default:
		
			return LevelTools::getLevel(levelID, getString);
		}

		level->m_levelString = LocalLevelManager::sharedState()->getMainLevelString(levelID);

		return level;
	}

	
};
// Finds a node whose ID contains one of the given words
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

// ---------------------------------------------------------------------------
// Levels copied from the RobsVault account.
// Maps this mod's level ID -> the level ID of the copy on the GD servers.
// ---------------------------------------------------------------------------
static const std::vector<std::pair<int, int>> VAULT_LEVELS = {
	// Meltdown: The Seven Seas, Viking Arena, Airborne Robots
	{ 1001, 77240636 }, { 1002, 77240637 }, { 1003, 77240642 },
	// World: Payload, Beast Mode, Machina, Years, Frontlines,
	//        Space Pirates, Striker, Embers, Round 1, Monster Dance Off
	{ 2001, 77241646 }, { 2002, 77241647 }, { 2003, 77241651 }, { 2004, 77241652 }, { 2005, 77241653 },
	{ 2006, 77242474 }, { 2007, 77242475 }, { 2008, 77242477 }, { 2009, 77242480 }, { 2010, 77242482 },
	// SubZero: Press Start, Nock Em, Power Trip
	{ 4001, 77243256 }, { 4002, 77243257 }, { 4003, 77243258 },
};

// Where a downloaded copy of one of our levels is cached
static asp::fs::Path vaultCacheDir() {
	return Mod::get()->getSaveDir() / "vault";
}

static std::string readVaultCache(int ourID) {
	auto res = geode::utils::file::readString(vaultCacheDir() / fmt::format("{}.txt", ourID));
	if (res.isOk()) return res.unwrap();
	return "";
}

// If the game can't find a main level file (2001.txt etc.) through its search paths,
// load it from this mod's resources folder, then from the cached RobsVault copies.
class $modify(MoreGamesLocalLevelManager, LocalLevelManager) {
	std::string getMainLevelString(int id) {
		auto str = LocalLevelManager::getMainLevelString(id);
		if (!str.empty() || id < 1000) return str;

		auto dir = Mod::get()->getResourcesDir();
		for (auto name : { fmt::format("{}.txt", id), fmt::format("levels/{}.txt", id) }) {
			auto res = geode::utils::file::readString(dir / name);
			if (res.isOk() && !res.unwrap().empty()) {
				geode::log::info("[MoreGames] Loaded level {} from the mod resources ({})", id, name);
				return res.unwrap();
			}
		}

		auto cached = readVaultCache(id);
		if (!cached.empty()) return cached;

		return str;
	}
};

// Downloads the missing levels from the RobsVault account, one at a time,
// and caches them in the mod's save folder (only needs internet the first time).
class VaultFetcher : public LevelDownloadDelegate {
public:
	static VaultFetcher* get() {
		static VaultFetcher instance;
		return &instance;
	}

	void start() {
		if (m_running || m_started) return;
		m_started = true;

		for (auto const& [ours, vault] : VAULT_LEVELS) {
			// Only fetch levels the game can't already provide
			if (!LocalLevelManager::sharedState()->getMainLevelString(ours).empty()) continue;
			m_queue.push_back({ ours, vault });
		}
		if (m_queue.empty()) return;

		geode::log::info("[MoreGames] Downloading {} missing levels from RobsVault", m_queue.size());
		Notification::create("Downloading spin-off levels...", NotificationIcon::Loading)->show();
		m_running = true;
		m_downloaded = 0;
		next();
	}

	void levelDownloadFinished(GJGameLevel* level) override {
		if (!level || m_queue.empty()) return;
		auto [ours, vault] = m_queue.front();

		if (level->m_levelID == vault && !level->m_levelString.empty()) {
			geode::utils::file::createDirectoryAll(vaultCacheDir());
			auto res = geode::utils::file::writeString(
				vaultCacheDir() / fmt::format("{}.txt", ours), std::string(level->m_levelString)
			);
			if (res.isOk()) {
				m_downloaded++;
				geode::log::info("[MoreGames] Saved level {} (RobsVault {})", ours, vault);
			} else {
				geode::log::warn("[MoreGames] Could not save level {}", ours);
			}
		} else {
			geode::log::warn("[MoreGames] Level {} came back empty or mismatched", vault);
		}

		m_queue.erase(m_queue.begin());
		next();
	}

	void levelDownloadFailed(int response) override {
		geode::log::warn("[MoreGames] Download failed (code {})", response);
		if (!m_queue.empty()) m_queue.erase(m_queue.begin());
		next();
	}

private:
	void next() {
		auto glm = GameLevelManager::sharedState();
		if (m_queue.empty()) {
			m_running = false;
			if (glm->m_levelDownloadDelegate == this) glm->m_levelDownloadDelegate = nullptr;
			if (m_downloaded > 0) {
				Notification::create("Spin-off levels downloaded!", NotificationIcon::Success)->show();
			}
			return;
		}
		glm->m_levelDownloadDelegate = this;
		glm->downloadLevel(m_queue.front().second, false, 0);
	}

	std::vector<std::pair<int, int>> m_queue;
	bool m_running = false;
	bool m_started = false;
	int m_downloaded = 0;
};

class $modify(MoreGamesMenuLayer, MenuLayer) {
	struct Fields {
		// The News button lives inside the More Games screen, so keep it alive here
		Ref<CCNode> m_newsBtn;
	};

	bool init() {
		if (!MenuLayer::init()) return false;

		VaultFetcher::get()->start();

		// The News button: use the game's own pointer first, then fall back to node IDs
		CCNode* newsBtn = nullptr;
		if (m_newsButton) newsBtn = m_newsButton->getParent();
		if (!newsBtn) newsBtn = findNodeByIDPart(this, {"news-button", "news"});

		if (!newsBtn) {
			geode::log::warn("[MoreGames] Could not find the News button.");
			return true;
		}

		auto oldParent = newsBtn->getParent();
		if (!oldParent) return true;

		// 1. Take the News button off the main menu (it goes into the More Games screen)
		m_fields->m_newsBtn = newsBtn;
		newsBtn->removeFromParent();

		// 2. Put a More Games button where the News button was
		CCNode* spr = nullptr;
		if (CCSpriteFrameCache::get()->spriteFrameByName("GJ_moreGamesBtn_001.png")) {
			spr = CCSprite::createWithSpriteFrameName("GJ_moreGamesBtn_001.png");
		} else {
			spr = ButtonSprite::create("More Games");
		}

		if (spr) {
			auto moreBtn = CCMenuItemSpriteExtra::create(
				spr, this, menu_selector(MoreGamesMenuLayer::onRobtopGames)
			);
			moreBtn->setID("robtop-games-button"_spr);
			oldParent->addChild(moreBtn);
			oldParent->updateLayout();
		}

		return true;
	}

	// Opens the merged FreeGames screen (Meltdown / World / SubZero)
	void onRobtopGames(CCObject*) {
		auto* layer = more::MoreGamesLayer::create();
		if (!layer) return;

		// News button at the top right of the More Games screen
		if (auto news = m_fields->m_newsBtn) {
			news->removeFromParent(); // in case the screen was opened before
			auto winSize = CCDirector::get()->getWinSize();
			CCPoint target = { winSize.width - 40.f, winSize.height - 40.f };
			news->setScale(0.8f);
			news->setPosition(target - layer->m_buttonMenu->getPosition());
			layer->m_buttonMenu->addChild(news);
		}

		addChild(layer, 100);
		layer->showLayer(false);
	}

	void onPlay(CCObject* sender) {
		auto back = Mod::get()->getSavedValue<int>("onsubzero");
		back = 10;
		Mod::get()->setSavedValue("onsubzero", back);

		MenuLayer::onPlay(sender);
	}
};

class $modify(GJGarageLayer) {
	bool init() {
		auto back = Mod::get()->getSavedValue<int>("onsubzero");
		back = 10;
		Mod::get()->setSavedValue("onsubzero", back);
		return GJGarageLayer::init();
	}

	void onBack(cocos2d::CCObject* sender)
	{
		auto pages = Mod::get()->getSavedValue<int>("onworldpages");

		auto World = ownWorldSelectLayer::create(0);
		auto scene = CCScene::create();

		scene->addChild(World);
		
		if (pages != 0 && pages != 10)
		{
			auto transitionScene = CCScene::create(); 

			
			CCSize winSize = CCDirector::sharedDirector()->getWinSize();
			CCActionInterval* moveUp = CCMoveBy::create(0.23f, ccp(0, winSize.height));
			this->runAction(moveUp);

			if (pages == 1) {
				World->m_scrollLayer->instantMoveToPage(0);
				World->m_background->setColor(GameManager::sharedState()->colorForIdx(4));
			}
			else if (pages == 2) {
				World->m_scrollLayer->instantMoveToPage(1);
				World->m_background->setColor(GameManager::sharedState()->colorForIdx(6));
			}
			else if (pages == 3) {
			 //page 3 is bug bc BoomScrollLayer is sucks
			}

			auto transition = CCTransitionMoveInB::create(0.31f, scene);

		
			CCActionInterval* moveDown = CCMoveBy::create(0.5f, ccp(0, -winSize.height));
			transitionScene->runAction(moveDown);

			scene->setZOrder(1);
			this->setZOrder(2);
			transition->setZOrder(1);
			transitionScene->setZOrder(2);
			CCDirector::sharedDirector()->pushScene(transitionScene);
			CCDirector::sharedDirector()->pushScene(transition);
		}
		
		else
		{
			GJGarageLayer::onBack(sender);
		}
		
		
	}
	
};

class $modify(PauseLayer) {
	void onQuit(CCObject* sender) {

		auto GM = GameManager::sharedState();

		
		if (GM->m_playLayer->m_level->m_levelID > 1000 && GM->m_playLayer->m_level->m_levelID < 1004)
		{
		
			auto levelID = GM->m_playLayer->m_level->m_levelID;
			auto MeltdownScene = MeltdownSelectLayer::create(0);
			int colorID = 0;
			auto scene = CCScene::create();
			if (levelID == 1001)
			{
				MeltdownScene = MeltdownSelectLayer::create(0);
				/*MeltdownScene->m_pBoomScrollLayer->instantMoveToPage(0);
				colorID = 5;*/
			}

			if (levelID == 1002)
			{
				MeltdownScene = MeltdownSelectLayer::create(1);
				/*MeltdownScene->m_pBoomScrollLayer->instantMoveToPage(1);
				colorID = 9;*/
			}
			if (levelID == 1003)
			{
				MeltdownScene = MeltdownSelectLayer::create(2);
				/*MeltdownScene->m_pBoomScrollLayer->instantMoveToPage(2);
				colorID = 1;*/
			}
		
			scene->addChild(MeltdownScene);
			CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5, scene));
			PauseLayer::onQuit(sender);
	
		}
	
		

		if (GM->m_playLayer->m_level->m_levelID > 2000 && GM->m_playLayer->m_level->m_levelID < 2011)
		{
		
			auto levelID = GM->m_playLayer->m_level->m_levelID;
		
			auto specificWorldScene = ownWorldSelectLayer::create(0);
			auto scene = CCScene::create();
#ifdef GEODE_IS_WINDOWS

			int colorID = 0;

			
			if (levelID > 2000 && levelID < 2006) {
				specificWorldScene->m_scrollLayer->instantMoveToPage(0);
				colorID = 4;
			}
			else if (levelID > 2005 && levelID < 2011) {
				specificWorldScene->m_scrollLayer->instantMoveToPage(1);
				colorID = 6;
			}

			specificWorldScene->m_background->setColor(GameManager::sharedState()->colorForIdx(colorID));
			scene->addChild(specificWorldScene);
			CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5, scene));
#endif

#ifdef GEODE_IS_ANDROID

			int colorID = 0;
			auto worldScene = WorldSelectLayer::create(0);
			
			if (levelID > 2000 && levelID < 2006) {
				worldScene = WorldSelectLayer::create(0);
				colorID = 4;
			}
			else if (levelID > 2005 && levelID < 2011) {
				worldScene = WorldSelectLayer::create(1);
				colorID = 6;
			}
			else {
				worldScene = WorldSelectLayer::create(0); // Valor por defecto
			}

			scene->addChild(worldScene);
			CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5, scene));
#endif

			
			
			/*CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5, scene));*/
			PauseLayer::onQuit(sender);
			
		}

		if (GM->m_playLayer->m_level->m_levelID > 4000 && GM->m_playLayer->m_level->m_levelID < 4004)
		{
		
			auto levelID = GM->m_playLayer->m_level->m_levelID;
			auto SubZeroScene = SubZeroSelectLayer::create(0);
			int colorID = 0;
			auto scene = CCScene::create();
			if (levelID == 4001)
			{
				SubZeroScene = SubZeroSelectLayer::create(0);
				colorID = 5;
			}

			if (levelID == 4002)
			{

				SubZeroScene = SubZeroSelectLayer::create(1);
				colorID = 9;
			}
			if (levelID == 4003)
			{

				SubZeroScene = SubZeroSelectLayer::create(2);
				colorID = 1;
			}
			
			scene->addChild(SubZeroScene);
			CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5, scene));
			PauseLayer::onQuit(sender);
			
		}

		PauseLayer::onQuit(sender);
	}

	

};

//
class $modify(EndLevelLayer) {
	void onMenu(CCObject * sender) {
	
		auto GM = GameManager::sharedState();


		if (GM->m_playLayer->m_level->m_levelID > 1000 && GM->m_playLayer->m_level->m_levelID < 1004)
		{
	
			auto levelID = GM->m_playLayer->m_level->m_levelID;
			auto MeltdownScene = MeltdownSelectLayer::create(0);
			int colorID = 0;
			auto scene = CCScene::create();
			if (levelID == 1001)
			{
				MeltdownScene = MeltdownSelectLayer::create(0);
				
			}

			if (levelID == 1002)
			{
				MeltdownScene = MeltdownSelectLayer::create(1);
			
			}
			if (levelID == 1003)
			{
				MeltdownScene = MeltdownSelectLayer::create(2);
				
			}

			scene->addChild(MeltdownScene);
			CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5, scene));
			EndLevelLayer::onMenu(sender);
	
		}
	


		if (GM->m_playLayer->m_level->m_levelID > 2000 && GM->m_playLayer->m_level->m_levelID < 2011)
		{
			
			auto levelID = GM->m_playLayer->m_level->m_levelID;
			/*	auto worldScene = ownWorldSelectLayer::create(0);*/
			auto specificWorldScene = ownWorldSelectLayer::create(0);
			auto scene = CCScene::create();
#ifdef GEODE_IS_WINDOWS

			int colorID = 0;
			// Crear la escena para Windows usando ownWorldSelectLayer

			if (levelID > 2000 && levelID < 2006) {
				specificWorldScene->m_scrollLayer->instantMoveToPage(0);
				colorID = 4;
			}
			else if (levelID > 2005 && levelID < 2011) {
				specificWorldScene->m_scrollLayer->instantMoveToPage(1);
				colorID = 6;
			}

			specificWorldScene->m_background->setColor(GameManager::sharedState()->colorForIdx(colorID));
			scene->addChild(specificWorldScene);
			CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5, scene));
#endif

#ifdef GEODE_IS_ANDROID

			int colorID = 0;
			auto worldScene = WorldSelectLayer::create(0);
			// Crear la escena para Android directamente con el �ndice correspondiente
			if (levelID > 2000 && levelID < 2006) {
				worldScene = WorldSelectLayer::create(0);
				colorID = 4;
			}
			else if (levelID > 2005 && levelID < 2011) {
				worldScene = WorldSelectLayer::create(1);
				colorID = 6;
			}
			else {
				worldScene = WorldSelectLayer::create(0); // Valor por defecto
			}

			scene->addChild(worldScene);
			CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5, scene));
#endif

			EndLevelLayer::onMenu(sender);
			
		}

		if (GM->m_playLayer->m_level->m_levelID > 4000 && GM->m_playLayer->m_level->m_levelID < 4004)
		{
			auto levelID = GM->m_playLayer->m_level->m_levelID;
			auto SubZeroScene = SubZeroSelectLayer::create(0);
			int colorID = 0;
			auto scene = CCScene::create();
			if (levelID == 4001)
			{
				SubZeroScene = SubZeroSelectLayer::create(0);
				colorID = 5;
			}

			if (levelID == 4002)
			{

				SubZeroScene = SubZeroSelectLayer::create(1);
				colorID = 9;
			}
			if (levelID == 4003)
			{

				SubZeroScene = SubZeroSelectLayer::create(2);
				colorID = 1;
			}

			scene->addChild(SubZeroScene);
			CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5, scene));
			EndLevelLayer::onMenu(sender);
			
		}

		EndLevelLayer::onMenu(sender);
	}



};

class $modify(PlayLayer) {
	// ultimate achievements - hello from iris
	void levelComplete() {
		PlayLayer::levelComplete();
		auto GSValues = GameStatsManager::sharedState()->m_playerStats;
		int coinsCollected = 0;
		int setPercentage;
		switch (m_level->m_levelID) {
		case 1001:
			// the seven seas
			if (GSValues->objectForKey("unique_1001_1") != nullptr) ++coinsCollected;
			if (GSValues->objectForKey("unique_1001_2") != nullptr) ++coinsCollected;
			if (GSValues->objectForKey("unique_1001_3") != nullptr) ++coinsCollected;
			setPercentage = coinsCollected * 100 / 3;
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.mdcoin01", setPercentage, false);
			break;
		case 1002:
			// viking arena 
			if (GSValues->objectForKey("unique_1002_1") != nullptr) ++coinsCollected;
			if (GSValues->objectForKey("unique_1002_2") != nullptr) ++coinsCollected;
			if (GSValues->objectForKey("unique_1002_3") != nullptr) ++coinsCollected;
			setPercentage = coinsCollected * 100 / 3;
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.mdcoin02", setPercentage, false);
			break;
		case 1003:
			// airborne robots
			if (GSValues->objectForKey("unique_1003_1") != nullptr) ++coinsCollected;
			if (GSValues->objectForKey("unique_1003_2") != nullptr) ++coinsCollected;
			if (GSValues->objectForKey("unique_1003_3") != nullptr) ++coinsCollected;
			setPercentage = coinsCollected * 100 / 3;
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.mdcoin03", setPercentage, false);
			break;
		case 4001:
			// press start
			if (GSValues->objectForKey("unique_4001_1") != nullptr) ++coinsCollected;
			if (GSValues->objectForKey("unique_4001_2") != nullptr) ++coinsCollected;
			if (GSValues->objectForKey("unique_4001_3") != nullptr) ++coinsCollected;
			setPercentage = coinsCollected * 100 / 3;
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.subzero.coins001", setPercentage, false);
			break;
		case 4002:
			// nock em
			if (GSValues->objectForKey("unique_4002_1") != nullptr) ++coinsCollected;
			if (GSValues->objectForKey("unique_4002_2") != nullptr) ++coinsCollected;
			if (GSValues->objectForKey("unique_4002_3") != nullptr) ++coinsCollected;
			setPercentage = coinsCollected * 100 / 3;
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.subzero.coins002", setPercentage, false);
			break;
		case 4003:
			// power trip
			if (GSValues->objectForKey("unique_4003_1") != nullptr) ++coinsCollected;
			if (GSValues->objectForKey("unique_4003_2") != nullptr) ++coinsCollected;
			if (GSValues->objectForKey("unique_4003_3") != nullptr) ++coinsCollected;
			setPercentage = coinsCollected * 100 / 3;
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.subzero.coins003", setPercentage, false);
			break;
		}
	}

};



