
#include <Geode/Geode.hpp>

using namespace geode::prelude;

$on_mod(Loaded) {
    log::info("Custom Menu Music by MorphoYT loaded!");

    auto songID =
        Mod::get()->getSettingValue<std::string>("song-id");

    log::info("Selected song ID: {}", songID);
}
