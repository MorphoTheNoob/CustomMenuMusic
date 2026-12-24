
#include <Geode/Geode.hpp>
#include <Geode/modify/GameManager.hpp>

#include <filesystem>
#include <string>
#include <algorithm>
#include <cctype>

using namespace geode::prelude;

namespace CustomMenuMusic {

    bool isApplying = false;

    bool isEnabled() {
        return Mod::get()->getSettingValue<bool>("enabled");
    }

    float getVolume() {
        return static_cast<float>(
            Mod::get()->getSettingValue<double>("volume")
        );
    }

    bool shouldLoop() {
        return Mod::get()->getSettingValue<bool>("loop");
    }

    std::filesystem::path getLocalFile() {
        return Mod::get()->getSettingValue<std::filesystem::path>("local-file");
    }

    std::string getSongID() {
        return Mod::get()->getSettingValue<std::string>("song-id");
    }

    bool isSupportedFile(const std::filesystem::path& file) {
        auto extension = file.extension().string();

        std::transform(
            extension.begin(),
            extension.end(),
            extension.begin(),
            [](unsigned char c) {
                return static_cast<char>(std::tolower(c));
            }
        );

        return extension == ".mp3" ||
               extension == ".ogg" ||
               extension == ".wav";
    }

    bool playLocalMusic() {
        auto file = getLocalFile();

        if (file.empty()) {
            return false;
        }

        std::error_code error;

        if (!std::filesystem::exists(file, error) ||
            !std::filesystem::is_regular_file(file, error)) {
            log::warn("Custom Menu Music: Selected file does not exist.");
            return false;
        }

        if (!isSupportedFile(file)) {
            log::warn("Custom Menu Music: Unsupported audio format.");
            return false;
        }

        float volume = std::clamp(getVolume(), 0.0f, 1.0f);

        FMODAudioEngine::sharedEngine()->playMusic(
            file.string(),
            shouldLoop(),
            volume,
            0
        );

        log::info("Custom Menu Music: Playing {}", file.string());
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
                "Custom Menu Music: Newgrounds ID {} is not yet resolved.",
                songID
            );
        }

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

        GameManager::playMenuMusic();
    }
}

$on_mod(Loaded) {
    log::info("Custom Menu Music loaded!");

    ButtonSettingPressedEventV3(
        Mod::get(),
        "music-actions"
    ).listen([](std::string buttonKey) {
        if (buttonKey != "apply") {
            return;
        }

        CustomMenuMusic::isApplying = true;
        CustomMenuMusic::applyMusic();
        CustomMenuMusic::isApplying = false;
    }).leak();

    listenForSettingChanges("enabled", [](bool enabled) {
        if (enabled) {
            CustomMenuMusic::applyMusic();
        }
        else {
            GameManager::sharedState()->playMenuMusic();
        }
    });
}
