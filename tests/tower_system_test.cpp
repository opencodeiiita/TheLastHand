#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "card.hpp"
#include "game_data.hpp"
#include "game_state.hpp"
#include "tower.hpp"
#include "tower_system.hpp"

namespace {

int gPassed = 0;
int gFailed = 0;

void Check(bool cond, const std::string& name) {
    if (cond) {
        std::cout << "[PASS] " << name << "\n";
        ++gPassed;
    } else {
        std::cout << "[FAIL] " << name << "\n";
        ++gFailed;
    }
}

bool Approx(float a, float b, float eps = 1e-4f) {
    return std::fabs(a - b) <= eps;
}

TowerDef MakeTowerDef(const std::string& id, float baseDmg, float baseRange, float baseRate) {
    TowerDef def;
    def.id = id;
    def.name = id;
    def.damageType = "physical";
    def.projectileSpeed = 400.0f;
    for (int i = 0; i < kTowerLevels; ++i) {
        TowerLevelStats s;
        s.damage = baseDmg * static_cast<float>(i + 1);
        s.range = baseRange + 10.0f * static_cast<float>(i);
        s.fireRate = baseRate + 0.5f * static_cast<float>(i);
        def.levels.push_back(s);
    }
    return def;
}

struct TestFixture {
    GameData data;
    RunDef run;

    TestFixture() {
        DamageTypeDef phys;
        phys.id = "physical";
        phys.name = "Physical";
        data.damageTypes.push_back(phys);

        data.towers.push_back(MakeTowerDef("archer", 3.0f, 120.0f, 1.5f));
        data.towers.push_back(MakeTowerDef("cannon", 8.0f, 100.0f, 0.8f));
        data.towers.push_back(MakeTowerDef("frost", 2.0f, 110.0f, 1.2f));

        WaveSet ws;
        ws.id = "test_waves";
        data.waves.push_back(ws);

        LevelDef lv;
        lv.id = "test_level";
        lv.name = "Test Level";
        lv.waves = "test_waves";
        lv.startLives = 10;
        lv.path = {{0.0f, 0.0f}, {100.0f, 0.0f}};
        lv.slots = {
            {{10.0f, 10.0f}, "archer"},
            {{20.0f, 10.0f}, "archer"},
            {{30.0f, 10.0f}, "cannon"},
            {{40.0f, 10.0f}, "archer"},
        };
        data.levels.push_back(lv);

        run.id = "test_run";
        run.name = "Test Run";
        run.levels = {"test_level"};
        data.runs.push_back(run);
    }
};

void TestLevelUp() {
    TestFixture fx;
    GameState state(fx.data, fx.run, 42);

    Check(!LevelUpTower(state, -1), "LevelUpTower rejects negative slot");
    Check(!LevelUpTower(state, 99), "LevelUpTower rejects out-of-range slot");

    state.slots[3].tower.reset();
    Check(!LevelUpTower(state, 3), "LevelUpTower rejects empty slot");

    Check(LevelUpTower(state, 0), "LevelUpTower levels slot 0 from 1 to 2");
    Check(state.slots[0].tower->level == 2, "LevelUpTower sets level to 2");

    TowerStats statsLv2 = EffectiveStats(state, *state.slots[0].tower);
    Check(Approx(statsLv2.damage, 6.0f), "EffectiveStats reflects level 2 damage");

    Check(LevelUpTower(state, 0), "LevelUpTower levels slot 0 from 2 to 3");
    Check(state.slots[0].tower->level == kTowerLevels, "LevelUpTower reaches kTowerLevels");

    Check(!LevelUpTower(state, 0), "LevelUpTower rejects tower already at max level");
    Check(state.slots[0].tower->level == kTowerLevels, "Max level tower stays at kTowerLevels");
}

void TestCanMerge() {
    TestFixture fx;
    GameState state(fx.data, fx.run, 42);

    Check(!CanMerge(state, 0, 0), "CanMerge rejects same slot");
    Check(!CanMerge(state, -1, 0), "CanMerge rejects negative slotA");
    Check(!CanMerge(state, 0, 99), "CanMerge rejects out-of-range slotB");

    state.slots[3].tower.reset();
    Check(!CanMerge(state, 0, 3), "CanMerge rejects empty slotB");
    Check(!CanMerge(state, 3, 0), "CanMerge rejects empty slotA");

    Check(!CanMerge(state, 0, 2), "CanMerge rejects different tower types");

    Check(CanMerge(state, 0, 1), "CanMerge allows same type and level 1");

    state.slots[0].tower->level = 2;
    Check(!CanMerge(state, 0, 1), "CanMerge rejects different levels");

    state.slots[1].tower->level = 2;
    Check(CanMerge(state, 0, 1), "CanMerge allows same type and level 2");

    state.slots[0].tower->level = kTowerLevels;
    state.slots[1].tower->level = kTowerLevels;
    Check(!CanMerge(state, 0, 1), "CanMerge rejects towers already at max level");
}

void TestMergeTowers() {
    TestFixture fx;
    GameState state(fx.data, fx.run, 123);

    Effect noBonus;
    noBonus.type = EffectType::Merge;
    noBonus.target = "any";
    noBonus.bonusChance = 0.0f;
    noBonus.bonusStat = BuffStat::Damage;
    noBonus.bonusValue = 1.5f;

    // Invalid merge leaves state untouched
    Check(!MergeTowers(state, 0, 2, noBonus), "MergeTowers rejects different tower types");
    Check(state.slots[0].tower->level == 1 && state.slots[2].tower.has_value(),
          "Invalid MergeTowers leaves both slots unchanged");

    // Valid merge with bonusChance = 0
    Check(MergeTowers(state, 0, 1, noBonus), "MergeTowers succeeds with bonusChance = 0");
    Check(state.slots[0].tower.has_value() && state.slots[0].tower->level == 2,
          "MergeTowers raises slotA to level 2");
    Check(!state.slots[1].tower.has_value(), "MergeTowers clears slotB");
    Check(Approx(state.slots[0].tower->bonus.damage, 1.0f),
          "MergeTowers with bonusChance = 0 applies no bonus");

    // Valid merge with bonusChance = 1 on Damage, then verify cap at kMaxMergeBonus
    state.slots[3].tower->level = 2;
    Effect alwaysDmgBonus;
    alwaysDmgBonus.type = EffectType::Merge;
    alwaysDmgBonus.target = "any";
    alwaysDmgBonus.bonusChance = 1.0f;
    alwaysDmgBonus.bonusStat = BuffStat::Damage;
    alwaysDmgBonus.bonusValue = 1.6f;

    Check(MergeTowers(state, 0, 3, alwaysDmgBonus),
          "MergeTowers succeeds with bonusChance = 1 (level 2 -> 3)");
    Check(state.slots[0].tower->level == 3, "MergeTowers raises slotA to level 3");
    Check(!state.slots[3].tower.has_value(), "MergeTowers clears slotB (slot 3)");
    Check(Approx(state.slots[0].tower->bonus.damage, 1.6f),
          "MergeTowers with bonusChance = 1 applies damage bonus");

    // Test stacking and clamping at kMaxMergeBonus using a fresh pair
    GameState stateCap(fx.data, fx.run, 456);
    stateCap.slots[0].tower->bonus.range = 1.5f;
    Effect alwaysRangeBonus;
    alwaysRangeBonus.type = EffectType::Merge;
    alwaysRangeBonus.target = "any";
    alwaysRangeBonus.bonusChance = 1.0f;
    alwaysRangeBonus.bonusStat = BuffStat::Range;
    alwaysRangeBonus.bonusValue = 1.5f;

    Check(MergeTowers(stateCap, 0, 1, alwaysRangeBonus),
          "MergeTowers applies range bonus when bonusChance = 1");
    Check(Approx(stateCap.slots[0].tower->bonus.range, kMaxMergeBonus),
          "MergeTowers caps stacked bonus at kMaxMergeBonus");

    // Test FireRate bonus and deterministic RNG with bonusChance = 0.5
    GameState stateA(fx.data, fx.run, 999);
    GameState stateB(fx.data, fx.run, 999);
    Effect halfFireBonus;
    halfFireBonus.type = EffectType::Merge;
    halfFireBonus.target = "any";
    halfFireBonus.bonusChance = 0.5f;
    halfFireBonus.bonusStat = BuffStat::FireRate;
    halfFireBonus.bonusValue = 1.25f;

    Check(MergeTowers(stateA, 0, 1, halfFireBonus) && MergeTowers(stateB, 0, 1, halfFireBonus),
          "MergeTowers succeeds with bonusChance = 0.5");
    Check(Approx(stateA.slots[0].tower->bonus.fireRate, stateB.slots[0].tower->bonus.fireRate),
          "MergeTowers uses state.rng deterministically");
}

void TestChangeTowerType() {
    TestFixture fx;
    GameState state(fx.data, fx.run, 42);

    Check(!ChangeTowerType(state, -1, "cannon"), "ChangeTowerType rejects negative slot");
    Check(!ChangeTowerType(state, 99, "cannon"), "ChangeTowerType rejects out-of-range slot");

    state.slots[3].tower.reset();
    Check(!ChangeTowerType(state, 3, "cannon"), "ChangeTowerType rejects empty slot");

    state.slots[0].tower->level = 2;
    state.slots[0].tower->bonus.damage = 1.4f;
    state.slots[0].tower->cooldown = 0.75f;

    Check(!ChangeTowerType(state, 0, "nonexistent"), "ChangeTowerType rejects unknown tower id");
    Check(state.slots[0].tower->def->id == "archer" && Approx(state.slots[0].tower->cooldown, 0.75f),
          "Unknown tower id leaves tower unchanged");

    Check(!ChangeTowerType(state, 0, "archer"), "ChangeTowerType rejects same tower type");
    Check(Approx(state.slots[0].tower->cooldown, 0.75f),
          "Same tower type leaves cooldown unchanged");

    Check(ChangeTowerType(state, 0, "frost"), "ChangeTowerType switches archer to frost");
    Check(state.slots[0].tower->def->id == "frost", "Tower def updated to frost");
    Check(state.slots[0].tower->level == 2, "ChangeTowerType preserves level");
    Check(Approx(state.slots[0].tower->bonus.damage, 1.4f), "ChangeTowerType preserves merge bonus");
    Check(Approx(state.slots[0].tower->cooldown, 0.0f), "ChangeTowerType resets cooldown to 0");
}

}  // namespace

int main() {
    TestLevelUp();
    TestCanMerge();
    TestMergeTowers();
    TestChangeTowerType();

    std::cout << "\nSummary: " << gPassed << " passed, " << gFailed << " failed.\n";
    return gFailed == 0 ? 0 : 1;
}
