
#include <Geode/Geode.hpp>
#include <filesystem>

using namespace geode::prelude;

$on_mod(Loaded) {
    auto mod = Mod::get();

    log::info("Custom Menu Music by MorphoYT loaded!");

    auto enabled =
        mod->getSettingValue<bool>("enabled");

    auto songID =
        mod->getSettingValue<std::string>("song-id");

    auto localFile =
        mod->getSettingValue<std::filesystem::path>("local-file");

    auto volume =
        mod->getSettingValue<double>("volume");

    log::info("Enabled: {}", enabled);
    log::info("Newgrounds ID: {}", songID);
    log::info("Local file: {}", localFile.string());
    log::info("Volume: {}", volume);

    if (!enabled) {
        log::info("Custom music is disabled.");
        return;
    }

    if (!localFile.empty()) {
        log::info("Local music selected.");
    }
    else if (!songID.empty()) {
        log::info("Newgrounds music selected.");
    }
    else {
        log::info("Using default Geometry Dash music.");
    }
}
