#include "shinySaveManager.hpp"
#include "Geode/utils/general.hpp"
#include <string>

using namespace geode::prelude;


$on_mod(Loaded) {
    ShinySaveManager::get()->init();
}

$on_mod(DataSaved) {
    ShinySaveManager::get()->saveData();
}

ShinySaveManager* ShinySaveManager::get() {
    auto static shinySaveManager = ShinySaveManager();
    return &shinySaveManager;
}

bool ShinySaveManager::ShinyData::operator==(const ShinyData other) const {
    return (
        likes == other.likes &&
        difficulty == other.difficulty &&
        stars == other.stars &&
        demon_diff == other.demon_diff
    );
}

ShinySaveManager::ShinyData ShinySaveManager::shinyDataFromLvl(GJGameLevel* level) {
    ShinyData shinyData = {
        .likes = level->m_likes,
        .difficulty = (int) level->m_difficulty,
        .stars = level->m_stars.value(),
        .demon_diff = level->m_demonDifficulty
    };
    
    return shinyData;
}

        
void ShinySaveManager::updateShinyCompletions(GJGameLevel *level) {
    shinyCompletions.insert_or_assign(fmt::to_string(level->m_levelID.value()), shinyDataFromLvl(level));
}

void ShinySaveManager::removeShiny(std::string id) {
    shinyCompletions.erase(id);
}

void ShinySaveManager::init() {
    shinyCompletions = Mod::get()->getSavedValue<std::unordered_map<std::string, ShinyData>>("shiny-completions-V3");
    auto shinyCompletionsBackup = Mod::get()->getSavedValue<std::unordered_map<std::string, ShinyData>>("shiny-completions-V3-backup");
    if (shinyCompletionsBackup.size() > shinyCompletions.size())
        shinyCompletions = std::move(shinyCompletionsBackup);
    migrateV1toV3Save();
    migrateV2toV3Save();
    ShinySaveManager::saveData();
}

void ShinySaveManager::migrateV1toV3Save() {
    auto shinyCompletionsOld = Mod::get()->getSavedValue<std::unordered_set<int>>("shiny-completions");
    log::debug("v1 to v3");
    if (shinyCompletionsOld.empty()) return;

    for (auto id : shinyCompletionsOld) {
        auto level = LevelTools::getLevel(id, true);

        log::debug("{}", level->m_likes);
        shinyCompletions.insert_or_assign(fmt::to_string(id), shinyDataFromLvl(level));
    }

    Mod::get()->getSaveContainer().erase("shiny-completions");
}

void ShinySaveManager::migrateV2toV3Save() {
    auto shinyCompletionsOld = Mod::get()->getSavedValue<std::unordered_map<std::string, ShinyDataV2>>("shiny-completions-V2");
    auto shinyCompletionsOldBackup = Mod::get()->getSavedValue<std::unordered_map<std::string, ShinyDataV2>>("shiny-completions-V2-backup");
    if (shinyCompletionsOldBackup.size() > shinyCompletionsOld.size())
        shinyCompletionsOld = std::move(shinyCompletionsOldBackup);

    if (shinyCompletionsOld.empty()) return;
    
    log::debug("v2 to v3, porting {} levels", shinyCompletionsOld.size());
    for (auto & [id, shinyDataV2] : shinyCompletionsOld) {
        log::debug("migrating {}", id);
        auto idRes = numFromString<int>(id);
        if (idRes.isErr()) continue;
        auto level = LevelTools::getLevel(idRes.unwrap(), true);

        shinyCompletions.insert_or_assign(id, ShinyData {
            .likes = shinyDataV2.likes,
            .difficulty = shinyDataV2.difficulty,
            .stars = level->m_stars,
            .demon_diff = level->m_demonDifficulty
        });
    }

    Mod::get()->getSaveContainer().erase("shiny-completions-V2");
    Mod::get()->getSaveContainer().erase("shiny-completions-V2-backup");
}

void ShinySaveManager::saveData() {
    Mod::get()->setSavedValue("shiny-completions-V3-backup", shinyCompletions);
    Mod::get()->setSavedValue("shiny-completions-V3", shinyCompletions);
}

Result<ShinySaveManager::ShinyData> matjson::Serialize<ShinySaveManager::ShinyData>::fromJson(matjson::Value const& value) {
    GEODE_UNWRAP_INTO(int likes, value["likes"].asInt());
    GEODE_UNWRAP_INTO(int difficulty, value["difficulty"].asInt());
    GEODE_UNWRAP_INTO(int stars, value["stars"].asInt());
    GEODE_UNWRAP_INTO(int demon_diff, value["demon_diff"].asInt());
    return Ok(ShinySaveManager::ShinyData{likes, difficulty, stars, demon_diff});
}

matjson::Value matjson::Serialize<ShinySaveManager::ShinyData>::toJson(ShinySaveManager::ShinyData const& value) {
    auto obj = matjson::Value();
    obj["likes"] = value.likes;
    obj["difficulty"] = value.difficulty;
    obj["stars"] = value.stars;
    obj["demon_diff"] = value.demon_diff;
    return obj;
}

Result<ShinySaveManager::ShinyDataV2> matjson::Serialize<ShinySaveManager::ShinyDataV2>::fromJson(matjson::Value const& value) {
    GEODE_UNWRAP_INTO(int likes, value["likes"].asInt());
    GEODE_UNWRAP_INTO(int difficulty, value["difficulty"].asInt());
    GEODE_UNWRAP_INTO(bool rated, value["rated"].asBool());
    return Ok(ShinySaveManager::ShinyDataV2{likes, difficulty, rated});
}