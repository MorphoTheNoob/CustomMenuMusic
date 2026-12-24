
#include <Geode/Geode.hpp>
#include <Geode/modify/FMODAudioEngine.hpp>

#include <filesystem>

using namespace geode::prelude;

class $modify(CustomMusicEngine, FMODAudioEngine) {
    void playMusic(
        gd::string path,
        bool shouldLoop,
        float fadeInTime,
        int channel
    ) {
        auto mod = Mod::get();

        // Custom music disabled: use original GD music.
        if (!mod->getSettingValue<bool>("enabled")) {
            FMODAudioEngine::playMusic(
                path,
                shouldLoop,
                fadeInTime,
                channel
            );
            return;
        }

        // Get selected local audio file.
        auto localFile =
            mod->getSettingValue<std::filesystem::path>("local-file");

        // Local file has priority.
        if (!localFile.empty() &&
            std::filesystem::exists(localFile)) {

            log::info(
                "Playing custom menu music: {}",
                localFile.string()
            );

            FMODAudioEngine::playMusic(
                localFile.string(),
                true,
                fadeInTime,
                channel
            );

            return;
        }

        // Newgrounds ID (resolution not implemented yet).
        auto songID =
            mod->getSettingValue<std::string>("song-id");

        if (!songID.empty()) {
            log::info(
                "Newgrounds song selected: {}",
                songID
            );

            log::warn(
                "Newgrounds playback is not implemented yet."
            );
        }

        // No usable custom file: original GD music.
        FMODAudioEngine::playMusic(
            path,
            shouldLoop,
            fadeInTime,
            channel
        );
    }
};

$on_mod(Loaded) {
    log::info("================================");
    log::info("Custom Menu Music loaded!");
    log::info("Developer: MorphoYT");
    log::info("================================");
}
