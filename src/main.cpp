#include <Geode/Geode.hpp>
#include <Geode/modify/CustomSongWidget.hpp>
#include <Geode/modify/SongInfoLayer.hpp>

using namespace geode::prelude;

class $modify(MySongWidget, CustomSongWidget) {	
	struct Fields {
		std::string songName;
	};

	void updateSongInfo() {
		CustomSongWidget::updateSongInfo();

		geode::Ref<MySongWidget> widgetRef = this;

        Loader::get()->queueInMainThread([widgetRef]() {
			auto nongMenu = widgetRef->getChildByID("fleym.nongd/nong-menu");
			auto nongButton = nongMenu ? nongMenu->getChildByID("fleym.nongd/nong-button") : nullptr;
			auto nongLabel = nongButton ? nongButton->getChildByID("fleym.nongd/song-name-label") : nullptr;
        	if (nongMenu && nongButton && nongLabel) {
                return;
            }

            auto doCopyInWidget = Mod::get()->getSettingValue<bool>("inWidget");
            if (!doCopyInWidget) {
                return;
            }

            auto songLabel = widgetRef->m_songLabel;
            if (!songLabel) {
            	return;
            }

            widgetRef->m_fields->songName = songLabel->getString();

            auto oldPos = songLabel->getPosition();
            auto oldScale = songLabel->getScale();

            auto menu = widgetRef->m_buttonMenu;

			if (auto modButton = menu->getChildByID("copy-button"_spr)) {
				modButton->removeFromParent();
			}

            auto newTitle = CCLabelBMFont::create(widgetRef->m_fields->songName.c_str(), "bigFont.fnt");
            newTitle->setScale(oldScale);
            newTitle->setID("copy-label"_spr);

            auto newBtn = CCMenuItemSpriteExtra::create(newTitle, widgetRef, menu_selector(MySongWidget::onNewBtn));
            newBtn->setID("copy-button"_spr);

            menu->addChild(newBtn);
            auto fixedPos = menu->convertToNodeSpace(songLabel->getParent()->convertToWorldSpace(oldPos));
            newBtn->setPosition(fixedPos);
            newBtn->setAnchorPoint({0, 0.5});

            songLabel->setPosition(oldPos);
            songLabel->setScale(oldScale);
            songLabel->setVisible(false);
        });
    }

	void onNewBtn(CCObject*) {
		clipboard::write(m_fields->songName);
		Notification::create("Copied to clipboard!", NotificationIcon::Success)->show();
	}
};

class $modify(MySongInfoLayer, SongInfoLayer) {
	struct Fields {
		std::string songName;
	};

	bool init(std::string p0, std::string p1, std::vector<GJLinkObject> p2, std::vector<GJLinkObject> p3, int p4, std::string p5, int p6) {
		if (!SongInfoLayer::init(p0, p1, p2, p3, p4, p5, p6)) return false;

		auto doCopyInSongLayer = Mod::get()->getSettingValue<bool>("inSongInfoLayer");
		if (!doCopyInSongLayer) {
			return true;
		}
		
		auto layer = this->getChildByType<CCLayer>(0);
		if (!layer) {
			return true;
		}
		
		auto songLabel = layer->getChildByType<CCLabelBMFont>(0);
		if (!songLabel) {
			return true;
		}

		m_fields->songName = this->m_songName;

		auto oldPos = songLabel->getPosition();
		auto oldScale = songLabel->getScale();

		auto newMenu = CCMenu::create();
		newMenu->setPosition({0,0});
		layer->addChild(newMenu);
		newMenu->setID("copy-menu"_spr);

		auto newTitle = CCLabelBMFont::create(m_fields->songName.c_str(), "bigFont.fnt");
		newTitle->setScale(oldScale);
		newTitle->setID("copy-label"_spr);

		auto newBtn = CCMenuItemSpriteExtra::create(newTitle, this, menu_selector(MySongInfoLayer::onInfoBtn));
		newBtn->setID("copy-button"_spr);

		newMenu->addChild(newBtn);
		newBtn->setPosition(oldPos);

		songLabel->setPosition(oldPos);
		songLabel->setScale(oldScale);
		songLabel->setVisible(false);

		return true;
	}

	void onInfoBtn(CCObject*) {
		clipboard::write(m_fields->songName);
		Notification::create("Copied to clipboard!", NotificationIcon::Success)->show();
	}
};