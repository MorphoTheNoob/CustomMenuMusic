
#include <Geode/Geode.hpp>
#include <Geode/modify/GameManager.hpp>

#include <filesystem>

using namespace geode::prelude;

class $modify(CustomMenuMusicGameManager, GameManager) {

    void playMenuMusic() {

        // Play original menu music first.
        GameManager::playMenuMusic();

        auto mod = Mod::get();

        // Check whether custom music is enabled.
        if (!mod->getSettingValue<bool>("enabled")) {
            return;
        }

        // Get selected local file.
        auto localFile =
            mod->getSettingValue<std::filesystem::path>("local-file");

        // Get Newgrounds song ID.
        auto songID =
            mod->getSettingValue<std::string>("song-id");

        // Local music has priority.
        if (!localFile.empty() &&
            std::filesystem::exists(localFile)) {

            log::info(
                "Custom Menu Music: Playing {}",
                localFile.string()
            );

            FMODAudioEngine::sharedEngine()->playMusic(
                gd::string(localFile.string()),
                true,
                0.0f,
                0
            );

            return;
        }

        // Newgrounds integration will be implemented separately.
        if (!songID.empty()) {

            log::info(
                "Custom Menu Music: Newgrounds ID {}",
                songID
            );

            log::warn(
                "Newgrounds audio resolution is not implemented yet."
            );
        }
    }
};

$on_mod(Loaded) {

    log::info("--------------------------------");
    log::info("Custom Menu Music loaded!");
    log::info("Developer: MorphoYT");
    log::info("--------------------------------");

}
