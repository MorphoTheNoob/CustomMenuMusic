
#include <Geode/Geode.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <Geode/modify/GameManager.hpp>

#include <filesystem>
#include <string>
#include <cctype>

using namespace geode::prelude;

namespace CustomMenuMusic {

    bool isValidMusicFile() {
#if defined(GEODE_IS_WINDOWS) || defined(GEODE_IS_MACOS)

        auto mod = Mod::get();

        if (!mod->getSettingValue<bool>("enabled")) {
            return false;
        }

        auto path = mod->getSettingValue<std::filesystem::path>("music-file");

        if (path.empty()) {
            return false;
        }

        std::error_code ec;

        if (!std::filesystem::is_regular_file(path, ec) || ec) {
            return false;
        }

        auto extension = path.extension().string();

        for (auto& c : extension) {
            c = static_cast<char>(
                std::tolower(static_cast<unsigned char>(c))
            );
        }

        return extension == ".mp3" ||
               extension == ".ogg" ||
               extension == ".wav";

#else
        return false;
#endif
    }

    bool playCustomMusic() {
#if defined(GEODE_IS_WINDOWS) || defined(GEODE_IS_MACOS)

        if (!isValidMusicFile()) {
            return false;
        }

        auto path = Mod::get()->getSettingValue<std::filesystem::path>(
            "music-file"
        );

        FMODAudioEngine::sharedEngine()->playMusic(
            path.string(),
            true,
            1.0f,
            0
        );

        return true;

#else
        return false;
#endif
    }

    void applyMusic() {
        if (!playCustomMusic()) {
            GameManager::sharedState()->playMenuMusic();
        }
    }
}

class $modify(CustomMenuMusicGameManager, GameManager) {
    void playMenuMusic() {
        if (CustomMenuMusic::playCustomMusic()) {
            return;
        }

        GameManager::playMenuMusic();
    }
}

$on_mod(Loaded) {
    ButtonSettingPressedEventV3(
        Mod::get(),
        "apply-button"
    ).listen([](std::string buttonKey) {
        if (buttonKey != "apply") {
            return;
        }

        CustomMenuMusic::applyMusic();
    }).leak();

    listenForSettingChanges(
        "enabled",
        [](bool enabled) {
            GameManager::sharedState()->playMenuMusic();
        }
    );
}
