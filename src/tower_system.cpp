#include "tower_system.hpp"

#include <algorithm>
#include <random>


TowerStats EffectiveStats(const GameState& state, const Tower& tower) {
    const TowerLevelStats& base = tower.def->levels[tower.level - 1];
    StatMods m = state.globalMods;
    auto it = state.typeMods.find(tower.def->id);
    if (it != state.typeMods.end()) {
        m.damage *= it->second.damage;
        m.range *= it->second.range;
        m.fireRate *= it->second.fireRate;
    }
    m.damage *= tower.bonus.damage;
    m.range *= tower.bonus.range;
    m.fireRate *= tower.bonus.fireRate;
    return TowerStats{base.damage * m.damage,       base.range * m.range,
                      base.fireRate * m.fireRate,   base.splashRadius,
                      base.slowFactor,              base.slowDuration,
                      tower.def->projectileSpeed};
}

bool LevelUpTower(GameState& state, int slot) {
    if (slot < 0 || slot >= static_cast<int>(state.slots.size())) return false;
    auto& maybeTower = state.slots[slot].tower;
    if (!maybeTower.has_value()) return false;
    if (maybeTower->level >= kTowerLevels) return false;

    ++maybeTower->level;
    return true;
}

bool CanMerge(const GameState& state, int slotA, int slotB) {
    if (slotA == slotB) return false;
    if (slotA < 0 || slotA >= static_cast<int>(state.slots.size())) return false;
    if (slotB < 0 || slotB >= static_cast<int>(state.slots.size())) return false;

    const auto& optA = state.slots[slotA].tower;
    const auto& optB = state.slots[slotB].tower;
    if (!optA.has_value() || !optB.has_value()) return false;
    if (!optA->def || !optB->def) return false;
    if (optA->def->id != optB->def->id) return false;
    if (optA->level != optB->level) return false;
    if (optA->level >= kTowerLevels) return false;

    return true;
}

bool MergeTowers(GameState& state, int slotA, int slotB, const Effect& merge) {
    if (!CanMerge(state, slotA, slotB)) return false;

    Tower& target = *state.slots[slotA].tower;
    ++target.level;
    state.slots[slotB].tower.reset();

    if (merge.bonusChance > 0.0f) {
        std::uniform_real_distribution<float> dist(0.0f, 1.0f);
        if (dist(state.rng) < merge.bonusChance) {
            float* statBonus = nullptr;
            switch (merge.bonusStat) {
                case BuffStat::Damage:   statBonus = &target.bonus.damage; break;
                case BuffStat::Range:    statBonus = &target.bonus.range; break;
                case BuffStat::FireRate: statBonus = &target.bonus.fireRate; break;
            }
            if (statBonus) {
                *statBonus = std::min(kMaxMergeBonus, (*statBonus) * merge.bonusValue);
            }
        }
    }
    return true;
}

bool ChangeTowerType(GameState& state, int slot, const std::string& towerId) {
    if (slot < 0 || slot >= static_cast<int>(state.slots.size())) return false;
    auto& maybeTower = state.slots[slot].tower;
    if (!maybeTower.has_value()) return false;

    const TowerDef* nextDef = state.data.FindTower(towerId);
    if (!nextDef) return false;
    if (maybeTower->def && maybeTower->def->id == towerId) return false;

    maybeTower->def = nextDef;
    maybeTower->cooldown = 0.0f;
    return true;
}

void UpdateTowers(GameState& state, float dt) {
    (void)state; (void)dt;
    // TODO(tower): see tower_system.hpp.
}

void DrawTowers(const GameState& state, const Assets& assets) {
    (void)state; (void)assets;
    // TODO(tower): draw sprite "tower_<id>" with assets.DrawSprite, else a coloured shape.
}
