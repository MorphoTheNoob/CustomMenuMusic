#include <Geode/Geode.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/binding/FMODAudioEngine.hpp>

#include <filesystem>
#include <string>
#include <cctype>
#include <system_error>

using namespace geode::prelude;

namespace CustomMenuMusic {

    bool isValidMusicFile() {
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
    }

    bool playCustomMusic() {
        if (!isValidMusicFile()) {
            return false;
        }

        auto path = Mod::get()->getSettingValue<std::filesystem::path>(
            "music-file"
        );

        FMODAudioEngine::sharedEngine()->playMusic(
            path.string(),
            true,
            0.0f,
            0
        );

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
};
