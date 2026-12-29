// Copyright (c) 2026 huyngolol. All rights reserved.
// Complete Beequip dataset (41 Beequips: 22 Regular + 19 Beesmas)
// Requirements verified against Bee Swarm Simulator Fandom Wiki.
// Base/Hive stat ranges sourced from BSS_Max_Stats_HOAN_THIEN (2).txt.

#pragma once

#include "bee_catalog.h"
#include "stats_catalog.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

enum class BeequipStatTarget
{
	NoteOnly,
	BeeGatherAdd,
	BeeGatherPct,
	BeeConvertAdd,
	BeeConvertPct,
	BeeAttackAdd,
	BeeAttackPct,
	BeeSpeedAdd,
	BeeSpeedPct,
	BeeEnergyAdd,
	BeeEnergyPct,
	HiveStat
};

struct BeequipStatRoll
{
	std::wstring_view label;
	double minValue = 0.0;
	double maxValue = 0.0;
	std::wstring_view unit;            // L"", L"%", L"x"
	BeequipStatTarget target = BeequipStatTarget::NoteOnly;
	StatKey hiveKey = StatKey::PollenTotal; // Used only when target == HiveStat
	bool isHiveBonus = false;
	bool isRange = false;              // True when exact min-max range is documented

	double Evaluate(int scalePercent) const noexcept
	{
		if (!isRange)
		{
			return maxValue;
		}
		auto t = (std::clamp)(scalePercent, 0, 100) / 100.0;
		return minValue + (maxValue - minValue) * t;
	}
};

struct BeequipDefinition
{
	std::wstring_view name;
	std::wstring_view group;           // L"Regular" or L"Beesmas"
	int minLevel = 1;
	int maxPerHive = 1;
	std::wstring_view colorReq;        // L"", L"red", L"blue", L"white"
	std::wstring_view rarityReq;       // L"", L"common,rare", L"common,rare,epic", L"rare,epic", L"rare,epic,legendary", L"legendary"
	std::vector<BeeType> allowedBees;  // If non-empty, ONLY these specific bee types may equip it
	bool requireGifted = false;
	bool requireAnyMutation = false;
	std::wstring_view requireMutation; // L"", L"Convert Amount", L"Energy"
	std::wstring_view requireAbility;  // L"", L"Bomb", L"Blue Bomb", L"Boost"
	std::wstring_view reqSummary;
	std::vector<BeequipStatRoll> stats;
};

inline bool BeeHasBombAbility(BeeType type) noexcept
{
	switch (type)
	{
	case BeeType::Bomber:
	case BeeType::Bubble:
	case BeeType::Bucko:
	case BeeType::Bumble:
	case BeeType::Buoyant:
	case BeeType::Cool:
	case BeeType::Demo:
	case BeeType::Demon:
	case BeeType::Diamond:
	case BeeType::Frosty:
	case BeeType::Fuzzy:
	case BeeType::Puppy:
	case BeeType::Rad:
	case BeeType::Rascal:
	case BeeType::Riley:
	case BeeType::Shy:
	case BeeType::Spicy:
		return true;
	default:
		return false;
	}
}

inline bool BeeHasBlueBombAbility(BeeType type) noexcept
{
	switch (type)
	{
	case BeeType::Bubble:
	case BeeType::Bucko:
	case BeeType::Buoyant:
	case BeeType::Cobalt:
	case BeeType::Cool:
	case BeeType::Diamond:
	case BeeType::Frosty:
	case BeeType::Vicious:
		return true;
	default:
		return false;
	}
}

inline bool BeeHasBoostAbility(BeeType type) noexcept
{
	switch (type)
	{
	case BeeType::Bucko:
	case BeeType::Buoyant:
	case BeeType::Cobalt:
	case BeeType::Cool:
	case BeeType::Diamond:
	case BeeType::Festive:
	case BeeType::Precise:
	case BeeType::Rad:
	case BeeType::Riley:
	case BeeType::Shy:
	case BeeType::Spicy:
	case BeeType::Tadpole:
	case BeeType::Windy:
		return true;
	default:
		return false;
	}
}

inline bool BeeMatchesRarityList(std::wstring_view beeRarity, std::wstring_view reqList) noexcept
{
	if (reqList.empty())
	{
		return true;
	}
	std::size_t start = 0;
	while (start < reqList.size())
	{
		auto comma = reqList.find(L',', start);
		auto token = comma == std::wstring_view::npos
			? reqList.substr(start)
			: reqList.substr(start, comma - start);
		if (token == beeRarity)
		{
			return true;
		}
		if (comma == std::wstring_view::npos)
		{
			break;
		}
		start = comma + 1;
	}
	return false;
}

inline std::wstring FormatAllowedBees(std::vector<BeeType> const& bees)
{
	std::wstring result;
	for (std::size_t i = 0; i < bees.size(); ++i)
	{
		if (i > 0) result += L", ";
		auto def = FindBeeDefinition(bees[i]);
		result += def ? std::wstring(def->name) : L"Unknown";
	}
	return result;
}

inline std::wstring FormatBeequipRollValue(BeequipStatRoll const& roll, int scalePercent)
{
	auto value = roll.Evaluate(scalePercent);
	std::wostringstream ss;
	if (roll.unit == L"x")
	{
		ss << L"x" << std::fixed << std::setprecision(2) << value;
		return ss.str();
	}
	if (value >= 0.0)
	{
		ss << L"+";
	}
	if (std::abs(value) >= 100.0 || std::abs(value - std::round(value)) < 1e-6)
	{
		ss << std::fixed << std::setprecision(0) << value;
	}
	else if (std::abs(value * 10.0 - std::round(value * 10.0)) < 1e-6)
	{
		ss << std::fixed << std::setprecision(1) << value;
	}
	else
	{
		ss << std::fixed << std::setprecision(2) << value;
	}
	ss << roll.unit;
	return ss.str();
}

inline std::wstring FormatBeequipSummary(
	BeequipDefinition const& bq,
	int scalePercent,
	bool hiveOnly)
{
	std::wstring out;
	for (auto const& s : bq.stats)
	{
		if (s.isHiveBonus != hiveOnly)
		{
			continue;
		}
		if (!out.empty())
		{
			out += L" | ";
		}
		out += std::wstring(s.label) + L" " + FormatBeequipRollValue(s, scalePercent);
		if (s.isRange)
		{
			std::wostringstream rs;
			if (std::abs(s.minValue - std::round(s.minValue)) < 1e-6
				&& std::abs(s.maxValue - std::round(s.maxValue)) < 1e-6)
			{
				rs << L" [" << static_cast<long long>(std::llround(s.minValue))
				   << L"~" << static_cast<long long>(std::llround(s.maxValue))
				   << s.unit << L"]";
			}
			else
			{
				rs << L" [" << std::fixed << std::setprecision(2) << s.minValue
				   << L"~" << s.maxValue << s.unit << L"]";
			}
			out += rs.str();
		}
	}
	return out.empty() ? L"None" : out;
}

inline std::vector<BeequipDefinition> const& KnownBeequips()
{
	using T = BeequipStatTarget;
	using K = StatKey;
	static std::vector<BeequipDefinition> const list = {
		// ---- Regular Beequips (22) ----
		{
			L"Thimble", L"Regular", 3, 3, L"", L"", {}, false, false, L"", L"",
			L"Lv3+ | Any bee | max 3/hive",
			{
				{ L"Convert Amount", 40, 40, L"", T::BeeConvertAdd, K::PollenTotal, false, false },
				{ L"Convert", 5, 5, L"%", T::BeeConvertPct, K::PollenTotal, false, false },
				{ L"Convert Rate", 1, 1, L"%", T::HiveStat, K::ConvertRate, true, false }
			}
		},
		{
			L"Sweatband", L"Regular", 5, 3, L"", L"", {}, false, false, L"", L"",
			L"Lv5+ | Any bee | max 3/hive",
			{
				{ L"Energy", 20, 20, L"%", T::BeeEnergyPct, K::PollenTotal, false, false },
				{ L"R/W/B Gather", 20, 20, L"%", T::BeeGatherPct, K::PollenTotal, false, false },
				{ L"Red Pollen", 1, 1, L"%", T::HiveStat, K::RedPollen, true, false },
				{ L"White Pollen", 1, 1, L"%", T::HiveStat, K::WhitePollen, true, false },
				{ L"Blue Pollen", 1, 1, L"%", T::HiveStat, K::BluePollen, true, false }
			}
		},
		{
			L"Bandage", L"Regular", 3, 3, L"", L"", {}, false, false, L"", L"",
			L"Lv3+ | Any bee | max 3/hive",
			{
				{ L"Gather", 6, 6, L"", T::BeeGatherAdd, K::PollenTotal, false, false },
				{ L"Energy", 10, 10, L"%", T::BeeEnergyPct, K::PollenTotal, false, false },
				{ L"Bee Attack", 1, 3, L"%", T::BeeAttackPct, K::PollenTotal, false, true },
				{ L"Attack Mult (Caustic)", 1.01, 1.01, L"x", T::NoteOnly, K::AttackMultiplier, true, false }
			}
		},
		{
			L"Thumbtack", L"Regular", 6, 2, L"red", L"", {}, false, false, L"", L"",
			L"Lv6+ | Red bees only | max 2/hive",
			{
				{ L"Gather", 3, 3, L"", T::BeeGatherAdd, K::PollenTotal, false, false },
				{ L"Crit Power", 10, 10, L"%", T::NoteOnly, K::CriticalPower, false, false },
				{ L"Bee Attack", 2, 5, L"%", T::BeeAttackPct, K::PollenTotal, false, true },
				{ L"Bee Attack", 1, 1, L"", T::HiveStat, K::BeeAttack, true, false },
				{ L"Red Bee Attack", 1, 3, L"%", T::HiveStat, K::RedBeeAttack, true, true }
			}
		},
		{
			L"Paperclip", L"Regular", 7, 2, L"", L"rare,epic", {}, false, false, L"", L"",
			L"Lv7+ | Rare/Epic only | max 2/hive",
			{
				{ L"Ability Rate", 3, 3, L"%", T::NoteOnly, K::BeeAbilityRate, false, false },
				{ L"Ability Pollen", 15, 15, L"%", T::NoteOnly, K::BeeAbilityPollen, false, false },
				{ L"Token Lifespan", 1, 3, L"%", T::HiveStat, K::AbilityTokenLifespan, true, true }
			}
		},
		{
			L"Camo Bandana", L"Regular", 8, 3, L"", L"", {}, false, false, L"", L"Bomb",
			L"Lv8+ | Bomb ability bees | max 3/hive",
			{
				{ L"Gather", 15, 15, L"%", T::BeeGatherPct, K::PollenTotal, false, false },
				{ L"Buzz Bomb", 25, 25, L"%", T::NoteOnly, K::BuzzBombPollen, false, false },
				{ L"Bee Attack", 1, 1, L"", T::BeeAttackAdd, K::PollenTotal, false, false },
				{ L"Buzz Bomb Pollen", 2, 5, L"%", T::HiveStat, K::BuzzBombPollen, true, true },
				{ L"Pumpkin/Coconut Cap", 4, 8, L"%", T::NoteOnly, K::PollenTotal, true, true }
			}
		},
		{
			L"Bottle Cap", L"Regular", 4, 2, L"", L"common,rare", {}, false, false, L"", L"",
			L"Lv4+ | Common/Rare only | max 2/hive",
			{
				{ L"Convert", 20, 20, L"", T::BeeConvertAdd, K::PollenTotal, false, false },
				{ L"Crit Chance", 2, 2, L"%", T::NoteOnly, K::CriticalChance, false, false },
				{ L"Crit Power", 5, 10, L"%", T::NoteOnly, K::CriticalPower, false, true },
				{ L"Critical Power", 2, 3, L"%", T::HiveStat, K::CriticalPower, true, true }
			}
		},
		{
			L"Smiley Sticker", L"Regular", 7, 2, L"", L"", {}, true, false, L"", L"",
			L"Lv7+ | Gifted only | max 2/hive",
			{
				{ L"Energy", 25, 25, L"%", T::BeeEnergyPct, K::PollenTotal, false, false },
				{ L"Bomb Pollen", 20, 20, L"%", T::NoteOnly, K::BombPollen, false, false },
				{ L"Mark Duration", 5, 10, L"%", T::NoteOnly, K::MarkDuration, false, true },
				{ L"Mark Duration", 1, 1, L"%", T::HiveStat, K::MarkDuration, true, false }
			}
		},
		{
			L"Whistle", L"Regular", 8, 1, L"", L"",
			{ BeeType::Brave, BeeType::Commander, BeeType::Rascal, BeeType::Demo, BeeType::Cool, BeeType::Rage },
			false, false, L"", L"",
			L"Lv8+ | Brave/Commander/Rascal/Demo/Cool/Rage | max 1/hive",
			{
				{ L"Movespeed", 10, 10, L"%", T::BeeSpeedPct, K::PollenTotal, false, false },
				{ L"Crit Power", 25, 25, L"%", T::NoteOnly, K::CriticalPower, false, false },
				{ L"Energy", -55, -45, L"%", T::BeeEnergyPct, K::PollenTotal, false, true },
				{ L"Grants Haste", 1, 1, L"", T::NoteOnly, K::PollenTotal, true, false }
			}
		},
		{
			L"Kazoo", L"Regular", 9, 1, L"", L"",
			{ BeeType::Brave, BeeType::Bumble, BeeType::Bubble, BeeType::Riley, BeeType::Shocked, BeeType::Buoyant },
			false, false, L"", L"",
			L"Lv9+ | Brave/Bumble/Bubble/Riley/Shocked/Buoyant | max 1/hive",
			{
				{ L"Convert", 30, 30, L"%", T::BeeConvertPct, K::PollenTotal, false, false },
				{ L"Crit Power", 30, 30, L"%", T::NoteOnly, K::CriticalPower, false, false },
				{ L"Energy", -55, -45, L"%", T::BeeEnergyPct, K::PollenTotal, false, true },
				{ L"Critical Power", 2, 5, L"%", T::HiveStat, K::CriticalPower, true, true }
			}
		},
		{
			L"Charm Bracelet", L"Regular", 12, 1, L"", L"legendary", {}, false, false, L"", L"",
			L"Lv12+ | Legendary only | max 1/hive",
			{
				{ L"Convert", 20, 20, L"%", T::BeeConvertPct, K::PollenTotal, false, false },
				{ L"Crit Chance", 15, 15, L"%", T::NoteOnly, K::CriticalChance, false, false },
				{ L"Mark Duration", 4, 8, L"%", T::NoteOnly, K::MarkDuration, false, true },
				{ L"Ability Rate", 3, 6, L"%", T::NoteOnly, K::BeeAbilityRate, false, true },
				{ L"Loot Luck", 1, 1, L"%", T::HiveStat, K::LootLuck, true, false },
				{ L"Honey at Hive", 1, 1, L"%", T::HiveStat, K::HoneyAtHive, true, false },
				{ L"Honey From Tokens", 1, 1, L"%", T::HiveStat, K::HoneyFromToken, true, false },
				{ L"Convert Rate at Hive", 1, 1, L"%", T::HiveStat, K::ConvertRateAtHive, true, false },
				{ L"Field Pollen (4 fields)", 1, 2, L"%", T::NoteOnly, K::PollenTotal, true, true }
			}
		},
		{
			L"Beret", L"Regular", 11, 2, L"blue", L"", {}, false, false, L"", L"",
			L"Lv11+ | Blue bees only | max 2/hive",
			{
				{ L"Convert", 20, 20, L"", T::BeeConvertAdd, K::PollenTotal, false, false },
				{ L"Convert", 10, 10, L"%", T::BeeConvertPct, K::PollenTotal, false, false },
				{ L"Ability Pollen", 1, 5, L"%", T::HiveStat, K::BeeAbilityPollen, true, true },
				{ L"Capacity", 10000, 20000, L"", T::HiveStat, K::Capacity, true, true }
			}
		},
		{
			L"Bang Snap", L"Regular", 10, 1, L"", L"common,rare,epic", {}, false, false, L"", L"",
			L"Lv10+ | Common/Rare/Epic | max 1/hive",
			{
				{ L"Bomb Pollen", 15, 15, L"%", T::NoteOnly, K::BombPollen, false, false },
				{ L"Crit Chance", 3, 3, L"%", T::NoteOnly, K::CriticalChance, false, false },
				{ L"Grants Bomb", 1, 1, L"", T::NoteOnly, K::PollenTotal, true, false }
			}
		},
		{
			L"Bead Lizard", L"Regular", 9, 1, L"", L"common,rare", {}, false, false, L"", L"",
			L"Lv9+ | Common/Rare only | max 1/hive",
			{
				{ L"Convert", 30, 30, L"%", T::BeeConvertPct, K::PollenTotal, false, false },
				{ L"Gathering Flames", 12, 12, L"%", T::NoteOnly, K::FlamePollen, false, false },
				{ L"Gathering Bubbles", 8, 12, L"%", T::NoteOnly, K::BubblePollen, false, true }
			}
		},
		{
			L"Pink Shades", L"Regular", 10, 1, L"", L"",
			{ BeeType::Basic, BeeType::Rad, BeeType::Bomber, BeeType::Demo, BeeType::Honey, BeeType::Shy },
			true, false, L"", L"",
			L"Lv10+ | Gifted | Basic/Rad/Bomber/Demo/Honey/Shy | max 1/hive",
			{
				{ L"Ability Pollen", 25, 25, L"%", T::NoteOnly, K::BeeAbilityPollen, false, false },
				{ L"Crit Power", 50, 50, L"%", T::NoteOnly, K::CriticalPower, false, false },
				{ L"Crit Chance", 20, 30, L"%", T::NoteOnly, K::CriticalChance, false, true },
				{ L"Super-Crit", 10, 15, L"%", T::NoteOnly, K::SuperCritChance, false, true }
			}
		},
		{
			L"Lei", L"Regular", 14, 1, L"", L"",
			{ BeeType::Basic, BeeType::Looker, BeeType::Stubborn, BeeType::Hasty, BeeType::Exhausted },
			false, false, L"", L"",
			L"Lv14+ | Basic/Looker/Stubborn/Hasty/Exhausted | max 1/hive",
			{
				{ L"Gather", 20, 20, L"", T::BeeGatherAdd, K::PollenTotal, false, false },
				{ L"Gather", 20, 20, L"%", T::BeeGatherPct, K::PollenTotal, false, false },
				{ L"Gather Pollination", 20, 30, L"%", T::NoteOnly, K::PollenTotal, false, true },
				{ L"Ability Rate", 1, 1, L"%", T::NoteOnly, K::BeeAbilityRate, false, false },
				{ L"Field Pollen (4 fields)", 3, 5, L"%", T::NoteOnly, K::PollenTotal, true, true }
			}
		},
		{
			L"Demon Talisman", L"Regular", 13, 1, L"red", L"", { BeeType::Demon }, false, true, L"", L"",
			L"Lv13+ | Mutated Demon Bee only | max 1/hive",
			{
				{ L"Attack", 70, 70, L"%", T::BeeAttackPct, K::PollenTotal, false, false },
				{ L"Gather", 70, 70, L"%", T::BeeGatherPct, K::PollenTotal, false, false },
				{ L"Ability Pollen", 70, 70, L"%", T::NoteOnly, K::BeeAbilityPollen, false, false },
				{ L"Gathering Flames", 10, 15, L"%", T::NoteOnly, K::FlamePollen, false, true },
				{ L"Super-Crit", 5, 10, L"%", T::NoteOnly, K::SuperCritChance, false, true },
				{ L"Movespeed", -40, -30, L"%", T::BeeSpeedPct, K::PollenTotal, false, true },
				{ L"Energy", -80, -70, L"%", T::BeeEnergyPct, K::PollenTotal, false, true },
				{ L"Red Bomb Pollen", 7, 13, L"%", T::HiveStat, K::RedBombPollen, true, true },
				{ L"Flame Pollen", 7, 13, L"%", T::HiveStat, K::FlamePollen, true, true },
				{ L"Instant Red Bomb Conv", 6, 9, L"%", T::HiveStat, K::InstantBombConversion, true, true },
				{ L"Instant Flame Conv", 6, 9, L"%", T::HiveStat, K::InstantFlameConversion, true, true },
				{ L"Blue Pollen Penalty", 0.5, 0.5, L"x", T::NoteOnly, K::BluePollen, true, false }
			}
		},
		{
			L"Camphor Lip Balm", L"Regular", 12, 1, L"", L"",
			{ BeeType::Cool, BeeType::Stubborn, BeeType::Commander, BeeType::Bubble, BeeType::Crimson },
			false, false, L"", L"",
			L"Lv12+ | Cool/Stubborn/Commander/Bubble/Crimson | max 1/hive",
			{
				{ L"Gather", 30, 30, L"", T::BeeGatherAdd, K::PollenTotal, false, false },
				{ L"Crit Power", 70, 70, L"%", T::NoteOnly, K::CriticalPower, false, false },
				{ L"Bubble Pollen", 10, 15, L"%", T::HiveStat, K::BubblePollen, true, true },
				{ L"Pepper Pollen", 1.03, 1.05, L"x", T::NoteOnly, K::PollenTotal, true, true }
			}
		},
		{
			L"Autumn Sunhat", L"Regular", 16, 1, L"", L"",
			{ BeeType::Hasty, BeeType::Bumble, BeeType::Looker, BeeType::Exhausted, BeeType::Diamond, BeeType::Puppy },
			false, false, L"", L"",
			L"Lv16+ | Hasty/Bumble/Looker/Exhausted/Diamond/Puppy | max 1/hive",
			{
				{ L"Convert", 80, 80, L"", T::BeeConvertAdd, K::PollenTotal, false, false },
				{ L"Convert", 20, 20, L"%", T::BeeConvertPct, K::PollenTotal, false, false },
				{ L"White Gather", 40, 60, L"%", T::NoteOnly, K::WhitePollen, false, true },
				{ L"Ability Rate", 8, 15, L"%", T::NoteOnly, K::BeeAbilityRate, false, true },
				{ L"Capacity", 40000, 60000, L"", T::HiveStat, K::Capacity, true, true },
				{ L"White Field Cap", 6, 10, L"%", T::HiveStat, K::WhiteFieldCapacity, true, true },
				{ L"Sunflower/Pumpkin", 18, 24, L"%", T::NoteOnly, K::PollenTotal, true, true }
			}
		},
		{
			L"Rose Headband", L"Regular", 13, 1, L"", L"",
			{ BeeType::Basic, BeeType::Rascal, BeeType::Riley, BeeType::Diamond, BeeType::Windy, BeeType::Vicious },
			false, false, L"", L"",
			L"Lv13+ | Basic/Rascal/Riley/Diamond/Windy/Vicious | max 1/hive",
			{
				{ L"Attack", 4, 4, L"", T::BeeAttackAdd, K::PollenTotal, false, false },
				{ L"Convert", 60, 60, L"%", T::BeeConvertPct, K::PollenTotal, false, false },
				{ L"Gather Pollination", 10, 15, L"%", T::NoteOnly, K::PollenTotal, false, true },
				{ L"Ability Rate", 1, 2, L"%", T::NoteOnly, K::BeeAbilityRate, false, true },
				{ L"Crit Chance", 5, 10, L"%", T::NoteOnly, K::CriticalChance, false, true },
				{ L"Capacity", 20000, 30000, L"", T::HiveStat, K::Capacity, true, true },
				{ L"Red Field Cap", 6, 10, L"%", T::HiveStat, K::RedFieldCapacity, true, true },
				{ L"Rose Pollen", 14, 20, L"%", T::NoteOnly, K::PollenTotal, true, true }
			}
		},
		{
			L"Pink Eraser", L"Regular", 12, 1, L"", L"", {}, false, false, L"Convert Amount", L"",
			L"Lv12+ | Mut: Convert Amount | max 1/hive",
			{
				{ L"Convert", 40, 40, L"", T::BeeConvertAdd, K::PollenTotal, false, false },
				{ L"Instant Conv", 20, 20, L"%", T::NoteOnly, K::InstantConversion, false, false },
				{ L"Mark Duration", -90, -90, L"%", T::NoteOnly, K::MarkDuration, false, false },
				{ L"Instant Red Bomb Conv", 7, 10, L"%", T::HiveStat, K::InstantBombConversion, true, true },
				{ L"Instant Bee Gather", 3, 5, L"%", T::NoteOnly, K::InstantConversion, true, true }
			}
		},
		{
			L"Candy Ring", L"Regular", 14, 1, L"", L"",
			{ BeeType::Stubborn, BeeType::Bumble, BeeType::Honey, BeeType::Diamond, BeeType::Festive, BeeType::Gummy },
			false, false, L"", L"",
			L"Lv14+ | Stubborn/Bumble/Honey/Diamond/Festive/Gummy | max 1/hive",
			{
				{ L"Energy", 80, 80, L"", T::BeeEnergyAdd, K::PollenTotal, false, false },
				{ L"Convert", 30, 30, L"%", T::BeeConvertPct, K::PollenTotal, false, false },
				{ L"Ability Rate", 1, 2, L"%", T::NoteOnly, K::BeeAbilityRate, false, true },
				{ L"Honey at Hive", 2, 5, L"%", T::HiveStat, K::HoneyAtHive, true, true },
				{ L"Honey Per Goo", 1, 1, L"%", T::HiveStat, K::HoneyPerGoo, true, false }
			}
		},

		// ---- Beesmas Beequips (19) ----
		{
			L"Elf Cap", L"Beesmas", 3, 2, L"", L"", {}, false, false, L"", L"",
			L"Lv3+ | Any bee | Beesmas | max 2/hive",
			{
				{ L"Convert", 50, 50, L"", T::BeeConvertAdd, K::PollenTotal, false, false },
				{ L"Convert at Hive", 20, 20, L"%", T::NoteOnly, K::ConvertRateAtHive, false, false },
				{ L"Convert Rate at Hive", 1, 3, L"%", T::HiveStat, K::ConvertRateAtHive, true, true }
			}
		},
		{
			L"Single Mitten", L"Beesmas", 6, 3, L"", L"rare,epic,legendary", {}, false, false, L"", L"",
			L"Lv6+ | Rare/Epic/Legendary | Beesmas | max 3/hive",
			{
				{ L"Gather", 10, 10, L"", T::BeeGatherAdd, K::PollenTotal, false, false },
				{ L"Bomb Pollen", 15, 15, L"%", T::NoteOnly, K::BombPollen, false, false },
				{ L"Capacity", 7500, 10000, L"", T::HiveStat, K::Capacity, true, true }
			}
		},
		{
			L"Warm Scarf", L"Beesmas", 5, 3, L"", L"",
			{ BeeType::Basic, BeeType::Rad, BeeType::Exhausted, BeeType::Frosty, BeeType::Shy },
			false, false, L"", L"",
			L"Lv5+ | Basic/Rad/Exhausted/Frosty/Shy | Beesmas | max 3/hive",
			{
				{ L"Convert", 35, 35, L"%", T::BeeConvertPct, K::PollenTotal, false, false },
				{ L"Energy", 35, 35, L"%", T::BeeEnergyPct, K::PollenTotal, false, false },
				{ L"Red Field Cap", 1, 3, L"%", T::HiveStat, K::RedFieldCapacity, true, true },
				{ L"White Field Cap", 1, 3, L"%", T::HiveStat, K::WhiteFieldCapacity, true, true }
			}
		},
		{
			L"Peppermint Antennas", L"Beesmas", 7, 3, L"", L"", {}, false, false, L"", L"",
			L"Lv7+ | Any bee | Beesmas | max 3/hive",
			{
				{ L"Convert", 4, 4, L"%", T::BeeConvertPct, K::PollenTotal, false, false },
				{ L"Gather", 4, 4, L"%", T::BeeGatherPct, K::PollenTotal, false, false },
				{ L"Movespeed", 1, 1, L"%", T::BeeSpeedPct, K::PollenTotal, false, false },
				{ L"Ability Pollen", 1, 1, L"%", T::HiveStat, K::BeeAbilityPollen, true, false },
				{ L"Ability Rate", 1, 1, L"%", T::HiveStat, K::BeeAbilityRate, true, false }
			}
		},
		{
			L"Beesmas Top", L"Beesmas", 4, 3, L"", L"common,rare", {}, false, false, L"", L"",
			L"Lv4+ | Common/Rare only | Beesmas | max 3/hive",
			{
				{ L"Crit Chance", 10, 10, L"%", T::NoteOnly, K::CriticalChance, false, false },
				{ L"Ability Rate", 10, 10, L"%", T::NoteOnly, K::BeeAbilityRate, false, false },
				{ L"Energy", -25, -15, L"%", T::BeeEnergyPct, K::PollenTotal, false, true },
				{ L"Bee Attack", 1, 1, L"", T::BeeAttackAdd, K::PollenTotal, false, false },
				{ L"Critical Power", 2, 5, L"%", T::HiveStat, K::CriticalPower, true, true }
			}
		},
		{
			L"Pinecone", L"Beesmas", 9, 2, L"", L"",
			{ BeeType::Bumble, BeeType::Stubborn, BeeType::Bucko, BeeType::Frosty, BeeType::Carpenter, BeeType::Bear },
			false, false, L"", L"",
			L"Lv9+ | Bumble/Stubborn/Bucko/Frosty/Carpenter/Bear | Beesmas | max 2/hive",
			{
				{ L"Convert", 30, 30, L"%", T::BeeConvertPct, K::PollenTotal, false, false },
				{ L"Ability Rate", 1, 1, L"%", T::HiveStat, K::BeeAbilityRate, true, false },
				{ L"Pine Tree Cap", 8, 15, L"%", T::NoteOnly, K::PollenTotal, true, true },
				{ L"Pine Tree Pollen", 5, 10, L"%", T::NoteOnly, K::PollenTotal, true, true }
			}
		},
		{
			L"Icicles", L"Beesmas", 10, 2, L"blue", L"", {}, false, false, L"", L"Blue Bomb",
			L"Lv10+ | Blue + Blue Bomb ability | Beesmas | max 2/hive",
			{
				{ L"Attack", 5, 5, L"%", T::BeeAttackPct, K::PollenTotal, false, false },
				{ L"Blue Bomb", 30, 30, L"%", T::NoteOnly, K::BlueBombPollen, false, false },
				{ L"Blue Bomb Pollen", 3, 5, L"%", T::HiveStat, K::BlueBombPollen, true, true },
				{ L"Cactus Pollen", 5, 10, L"%", T::NoteOnly, K::PollenTotal, true, true }
			}
		},
		{
			L"Beesmas Tree Hat", L"Beesmas", 11, 3, L"", L"", {}, false, true, L"", L"",
			L"Lv11+ | Mutated bees | Beesmas | max 3/hive",
			{
				{ L"Convert", 20, 20, L"%", T::BeeConvertPct, K::PollenTotal, false, false },
				{ L"Crit Chance", 5, 5, L"%", T::NoteOnly, K::CriticalChance, false, false },
				{ L"Ability Pollen", 2, 5, L"%", T::NoteOnly, K::BeeAbilityPollen, false, true },
				{ L"Ability Rate", 1, 1, L"%", T::NoteOnly, K::BeeAbilityRate, false, false },
				{ L"Capacity", 10000, 25000, L"", T::HiveStat, K::Capacity, true, true },
				{ L"Convert Rate at Hive", 3, 5, L"%", T::HiveStat, K::ConvertRateAtHive, true, true }
			}
		},
		{
			L"Bubble Light", L"Beesmas", 8, 3, L"", L"", {}, false, false, L"Energy", L"",
			L"Lv8+ | Mut: Energy | Beesmas | max 3/hive",
			{
				{ L"Convert", 50, 50, L"", T::BeeConvertAdd, K::PollenTotal, false, false },
				{ L"Movespeed", 5, 5, L"", T::BeeSpeedAdd, K::PollenTotal, false, false },
				{ L"Bubble Pollen", 15, 30, L"%", T::NoteOnly, K::BubblePollen, false, true },
				{ L"Mark Duration", 5, 15, L"%", T::NoteOnly, K::MarkDuration, false, true },
				{ L"Bubble Pollen", 1, 1, L"%", T::HiveStat, K::BubblePollen, true, false }
			}
		},
		{
			L"Snow Tiara", L"Beesmas", 12, 1, L"", L"",
			{ BeeType::Cool, BeeType::Stubborn, BeeType::Shocked, BeeType::Frosty, BeeType::Diamond, BeeType::Windy },
			true, false, L"", L"",
			L"Lv12+ | Gifted | Cool/Stubborn/Shocked/Frosty/Diamond/Windy | max 1/hive",
			{
				{ L"Convert", 25, 25, L"%", T::BeeConvertPct, K::PollenTotal, false, false },
				{ L"Convert at Hive", 25, 25, L"%", T::NoteOnly, K::ConvertRateAtHive, false, false },
				{ L"Blue/White Gather", 25, 25, L"%", T::BeeGatherPct, K::PollenTotal, false, false },
				{ L"Crit Chance", 1, 1, L"%", T::NoteOnly, K::CriticalChance, false, false },
				{ L"Blue Field Cap", 2, 5, L"%", T::HiveStat, K::BlueFieldCapacity, true, true },
				{ L"White Field Cap", 2, 5, L"%", T::HiveStat, K::WhiteFieldCapacity, true, true },
				{ L"Honey From Tokens", 2, 5, L"%", T::HiveStat, K::HoneyFromToken, true, true }
			}
		},
		{
			L"Snowglobe", L"Beesmas", 7, 2, L"", L"",
			{ BeeType::Basic, BeeType::Bumble, BeeType::Cool, BeeType::Bucko, BeeType::Frosty, BeeType::Windy },
			false, false, L"", L"",
			L"Lv7+ | Basic/Bumble/Cool/Bucko/Frosty/Windy | Beesmas | max 2/hive",
			{
				{ L"Bomb Pollen", 50, 50, L"%", T::NoteOnly, K::BombPollen, false, false },
				{ L"Bomb Pollen", 1, 1, L"%", T::HiveStat, K::BombPollen, true, false },
				{ L"Snowglobe Shake", 1, 1, L"", T::NoteOnly, K::PollenTotal, true, false }
			}
		},
		{
			L"Reindeer Antlers", L"Beesmas", 8, 1, L"", L"", { BeeType::Puppy }, false, false, L"", L"",
			L"Lv8+ | Puppy Bee only | Beesmas | max 1/hive",
			{
				{ L"Convert", 15, 15, L"%", T::BeeConvertPct, K::PollenTotal, false, false },
				{ L"Ability Pollen", 15, 15, L"%", T::NoteOnly, K::BeeAbilityPollen, false, false },
				{ L"Focus + Reindeer Fetch", 1, 1, L"", T::NoteOnly, K::PollenTotal, true, false }
			}
		},
		{
			L"Toy Horn", L"Beesmas", 9, 2, L"", L"",
			{ BeeType::Brave, BeeType::Rage, BeeType::Lion, BeeType::Cobalt, BeeType::Crimson },
			false, false, L"", L"",
			L"Lv9+ | Brave/Rage/Lion/Cobalt/Crimson | Beesmas | max 2/hive",
			{
				{ L"Convert", 60, 60, L"", T::BeeConvertAdd, K::PollenTotal, false, false },
				{ L"Ability Pollen", 5, 5, L"%", T::NoteOnly, K::BeeAbilityPollen, false, false },
				{ L"Energy", -20, -10, L"%", T::BeeEnergyPct, K::PollenTotal, false, true },
				{ L"Ability Rate", 1, 1, L"%", T::HiveStat, K::BeeAbilityRate, true, false },
				{ L"Grants Melody", 1, 1, L"", T::NoteOnly, K::PollenTotal, true, false }
			}
		},
		{
			L"Paper Angel", L"Beesmas", 8, 2, L"", L"",
			{ BeeType::Bomber, BeeType::Rascal, BeeType::Shy, BeeType::Photon },
			false, false, L"", L"",
			L"Lv8+ | Bomber/Rascal/Shy/Photon | Beesmas | max 2/hive",
			{
				{ L"White Gather", 20, 20, L"%", T::BeeGatherPct, K::PollenTotal, false, false },
				{ L"Ability Pollen", 3, 3, L"%", T::NoteOnly, K::BeeAbilityPollen, false, false },
				{ L"Grants Token Link", 1, 1, L"", T::NoteOnly, K::PollenTotal, true, false }
			}
		},
		{
			L"Toy Drum", L"Beesmas", 7, 2, L"", L"",
			{ BeeType::Brave, BeeType::Demo, BeeType::Bucko, BeeType::Riley },
			false, false, L"", L"",
			L"Lv7+ | Brave/Demo/Bucko/Riley | Beesmas | max 2/hive",
			{
				{ L"Gather", 20, 20, L"", T::BeeGatherAdd, K::PollenTotal, false, false },
				{ L"Attack", 5, 5, L"%", T::BeeAttackPct, K::PollenTotal, false, false },
				{ L"Energy", -20, -10, L"%", T::BeeEnergyPct, K::PollenTotal, false, true },
				{ L"Crit Chance", 1, 1, L"%", T::HiveStat, K::CriticalChance, true, false },
				{ L"Grants Haste", 1, 1, L"", T::NoteOnly, K::PollenTotal, true, false }
			}
		},
		{
			L"Lump Of Coal", L"Beesmas", 13, 3, L"", L"", {}, false, false, L"", L"",
			L"Lv13+ | Any bee | Beesmas | max 3/hive",
			{
				{ L"Energy", -80, -70, L"%", T::BeeEnergyPct, K::PollenTotal, false, true },
				{ L"Movespeed", -50, -40, L"%", T::BeeSpeedPct, K::PollenTotal, false, true },
				{ L"Pollen", 1, 1, L"%", T::HiveStat, K::PollenTotal, true, false },
				{ L"Red Pollen", 1, 2, L"%", T::HiveStat, K::RedPollen, true, true },
				{ L"White Pollen", 1, 2, L"%", T::HiveStat, K::WhitePollen, true, true },
				{ L"Blue Pollen", 1, 2, L"%", T::HiveStat, K::BluePollen, true, true },
				{ L"Bomb Pollen", 1, 3, L"%", T::HiveStat, K::BombPollen, true, true },
				{ L"Buzz Bomb Pollen", 1, 3, L"%", T::HiveStat, K::BuzzBombPollen, true, true },
				{ L"Red Bomb Pollen", 1, 3, L"%", T::HiveStat, K::RedBombPollen, true, true },
				{ L"Blue Bomb Pollen", 1, 3, L"%", T::HiveStat, K::BlueBombPollen, true, true }
			}
		},
		{
			L"Poinsettia", L"Beesmas", 6, 2, L"", L"", {}, false, false, L"", L"Boost",
			L"Lv6+ | Boost ability bees | Beesmas | max 2/hive",
			{
				{ L"Red Gather", 20, 20, L"%", T::BeeGatherPct, K::PollenTotal, false, false },
				{ L"Gather Pollination", 20, 20, L"%", T::NoteOnly, K::PollenTotal, false, false },
				{ L"Bee Gather Pollen", 1, 1, L"%", T::HiveStat, K::BeeGatherPollen, true, false }
			}
		},
		{
			L"Electric Candle", L"Beesmas", 6, 3, L"red", L"", {}, false, false, L"", L"",
			L"Lv6+ | Red bees only | Beesmas | max 3/hive",
			{
				{ L"Red Gather", 10, 10, L"%", T::BeeGatherPct, K::PollenTotal, false, false },
				{ L"Flame Pollen", 10, 10, L"%", T::NoteOnly, K::FlamePollen, false, false },
				{ L"Gathering Flames", 1, 5, L"%", T::NoteOnly, K::FlamePollen, false, true },
				{ L"Energy", 5, 10, L"%", T::BeeEnergyPct, K::PollenTotal, false, true },
				{ L"Flame Pollen", 1, 1, L"%", T::HiveStat, K::FlamePollen, true, false }
			}
		},
		{
			L"Festive Wreath", L"Beesmas", 10, 1, L"red", L"", { BeeType::Festive }, false, false, L"", L"",
			L"Lv10+ | Festive Bee only | Beesmas | max 1/hive",
			{
				{ L"Gather", 15, 15, L"", T::BeeGatherAdd, K::PollenTotal, false, false },
				{ L"Convert", 30, 30, L"", T::BeeConvertAdd, K::PollenTotal, false, false },
				{ L"Red Bomb", 20, 40, L"%", T::NoteOnly, K::RedBombPollen, false, true },
				{ L"Mark Duration", 2, 8, L"%", T::NoteOnly, K::MarkDuration, false, true },
				{ L"Ability Rate", 1, 1, L"%", T::NoteOnly, K::BeeAbilityRate, false, false },
				{ L"Capacity", 10000, 15000, L"", T::HiveStat, K::Capacity, true, true },
				{ L"Festive Mark", 1, 1, L"", T::NoteOnly, K::PollenTotal, true, false }
			}
		}
	};
	return list;
}

inline BeequipDefinition const* FindBeequip(std::wstring_view name) noexcept
{
	if (name.empty())
	{
		return nullptr;
	}
	for (auto const& beequip : KnownBeequips())
	{
		if (beequip.name == name)
		{
			return &beequip;
		}
	}
	return nullptr;
}

inline bool ValidateBeequipForSlot(
	BeequipDefinition const& bq,
	HiveSlot const& slot,
	int currentEquippedCount,
	std::wstring& outReason)
{
	outReason.clear();
	if (slot.IsEmpty())
	{
		outReason = L"Slot is empty.";
		return false;
	}
	auto bee = FindBeeDefinition(slot.type);
	if (bee == nullptr)
	{
		outReason = L"Unknown bee definition.";
		return false;
	}
	if (currentEquippedCount >= bq.maxPerHive)
	{
		outReason = L"Max limit reached (" + std::to_wstring(bq.maxPerHive) + L"/hive).";
		return false;
	}
	if (slot.level < bq.minLevel)
	{
		outReason = L"Requires Lv " + std::to_wstring(bq.minLevel)
			+ L"+ (bee is Lv " + std::to_wstring(slot.level) + L").";
		return false;
	}
	if (!bq.allowedBees.empty())
	{
		if (std::find(bq.allowedBees.begin(), bq.allowedBees.end(), slot.type)
			== bq.allowedBees.end())
		{
			outReason = L"Only for: " + FormatAllowedBees(bq.allowedBees) + L".";
			return false;
		}
	}
	if (!bq.colorReq.empty() && bee->color != bq.colorReq)
	{
		outReason = L"Requires " + std::wstring(bq.colorReq) + L" bee.";
		return false;
	}
	if (!bq.rarityReq.empty() && !BeeMatchesRarityList(bee->rarity, bq.rarityReq))
	{
		outReason = L"Requires rarity: " + std::wstring(bq.rarityReq) + L".";
		return false;
	}
	if (bq.requireGifted && !slot.gifted)
	{
		outReason = L"Requires a Gifted bee.";
		return false;
	}
	if (bq.requireAnyMutation && slot.mutation.empty())
	{
		outReason = L"Requires any Mutation on the bee.";
		return false;
	}
	if (!bq.requireMutation.empty() && slot.mutation != bq.requireMutation)
	{
		outReason = L"Requires mutation: " + std::wstring(bq.requireMutation) + L".";
		return false;
	}
	if (bq.requireAbility == L"Bomb" && !BeeHasBombAbility(slot.type))
	{
		outReason = L"Requires a bee with a Bomb ability.";
		return false;
	}
	if (bq.requireAbility == L"Blue Bomb" && !BeeHasBlueBombAbility(slot.type))
	{
		outReason = L"Requires a bee with the Blue Bomb ability.";
		return false;
	}
	if (bq.requireAbility == L"Boost" && !BeeHasBoostAbility(slot.type))
	{
		outReason = L"Requires a bee with a Boost ability.";
		return false;
	}
	return true;
}
