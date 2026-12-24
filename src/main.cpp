
#include <Geode/Geode.hpp>
#include <Geode/modify/GameManager.hpp>

using namespace geode::prelude;

class $modify(CustomMenuMusicGameManager, GameManager) {
    void playMenuMusic() {
        GameManager::playMenuMusic();

        auto mod = Mod::get();

        if (!mod->getSettingValue<bool>("enabled")) {
            return;
        }

        auto songID = mod->getSettingValue<std::string>("song-id");

        if (!songID.empty()) {
            log::info("Custom Menu Music: Newgrounds ID: {}", songID);
        }

        auto file = mod->getSettingValue<std::filesystem::path>("local-file");

        if (file.empty()) {
            return;
        }

        if (!std::filesystem::exists(file)) {
            log::warn("Custom Menu Music: Selected file does not exist.");
            return;
        }

        log::info("Custom Menu Music: Selected file: {}", file.string());

    }
};

$on_mod(Loaded) {
    log::info("Custom Menu Music loaded!");
    log::info("Developer: MorphoYT");
}
