#pragma once

using namespace geode::prelude;


class ShinySaveManager {
    public:
    struct ShinyData {
        int likes;
        int difficulty;
        bool rated;
    
        bool operator==(const ShinyData other) const;
    };
    
    static ShinySaveManager* get();

    std::unordered_map<std::string, ShinyData> shinyCompletions;

    ShinyData shinyDataFromLvl(GJGameLevel* level);

    void updateShinyCompletions(GJGameLevel* level);

    void init();

    void migrateV1toV2Save();

    void saveData();
};

template<>
struct matjson::Serialize<ShinySaveManager::ShinyData> {
	static Result<ShinySaveManager::ShinyData> fromJson(matjson::Value const& value);

    static matjson::Value toJson(ShinySaveManager::ShinyData const& value);
};