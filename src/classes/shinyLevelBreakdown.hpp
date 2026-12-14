#include "Geode/ui/Label.hpp"
#include "Geode/ui/Layout.hpp"
#include <Geode/Enums.hpp>
#include <fmt/format.h>
using namespace geode::prelude;
#include <Geode/Geode.hpp>

class ShinyLevelBreakdown : public Popup {
    protected:
    static inline const char* sprites[11] = {
        "shiny_easy_icon.png"_spr,
        "shiny_normal_icon.png"_spr,
        "shiny_hard_icon.png"_spr,
        "shiny_harder_icon.png"_spr,
        "shiny_insane_icon.png"_spr,
        "shiny_auto_icon.png"_spr,
        "shiny_easy_demon_icon.png"_spr,
        "shiny_medium_demon_icon.png"_spr,
        "shiny_hard_demon_icon.png"_spr,
        "shiny_insane_demon_icon.png"_spr,
        "shiny_extreme_demon_icon.png"_spr,
    };

    bool init(int shinyCounts[12], int mainLevelCount) {
        if (!Popup::init(300.f, 200.f, "GJ_square04.png")) return false;

        this->setTitle("Shiny Level Breakdown:");
        
        auto nonDemonShinies = CCNode::create();
        auto demonShinies = CCNode::create();
        
        auto layout = AxisLayout::create();
        layout->setGap(40.f);

        nonDemonShinies->setLayout(layout);
        demonShinies->setLayout(layout);

        for (int i = 0; i < 11; i++) {
            CCNode* shinyContainer = CCNode::create();
            shinyContainer->addChild(CCSprite::createWithSpriteFrameName(shinyCounts[i] ? sprites[i] : "shiny_unknown.png"_spr));

            auto countLabel = geode::Label::create(fmt::to_string(shinyCounts[i]), "goldFont.fnt");
            shinyContainer->addChild(countLabel);
            countLabel->setPositionY(-25);

            if (i >= 6) demonShinies->addChild(shinyContainer);
            else nonDemonShinies->addChild(shinyContainer);
        }

        m_mainLayer->addChild(nonDemonShinies);
        m_mainLayer->addChild(demonShinies);

        
        nonDemonShinies->setContentWidth(m_mainLayer->getContentWidth());
        demonShinies->setContentWidth(m_mainLayer->getContentWidth());
        
        nonDemonShinies->setPositionY(150.f);
        demonShinies->setPositionY(85.f);
        
        nonDemonShinies->updateLayout();
        demonShinies->updateLayout();
        
        auto mainLevelLabel = Label::create(mainLevelCount <= 22 
            ? fmt::format("{}/22 Main Levels Complete", mainLevelCount) 
            : fmt::format("{}/23 Main Levels Complete", mainLevelCount),
            "goldFont.fnt");

        m_mainLayer->addChild(mainLevelLabel);

        mainLevelLabel->setScale(0.7);

        mainLevelLabel->setPosition(m_mainLayer->getContentWidth()/2, 30.f);

        return true;
    }

    public:
    static ShinyLevelBreakdown* create(int shinyCounts[12], int mainLevelCount) {
        auto ret = new ShinyLevelBreakdown();
        if (ret->init(shinyCounts, mainLevelCount)) {
            ret->autorelease();
            return ret;
        }
        
        delete ret;
        return nullptr;
    };
};