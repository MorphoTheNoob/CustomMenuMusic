
#include <Geode/Geode.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/loader/SettingV3.hpp>

#include <filesystem>

using namespace geode::prelude;

namespace CustomMenuMusic {

    bool isEnabled() {
        return Mod::get()->getSettingValue<bool>("enabled");
    }

    std::filesystem::path getMusicFile() {
        return Mod::get()->getSettingValue<std::filesystem::path>("local-file");
    }

    bool playCustomMusic() {
        if (!isEnabled()) {
            return false;
        }

        auto file = getMusicFile();

        if (file.empty()) {
            return false;
        }

        std::error_code error;

        if (!std::filesystem::is_regular_file(file, error)) {
            log::warn("Custom Menu Music: File not found.");
            return false;
        }

        auto extension = file.extension().string();

        if (extension != ".mp3" &&
            extension != ".MP3" &&
            extension != ".ogg" &&
            extension != ".OGG" &&
            extension != ".wav" &&
            extension != ".WAV") {
            log::warn("Custom Menu Music: Unsupported file format.");
            return false;
        }

        FMODAudioEngine::sharedEngine()->playMusic(
            file.string(),
            true,
            0.5f,
            0
        );

        log::info("Custom Menu Music: Playing {}", file.string());

        return true;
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
    log::info("Custom Menu Music loaded!");

    ButtonSettingPressedEventV3(
        Mod::get(),
        "music-actions"
    ).listen([](std::string button) {
        if (button != "apply") {
            return;
        }

        GameManager::sharedState()->playMenuMusic();
    }).leak();

    listenForSettingChanges("enabled", [](bool enabled) {
        GameManager::sharedState()->playMenuMusic();
    });
}
