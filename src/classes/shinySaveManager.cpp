#include "shinySaveManager.hpp"

ShinySaveManager shinySaveManager = ShinySaveManager();

$on_mod(Loaded) {
    shinySaveManager.init();
}

$on_mod(DataSaved) {
    shinySaveManager.saveData();
}

ShinySaveManager* ShinySaveManager::get() {
    return &shinySaveManager;
}

bool ShinySaveManager::ShinyData::operator==(const ShinyData other) const {
    return (
        likes == other.likes &&
        difficulty == other.difficulty &&
        rated == other.rated
    );
}

ShinySaveManager::ShinyData ShinySaveManager::shinyDataFromLvl(GJGameLevel* level) {
    ShinyData shinyData = {
        .likes = level->m_likes,
        .difficulty = (int) level->m_difficulty,
        .rated = level->m_stars.value() >= 0
    };
    
    return shinyData;
}

        
void ShinySaveManager::updateShinyCompletions(GJGameLevel *level) {
    shinyCompletions.insert_or_assign(fmt::to_string(level->m_levelID.value()), shinyDataFromLvl(level));
}

void ShinySaveManager::init() {
    shinyCompletions = Mod::get()->getSavedValue<std::unordered_map<std::string, ShinyData>>("shiny-completions-V2");
    auto shinyCompletionsBackup = Mod::get()->getSavedValue<std::unordered_map<std::string, ShinyData>>("shiny-completions-V2-backup");
    if (shinyCompletionsBackup.size() > shinyCompletions.size())
        shinyCompletions = std::move(shinyCompletionsBackup);
    migrateV1toV2Save();
}

void ShinySaveManager::migrateV1toV2Save() {
    auto shinyCompletionsOld = Mod::get()->getSavedValue<std::unordered_set<int>>("shiny-completions");

    if (shinyCompletionsOld.empty()) return;

    for (auto id : shinyCompletionsOld) {
        auto level = LevelTools::getLevel(id, true);

        log::debug("{}", level->m_likes);
        shinyCompletions.insert_or_assign(fmt::to_string(id), shinyDataFromLvl(level));
    }

    Mod::get()->getSaveContainer().erase("shiny-completions");
}

void ShinySaveManager::saveData() {
    Mod::get()->setSavedValue("shiny-completions-V2-backup", shinyCompletions);
    Mod::get()->setSavedValue("shiny-completions-V2", shinyCompletions);
}

Result<ShinySaveManager::ShinyData> matjson::Serialize<ShinySaveManager::ShinyData>::fromJson(matjson::Value const& value) {
    GEODE_UNWRAP_INTO(int likes, value["likes"].asInt());
    GEODE_UNWRAP_INTO(int difficulty, value["difficulty"].asInt());
    GEODE_UNWRAP_INTO(bool rated, value["rated"].asBool());
    return Ok(ShinySaveManager::ShinyData{likes, difficulty, rated});
}

matjson::Value matjson::Serialize<ShinySaveManager::ShinyData>::toJson(ShinySaveManager::ShinyData const& value) {
    auto obj = matjson::Value();
    obj["likes"] = value.likes;
    obj["difficulty"] = value.difficulty;
    obj["rated"] = value.rated;
    return obj;
}