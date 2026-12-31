#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/MenuGameLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

constexpr int SKIP_TS = -1;

struct Bounty {
    IconType type;
    int icon;
    int col1;
    int col2;
    int glow;
};

static const std::vector<Bounty> bounties = {
    { IconType::Cube, 1, 3, 12, NONE },
};

class $modify(IconPlayer, PlayerObject) {
    struct Fields {
        int cube = 1, ship = 1, ball = 1, bird = 1;
        int dart = 1, robot = 1, spider = 1, swing = 1;
    };

    void updatePlayerFrame(int frame) {
        PlayerObject::updatePlayerFrame(frame);
        m_fields->cube = frame;
    }
    void updatePlayerShipFrame(int frame) {
        PlayerObject::updatePlayerShipFrame(frame);
        m_fields->ship = frame;
    }
    void updatePlayerRollFrame(int frame) {
        PlayerObject::updatePlayerRollFrame(frame);
        m_fields->ball = frame;
    }
    void updatePlayerBirdFrame(int frame) {
        PlayerObject::updatePlayerBirdFrame(frame);
        m_fields->bird = frame;
    }
    void updatePlayerDartFrame(int frame) {
        PlayerObject::updatePlayerDartFrame(frame);
        m_fields->dart = frame;
    }
    void updatePlayerSwingFrame(int frame) {
        PlayerObject::updatePlayerSwingFrame(frame);
        m_fields->swing = frame;
    }
    // fuck inline
    void createRobot(int frame) {
        PlayerObject::createRobot(frame);
        m_fields->robot = frame;
    }
    void createSpider(int frame) {
        PlayerObject::createSpider(frame);
        m_fields->spider = frame;
    }
};

static int colorId(ccColor3B const& color) {
    for (int i = 0; i <= 106; i++) {
        if (ccc3BEqual(GameManager::get()->colorForIdx(i), color)) return i;
    }
    return -2;
}

static Bounty describe(PlayerObject* player) {
    auto f = static_cast<IconPlayer*>(player)->m_fields.self();
    Bounty b { IconType::Cube, f->cube, 0, 0, NONE };

    if (player->m_isShip) { b.type = IconType::Ship; b.icon = f->ship; }
    else if (player->m_isBall) { b.type = IconType::Ball; b.icon = f->ball; }
    else if (player->m_isBird) { b.type = IconType::Ufo; b.icon = f->bird; }
    else if (player->m_isDart) { b.type = IconType::Wave; b.icon = f->dart; }
    else if (player->m_isRobot) { b.type = IconType::Robot; b.icon = f->robot; }
    else if (player->m_isSpider) { b.type = IconType::Spider; b.icon = f->spider; }
    else if (player->m_isSwing) { b.type = IconType::Swing; b.icon = f->swing; }
    b.col1 = colorId(player->m_playerColor1);
    b.col2 = colorId(player->m_playerColor2);
    if (player->m_hasGlow) { b.glow = colorId(player->m_hasCustomGlowColor ? player->m_glowColor : player->m_playerColor2); }
    return b;
}

static std::string scoreText() {
    return fmt::format("score: {}", Mod::get()->getSavedValue<int>("score", 0));
}

class $modify(MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto win = CCDirector::get()->getWinSize();
        auto label = CCLabelBMFont::create(scoreText().c_str(), "goldFont.fnt");
        label->setAnchorPoint({ 1.f, 1.f });
        label->setPosition({ win.width - 8.f, win.height - 6.f });
        label->setScale(.7f);
        label->setID("score-label"_spr);
        this->addChild(label, 10);
        return true;
    }
};
