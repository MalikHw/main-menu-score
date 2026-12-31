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

static int colorId(ccColor3B const& color) {
    for (int i = 0; i <= 106; i++) {
        if (ccc3BEqual(GameManager::get()->colorForIdx(i), color)) return i;
    }
    return -2;
}

static std::string scoreText() {
    return fmt::format("score: {}", Mod::get()->getSavedValue<int>("score", 0));
}
