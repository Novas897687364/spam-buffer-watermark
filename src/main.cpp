#include <Geode/Geode.hpp>
#include <Geode/modify/FLAlertLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <string_view>
#include <typeinfo>

using namespace geode::prelude;

namespace {
    constexpr auto SETTING = "show-watermark";
    constexpr std::string_view WATERMARK_TEXT = "Spam Buffer by C5least";

    // Opacity Spam Buffer itself gives the label
    constexpr GLubyte WATERMARK_OPACITY = 89;

    // Same on/off colors as the HUD and TRAJECTORY buttons in the Spam Buffer menu
    constexpr ccColor3B COLOR_ON{70, 200, 120};
    constexpr ccColor3B COLOR_OFF{78, 80, 94};

    bool isShown() {
        return Mod::get()->getSettingValue<bool>(SETTING);
    }

    // Spam Buffer calls setVisible on the label all the time, so hiding it that way
    // would be undone right away. It only sets the opacity once, so we use that.
    void applyToLevel(PlayLayer* level) {
        if (!level) return;
        for (auto label : CCArrayExt<CCNode*>(level->getChildren())) {
            auto bmLabel = typeinfo_cast<CCLabelBMFont*>(label);
            if (!bmLabel) continue;
            auto text = bmLabel->getString();
            if (text && WATERMARK_TEXT == text) {
                bmLabel->setOpacity(isShown() ? WATERMARK_OPACITY : 0);
            }
        }
    }

    void addButton(FLAlertLayer* popup) {
        auto layer = popup->m_mainLayer;
        if (!layer || layer->getChildByID("watermark-menu"_spr)) return;

        constexpr float WIDTH = 96.f, HEIGHT = 20.f, BG_SCALE = 1.f / 3.f;

        auto content = CCNode::create();
        content->setContentSize({WIDTH, HEIGHT});

        auto bg = NineSlice::create("square02b_001.png");
        bg->setScale(BG_SCALE);
        bg->setContentSize({WIDTH / BG_SCALE, HEIGHT / BG_SCALE});
        bg->setColor(isShown() ? COLOR_ON : COLOR_OFF);
        bg->setPosition({WIDTH / 2, HEIGHT / 2});
        content->addChild(bg);

        auto text = CCLabelBMFont::create("WATERMARK", "bigFont.fnt");
        text->limitLabelWidth(WIDTH - 10.f, .36f, .1f);
        text->setPosition({WIDTH / 2, HEIGHT / 2 + 1.f});
        content->addChild(text, 1);

        // bg lives inside the button, so it is always alive when this runs
        auto button = CCMenuItemExt::createSpriteExtra(content, [bg](CCMenuItemSpriteExtra*) {
            bool show = !isShown();
            Mod::get()->setSettingValue<bool>(SETTING, show);
            bg->setColor(show ? COLOR_ON : COLOR_OFF);
            applyToLevel(PlayLayer::get());
        });
        button->setID("watermark-button"_spr);

        // The free spot right of the title
        auto size = layer->getContentSize();
        auto menu = CCMenu::create();
        menu->setID("watermark-menu"_spr);
        menu->setPosition({size.width - 14.f - WIDTH / 2, size.height - 18.f});
        menu->addChild(button);
        layer->addChild(menu, 10);
    }
}

class $modify(WMPlayLayer, PlayLayer) {
    static void onModify(auto& self) {
        // Run around Spam Buffer's hook, so its label exists once the original returns
        (void)self.setHookPriority("PlayLayer::setupHasCompleted", Priority::First);
    }

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();
        applyToLevel(this);
    }
};

class $modify(WMAlertLayer, FLAlertLayer) {
    void show() {
        // "SBConfigPopup" is the class name of the Spam Buffer menu
        FLAlertLayer* self = this;
        if (std::string_view(typeid(*self).name()).contains("SBConfigPopup")) {
            addButton(self);
        }
        FLAlertLayer::show();
    }
};

$on_mod(Loaded) {
    // Also react when it is changed on the Geode settings page
    listenForSettingChanges<bool>(SETTING, [](bool) {
        applyToLevel(PlayLayer::get());
    });
}
