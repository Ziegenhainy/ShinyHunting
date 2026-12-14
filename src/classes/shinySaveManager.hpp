#pragma once
#include <Geode/Geode.hpp>

using namespace geode::prelude;


class ShinySaveManager {
    public:
    struct ShinyData {
        int likes;
        int difficulty;
        int stars;
        int demon_diff;

        bool operator==(const ShinyData other) const;
    };

    struct ShinyDataV2 {
        int likes;
        int difficulty;
        bool rated;
    };
    
    static ShinySaveManager* get();

    std::unordered_map<std::string, ShinyData> shinyCompletions;

    ShinyData shinyDataFromLvl(GJGameLevel* level);

    void updateShinyCompletions(GJGameLevel* level);

    void removeShiny(std::string id);

    void init();

    void migrateV1toV3Save();
    void migrateV2toV3Save();

    void saveData();
};


template<>
struct matjson::Serialize<ShinySaveManager::ShinyData> {
	static Result<ShinySaveManager::ShinyData> fromJson(matjson::Value const& value);

    static matjson::Value toJson(ShinySaveManager::ShinyData const& value);
};

template<>
struct matjson::Serialize<ShinySaveManager::ShinyDataV2> {
	static Result<ShinySaveManager::ShinyDataV2> fromJson(matjson::Value const& value);

    static matjson::Value toJson(ShinySaveManager::ShinyDataV2 const& value);

};