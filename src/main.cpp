
#include <Geode/Geode.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/loader/SettingV3.hpp>

#include <filesystem>
#include <string>

using namespace geode::prelude;

namespace CustomMenuMusic {

    bool isApplying = false;

    bool isEnabled() {
        return Mod::get()->getSettingValue<bool>("enabled");
    }

    std::filesystem::path getLocalFile() {
        return Mod::get()->getSettingValue<std::filesystem::path>("local-file");
    }

    std::string getSongID() {
        return Mod::get()->getSettingValue<std::string>("song-id");
    }

    bool playLocalMusic() {
        auto file = getLocalFile();

        if (file.empty()) {
            return false;
        }

        if (!std::filesystem::exists(file)) {
            log::warn("Custom Menu Music: File does not exist: {}", file.string());
            return false;
        }

        auto extension = file.extension().string();

        if (extension != ".mp3" &&
            extension != ".MP3" &&
            extension != ".ogg" &&
            extension != ".OGG" &&
            extension != ".wav" &&
            extension != ".WAV") {
            log::warn("Custom Menu Music: Unsupported audio format.");
            return false;
        }

        auto path = file.string();

        FMODAudioEngine::sharedEngine()->playMusic(
            path,
            true,
            0.5f,
            0
        );

        log::info("Custom Menu Music: Playing {}", path);
        return true;
    }

    void applyMusic() {
        if (!isEnabled()) {
            GameManager::sharedState()->playMenuMusic();
            return;
        }

        if (playLocalMusic()) {
            return;
        }

        auto songID = getSongID();

        if (!songID.empty()) {
            log::warn(
                "Custom Menu Music: Newgrounds ID {} is saved, "
                "but Newgrounds audio retrieval is not configured.",
                songID
            );
        }

        // Safe fallback when no playable custom track is available.
        GameManager::sharedState()->playMenuMusic();
    }
}

class $modify(CustomMenuMusicGameManager, GameManager) {
    void playMenuMusic() {
        if (CustomMenuMusic::isApplying) {
            GameManager::playMenuMusic();
            return;
        }

        if (!CustomMenuMusic::isEnabled()) {
            GameManager::playMenuMusic();
            return;
        }

        if (CustomMenuMusic::playLocalMusic()) {
            return;
        }

        auto songID = CustomMenuMusic::getSongID();

        if (!songID.empty()) {
            log::warn(
                "Custom Menu Music: Newgrounds ID {} has no resolved audio.",
                songID
            );
        }

        GameManager::playMenuMusic();
    }
}

$on_mod(Loaded) {
    log::info("Custom Menu Music loaded!");

    // Apply the selected music when the Apply button is pressed.
    ButtonSettingPressedEventV3(
        Mod::get(),
        "music-actions"
    ).listen([](std::string buttonKey) {
        if (buttonKey != "apply") {
            return;
        }

        if (!CustomMenuMusic::isEnabled()) {
            log::warn("Custom Menu Music is disabled.");
            return;
        }

        CustomMenuMusic::isApplying = true;
        CustomMenuMusic::applyMusic();
        CustomMenuMusic::isApplying = false;
    }).leak();

    // Re-apply local music when the enable setting changes.
    listenForSettingChanges("enabled", [](bool enabled) {
        if (enabled) {
            CustomMenuMusic::applyMusic();
        }
        else {
            GameManager::sharedState()->playMenuMusic();
        }
    });
}
