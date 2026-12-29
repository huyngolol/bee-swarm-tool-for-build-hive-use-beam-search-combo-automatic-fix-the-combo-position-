// Copyright (c) 2026 huyngolol. All rights reserved.
// Verified Badge tiers (from YEU_CAU_TOOL_HIVE (1).md / effects.json)
// and complete scalable NPC / Permanent / Ability / Blessing / Nectar /
// Consumable / Jelly Bean / Chick buffs with exact per-item scaling modes.

#pragma once

#include "stats_catalog.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <string_view>
#include <vector>

enum class BuffOp
{
	Flat,
	Percent,
	Multiplier
};

enum class BuffScaleMode
{
	Toggle,          // Binary Off (0) / On (1)
	Stacks,          // Discrete integer stacks: 0..maxValue (or uncapped when uncapped=true)
	Percent,         // Continuous 0..100% interpolation (min..max when > 0)
	DurationHours,   // Nectar timer: 0..24h using wiki formula min + (max - min) * (t/24)^0.7
	DurationMinutes  // Linear duration timer: 0..maxValue minutes (e.g. Tide Blessing 0..240m)
};

enum class BuffFormula
{
	LinearPerStack,  // Flat/Percent: step * n | Multiplier: 1 + (step - 1) * n
	OffsetPerStack,  // n > 0: minVal + step * (n - 1), clamped to maxVal if hasCap
	NectarPow07,     // t = clamp(n / maxVal, 0, 1); n > 0: minVal + (maxVal - minVal) * pow(t, 0.7)
	LinearRange,     // t = clamp(n / maxVal, 0, 1); n > 0: minVal + (maxVal - minVal) * t
	ToggleFixed      // n > 0: maxVal
};

struct BuffEffect
{
	StatKey key;
	BuffOp op;
	double minValue = 0.0;   // Used by OffsetPerStack, NectarPow07, LinearRange
	double stepOrMax = 0.0;  // LinearPerStack/OffsetPerStack: step; NectarPow07/LinearRange/ToggleFixed: max
	bool hasCap = false;
	double capValue = 0.0;

	double Evaluate(double input, double scaleMax) const noexcept
	{
		if (input <= 0.0)
		{
			return op == BuffOp::Multiplier ? 1.0 : 0.0;
		}
		return EvaluateFormula(input, scaleMax, BuffFormula::LinearPerStack);
	}

	double EvaluateFormula(double input, double scaleMax, BuffFormula formula) const noexcept
	{
		if (input <= 0.0)
		{
			return op == BuffOp::Multiplier ? 1.0 : 0.0;
		}
		double result = op == BuffOp::Multiplier ? 1.0 : 0.0;
		switch (formula)
		{
		case BuffFormula::ToggleFixed:
			result = stepOrMax;
			break;
		case BuffFormula::LinearPerStack:
			if (op == BuffOp::Multiplier)
			{
				result = 1.0 + (stepOrMax - 1.0) * input;
			}
			else
			{
				result = stepOrMax * input;
			}
			break;
		case BuffFormula::OffsetPerStack:
			result = minValue + stepOrMax * (input - 1.0);
			break;
		case BuffFormula::NectarPow07:
		{
			double t = scaleMax > 0.0 ? (std::clamp)(input / scaleMax, 0.0, 1.0) : 1.0;
			result = minValue + (stepOrMax - minValue) * std::pow(t, 0.7);
			break;
		}
		case BuffFormula::LinearRange:
		{
			double t = scaleMax > 0.0 ? (std::clamp)(input / scaleMax, 0.0, 1.0) : 1.0;
			result = minValue + (stepOrMax - minValue) * t;
			break;
		}
		}
		if (hasCap && result > capValue)
		{
			result = capValue;
		}
		return result;
	}
};

// Convenience builders
inline BuffEffect BF_Flat(StatKey k, double perStack)
{
	return { k, BuffOp::Flat, 0.0, perStack, false, 0.0 };
}
inline BuffEffect BF_Pct(StatKey k, double perStack)
{
	return { k, BuffOp::Percent, 0.0, perStack, false, 0.0 };
}
inline BuffEffect BF_Mul(StatKey k, double mul)
{
	return { k, BuffOp::Multiplier, 1.0, mul, false, 0.0 };
}
inline BuffEffect BF_Offset(StatKey k, BuffOp op, double baseVal, double stepVal, double capVal)
{
	return { k, op, baseVal, stepVal, true, capVal };
}
inline BuffEffect BF_Range(StatKey k, BuffOp op, double minVal, double maxVal)
{
	return { k, op, minVal, maxVal, true, maxVal };
}

enum class BadgeTier
{
	None = 0,
	Cadet = 1,
	Hotshot = 2,
	Ace = 3,
	Master = 4,
	Grandmaster = 5
};

inline constexpr std::array<std::wstring_view, 6> BadgeTierNames = {{
	L"None", L"Cadet", L"Hotshot", L"Ace", L"Master", L"Grandmaster"
}};

inline std::wstring_view BadgeTierName(BadgeTier tier) noexcept
{
	auto idx = static_cast<std::size_t>(tier);
	return idx < BadgeTierNames.size() ? BadgeTierNames[idx] : L"None";
}

struct BadgeDefinition
{
	std::wstring_view name;
	StatKey stat;
	BuffOp op;
	std::array<double, 5> tiers; // Cadet, Hotshot, Ace, Master, Grandmaster
	std::wstring_view summary;
};

inline std::vector<BadgeDefinition> const& KnownBadges()
{
	static const std::vector<BadgeDefinition> badges = {
		{ L"Honey",         StatKey::ConvertRate,             BuffOp::Multiplier, { 1.3, 1.6, 1.9, 2.2, 2.5 },            L"Convert Rate x1.3..x2.5" },
		{ L"Quest",         StatKey::CapacityMultiplier,      BuffOp::Multiplier, { 1.25, 1.5, 1.75, 2.0, 2.25 },         L"Capacity x1.25..x2.25" },
		{ L"Battle",        StatKey::CriticalPower,           BuffOp::Percent,    { 10, 20, 40, 70, 100 },                L"Critical Power +10..100%" },
		{ L"Ability",       StatKey::Capacity,                BuffOp::Flat,       { 25000, 50000, 100000, 150000, 250000 }, L"Capacity +25k..250k" },
		{ L"Goo",           StatKey::HoneyPerPollen,          BuffOp::Percent,    { 2, 4, 6, 8, 10 },                     L"Honey Per Pollen +2..10%" },
		{ L"Playtime",      StatKey::BeeMoveSpeed,            BuffOp::Percent,    { 1, 2, 3, 4, 5 },                      L"Bee Movespeed +1..5%" },
		{ L"Sticker Stack", StatKey::BeeGatherPollen,         BuffOp::Percent,    { 5, 10, 15, 20, 25 },                  L"Bee Gather Pollen +5..25%" },
		{ L"Sunflower",     StatKey::CapacityMultiplier,      BuffOp::Percent,    { 10, 20, 30, 40, 50 },                 L"Capacity +10..50%" },
		{ L"Dandelion",     StatKey::HoneyAtHive,             BuffOp::Percent,    { 3, 6, 9, 12, 15 },                    L"Honey At Hive +3..15%" },
		{ L"Mushroom",      StatKey::InstantRedConversion,    BuffOp::Percent,    { 3, 6, 9, 12, 15 },                    L"Instant Red Conv +3..15%" },
		{ L"Blue Flower",   StatKey::InstantBlueConversion,   BuffOp::Percent,    { 3, 6, 9, 12, 15 },                    L"Instant Blue Conv +3..15%" },
		{ L"Clover",        StatKey::LootLuck,                BuffOp::Percent,    { 10, 20, 30, 40, 50 },                 L"Loot Luck +10..50%" },
		{ L"Spider",        StatKey::WhitePollen,             BuffOp::Percent,    { 10, 15, 20, 25, 30 },                 L"White Pollen +10..30%" },
		{ L"Strawberry",    StatKey::RedPollen,               BuffOp::Percent,    { 5, 10, 15, 20, 25 },                  L"Red Pollen +5..25%" },
		{ L"Bamboo",        StatKey::BluePollen,              BuffOp::Percent,    { 5, 10, 15, 20, 25 },                  L"Blue Pollen +5..25%" },
		{ L"Pineapple",     StatKey::InstantWhiteConversion,  BuffOp::Percent,    { 3, 6, 9, 12, 15 },                    L"Instant White Conv +3..15%" },
		{ L"Pumpkin",       StatKey::ConvertRateAtHive,       BuffOp::Multiplier, { 1.2, 1.4, 1.6, 1.8, 2.0 },            L"Convert Rate At Hive x1.2..x2.0" },
		{ L"Cactus",        StatKey::InstantConversion,       BuffOp::Percent,    { 1, 2, 3, 4, 5 },                      L"Instant Conv +1..5%" },
		{ L"Rose",          StatKey::RedFieldCapacity,        BuffOp::Percent,    { 5, 10, 15, 20, 25 },                  L"Red Field Capacity +5..25%" },
		{ L"Pine Tree",     StatKey::BlueFieldCapacity,       BuffOp::Percent,    { 5, 10, 15, 20, 25 },                  L"Blue Field Capacity +5..25%" },
		{ L"Stump",         StatKey::ToolPollen,              BuffOp::Percent,    { 5, 10, 15, 20, 25 },                  L"Tool Pollen +5..25%" },
		{ L"Coconut",       StatKey::WhitePollen,             BuffOp::Multiplier, { 1.04, 1.08, 1.12, 1.16, 1.20 },       L"White Pollen x1.04..x1.20" },
		{ L"Pepper",        StatKey::FlamePollen,             BuffOp::Percent,    { 5, 10, 15, 20, 25 },                  L"Flame Pollen +5..25%" },
		{ L"Mountain Top",  StatKey::GiftedBeePollen,         BuffOp::Percent,    { 1, 2, 3, 4, 5 },                      L"Gifted Bee Pollen +1..5%" },
	};
	return badges;
}

inline BadgeDefinition const* FindBadge(std::wstring_view name) noexcept
{
	for (auto const& b : KnownBadges())
	{
		if (b.name == name)
		{
			return &b;
		}
	}
	return nullptr;
}

inline constexpr std::array<std::wstring_view, 10> BuffCategories = {{
	L"All",
	L"NPC",
	L"Permanent",
	L"Ability",
	L"Blessing",
	L"Beesmas",
	L"Nectar",
	L"Consumable",
	L"Jelly Bean",
	L"Chick"
}};

struct ScalableBuffDefinition
{
	std::wstring_view name;
	std::wstring_view sourceGroup;
	BuffScaleMode mode;
	BuffFormula formula;
	double maxValue;         // Toggle: 1 | Stacks: max stacks (or slider cap if uncapped) | Percent: 100 | Hours: 24 | Min: 240
	double step;             // Slider step frequency
	bool uncapped;           // True for infinite stacks (e.g. Polar Power)
	std::wstring_view unit;  // L"", L"stacks", L"quests", L"drives", L"%", L"h", L"min"
	std::wstring_view description;
	std::vector<BuffEffect> effects; // Empty for bee-specific permanent buffs (Tabby Love, Digital Bee Drives)
};

inline std::vector<ScalableBuffDefinition> const& KnownScalableBuffs()
{
	static const std::vector<ScalableBuffDefinition> buffs = {
		// ======================== NPC ========================
		{ L"Polar Power", L"NPC",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 2000, 1, true, L"stacks",
			L"Polar Bear: +5% Max Bee Energy per stack (1 + 0.05*n). UNLIMITED cap - type any number!",
			{ BF_Pct(StatKey::MaxBeeEnergy, 5.0) } },
		{ L"Science Enhancement", L"NPC",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 31, 1, false, L"quests",
			L"Science Bear: +25% Convert Rate per quest (max 31 = +775%).",
			{ BF_Pct(StatKey::ConvertRate, 25.0) } },
		{ L"Mother Bear Morph", L"NPC",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x2.5 Pollen, x1.5 Bee Gather Pollen (Gifted Bear Bee rare morph).",
			{ BF_Mul(StatKey::PollenTotal, 2.5), BF_Mul(StatKey::BeeGatherPollen, 1.5) } },
		{ L"Science Bear Morph", L"NPC",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x2 Pollen (Gifted Bear Bee rare morph; +1 Conversion Link).",
			{ BF_Mul(StatKey::PollenTotal, 2.0) } },
		{ L"Gummy Bear Morph", L"NPC",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+75% Goo, +200% Goo Conversion.",
			{ BF_Pct(StatKey::Goo, 75.0), BF_Pct(StatKey::GooConversion, 200.0) } },

		// ======================== PERMANENT (BEE UPGRADES) ========================
		{ L"Tabby Love", L"Permanent",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 1000, 10, false, L"stacks",
			L"Tabby Bee: +1% Gather/Convert/Scratch per stack (max 1000 = +1000%).",
			{} },
		{ L"Digital Bee - Red Drive", L"Permanent",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 500, 10, false, L"drives",
			L"+0.03 Attack per Red Drive on Digital Bee (max 500 = +15 Attack).",
			{} },
		{ L"Digital Bee - Blue Drive", L"Permanent",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 500, 10, false, L"drives",
			L"+2 Convert Amount per Blue Drive on Digital Bee (max 500 = +1000 Convert).",
			{} },
		{ L"Digital Bee - White Drive", L"Permanent",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 500, 10, false, L"drives",
			L"+0.25 Gather Amount per White Drive on Digital Bee (max 500 = +125 Gather).",
			{} },
		{ L"Digital Bee - Glitched Drive", L"Permanent",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 500, 10, false, L"drives",
			L"+0.05% Ability Rate on Digital Bee (+25% max) & +0.03% Dup Chance per 10 drives (+1.5% hive bonus).",
			{ BF_Pct(StatKey::AbilityDuplicationChance, 0.003) } },
		{ L"Digital Bee - Max 2000 Drives Bonus", L"Permanent",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"Milestone at 500 of all 4 drives: +10 Digital Bee Movespeed & +0.5% Ability Dup Chance.",
			{ BF_Pct(StatKey::AbilityDuplicationChance, 0.5) } },

		// ======================== ABILITY & COMBAT ========================
		{ L"Flame Heat", L"Ability",
			BuffScaleMode::Percent, BuffFormula::LinearRange, 100, 1, false, L"%",
			L"Scales continuously 0-100%: x1.2..x2.0 Red Pollen & +5%..+25% Bee Attack.",
			{ BF_Range(StatKey::RedPollen, BuffOp::Multiplier, 1.2, 2.0),
			  BF_Range(StatKey::AttackMultiplier, BuffOp::Percent, 5.0, 25.0) } },
		{ L"Dark Heat", L"Ability",
			BuffScaleMode::Stacks, BuffFormula::OffsetPerStack, 100, 1, false, L"stacks",
			L"Dark Scythe: x1.05 + 0.05*(n-1) Super-Crit Power (cap x6.0); +10% + 1%*(n-1) Red Ability IC (cap 109%).",
			{ BF_Offset(StatKey::SuperCritPower, BuffOp::Multiplier, 1.05, 0.05, 6.0) } },
		{ L"Bubble Bloat", L"Ability",
			BuffScaleMode::Percent, BuffFormula::LinearRange, 100, 1, false, L"%",
			L"Pop Star: scales 0-100% bloat, x1.0..x6.0 Blue Field Capacity & Convert Rate At Hive.",
			{ BF_Range(StatKey::BlueFieldCapacity, BuffOp::Multiplier, 1.0, 6.0),
			  BF_Range(StatKey::ConvertRateAtHive, BuffOp::Multiplier, 1.0, 6.0) } },
		{ L"Tide Blessing", L"Ability",
			BuffScaleMode::DurationMinutes, BuffFormula::LinearRange, 240, 5, false, L"min",
			L"Tide Popper: scales linearly 0-240 min (4h), x1.0..x1.2 Blue/HFT/ConvAtHive/BeeGather/Tool.",
			{ BF_Range(StatKey::BluePollen, BuffOp::Multiplier, 1.0, 1.2),
			  BF_Range(StatKey::HoneyFromToken, BuffOp::Multiplier, 1.0, 1.2),
			  BF_Range(StatKey::ConvertRateAtHive, BuffOp::Multiplier, 1.0, 1.2),
			  BF_Range(StatKey::BeeGatherPollen, BuffOp::Multiplier, 1.0, 1.2),
			  BF_Range(StatKey::ToolPollen, BuffOp::Multiplier, 1.0, 1.2) } },
		{ L"Focus", L"Ability",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 10, 1, false, L"stacks",
			L"+3% Critical Chance per stack (max 10 = +30%).",
			{ BF_Pct(StatKey::CriticalChance, 3.0) } },
		{ L"Precision", L"Ability",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 10, 1, false, L"stacks",
			L"+2% Super-Crit Chance per stack (max 10 = +20%).",
			{ BF_Pct(StatKey::SuperCritChance, 2.0) } },
		{ L"Red Boost", L"Ability",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 10, 1, false, L"stacks",
			L"+20% Red Pollen per stack (max 10 = x3.0 Red Pollen).",
			{ BF_Mul(StatKey::RedPollen, 1.2) } },
		{ L"Blue Boost", L"Ability",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 10, 1, false, L"stacks",
			L"+20% Blue Pollen per stack (max 10 = x3.0 Blue Pollen).",
			{ BF_Mul(StatKey::BluePollen, 1.2) } },
		{ L"Haste", L"Ability",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 10, 1, false, L"stacks",
			L"+10% Player Movespeed per stack (max 10 = +100%).",
			{ BF_Pct(StatKey::MoveSpeed, 10.0) } },
		{ L"Haste+", L"Ability",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x2 Player Movespeed.",
			{ BF_Mul(StatKey::MoveSpeed, 2.0) } },
		{ L"Rage", L"Ability",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 3, 1, false, L"stacks",
			L"+1 Bee Attack per stack (max 3).",
			{ BF_Flat(StatKey::BeeAttack, 1.0) } },
		{ L"Rage+", L"Ability",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+2 Bee Attack.",
			{ BF_Flat(StatKey::BeeAttack, 2.0) } },
		{ L"Melody", L"Ability",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+100% Critical Power.",
			{ BF_Pct(StatKey::CriticalPower, 100.0) } },
		{ L"Baby Love", L"Ability",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x2 Pollen, +50% Loot Luck.",
			{ BF_Mul(StatKey::PollenTotal, 2.0), BF_Pct(StatKey::LootLuck, 50.0) } },
		{ L"Inspire", L"Ability",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 50, 1, false, L"stacks",
			L"+100% Pollen per stack (x2 per stack).",
			{ BF_Mul(StatKey::PollenTotal, 2.0) } },
		{ L"Festive Mark", L"Ability",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+10% HPP, x1.4 Bomb/Red Bomb Pollen, +100% Instant Bomb Conv.",
			{ BF_Pct(StatKey::HoneyPerPollen, 10.0),
			  BF_Mul(StatKey::BombPollen, 1.4),
			  BF_Mul(StatKey::RedBombPollen, 1.4),
			  BF_Pct(StatKey::InstantBombConversion, 100.0) } },
		{ L"Tabby Blessing+", L"Ability",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+1% Crit Chance, +1% Super-Crit Chance, +25% Crit Power.",
			{ BF_Pct(StatKey::CriticalChance, 1.0),
			  BF_Pct(StatKey::SuperCritChance, 1.0),
			  BF_Pct(StatKey::CriticalPower, 25.0) } },
		{ L"Bomb Combo", L"Ability",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 10, 1, false, L"stacks",
			L"x1.25 Bomb Power per stack (max 10).",
			{ BF_Mul(StatKey::BombPower, 1.25) } },
		{ L"Coconut Combo", L"Ability",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 100, 1, false, L"stacks",
			L"x2 Pollen, +50% W/R/B Pollen, +50% Bee Attack, +50% HFT per stack.",
			{ BF_Mul(StatKey::PollenTotal, 2.0),
			  BF_Pct(StatKey::RedPollen, 50.0),
			  BF_Pct(StatKey::WhitePollen, 50.0),
			  BF_Pct(StatKey::BluePollen, 50.0),
			  BF_Pct(StatKey::AttackMultiplier, 50.0),
			  BF_Pct(StatKey::HoneyFromToken, 50.0) } },
		{ L"Gummyball Combo", L"Ability",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 1000, 10, false, L"stacks",
			L"x1.1 White Pollen, x1.01 Goo per stack (max 1000).",
			{ BF_Mul(StatKey::WhitePollen, 1.1), BF_Mul(StatKey::Goo, 1.01) } },
		{ L"Guiding Star Aura", L"Ability",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x1.25 Capacity, x1.25 Pollen.",
			{ BF_Mul(StatKey::CapacityMultiplier, 1.25), BF_Mul(StatKey::PollenTotal, 1.25) } },
		{ L"Guiding Star Aura+", L"Ability",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x2.5 Capacity, x2.5 Pollen.",
			{ BF_Mul(StatKey::CapacityMultiplier, 2.5), BF_Mul(StatKey::PollenTotal, 2.5) } },
		{ L"Coconut Shield", L"Ability",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+100% Defense, x1.25 Bee Attack.",
			{ BF_Pct(StatKey::Defense, 100.0), BF_Mul(StatKey::AttackMultiplier, 1.25) } },
		{ L"Coconut Haste Surge", L"Ability",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x1.5 Bee Movespeed, +10 Player Movespeed.",
			{ BF_Mul(StatKey::BeeMoveSpeed, 1.5), BF_Flat(StatKey::MoveSpeed, 10.0) } },
		{ L"Triangulate Boost", L"Ability",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x1.5 Pollen.",
			{ BF_Mul(StatKey::PollenTotal, 1.5) } },
		{ L"APM", L"Ability",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 10, 1, false, L"stacks",
			L"Robo Bear Challenge: x1.03 Tool Pollen per stack (max 10).",
			{ BF_Mul(StatKey::ToolPollen, 1.03) } },
		{ L"Blue Screen", L"Ability",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 10, 1, false, L"stacks",
			L"Robo Bear Challenge: x1.03 Bee Attack per stack (max 10).",
			{ BF_Mul(StatKey::AttackMultiplier, 1.03) } },
		{ L"Demarcate", L"Ability",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 10, 1, false, L"stacks",
			L"Robo Bear Challenge: x1.03 Critical Power per stack (max 10).",
			{ BF_Mul(StatKey::CriticalPower, 1.03) } },

		// ======================== BLESSINGS & EVENTS ========================
		{ L"Balloon Blessing", L"Blessing",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 100, 1, false, L"stacks",
			L"x1.03 Cap & x1.015 Honey At Hive per stack (max 100 = x4 Cap, x2.5 Honey).",
			{ BF_Mul(StatKey::CapacityMultiplier, 1.03), BF_Mul(StatKey::HoneyAtHive, 1.015) } },
		{ L"Balloon Aura", L"Blessing",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 10, 1, false, L"stacks",
			L"x1.02 Pollen & +2% Honey From Tokens per stack (max 10).",
			{ BF_Mul(StatKey::PollenTotal, 1.02), BF_Pct(StatKey::HoneyFromToken, 2.0) } },
		{ L"Blue Balloon", L"Blessing",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 100, 1, false, L"stacks",
			L"x1.1 Capacity per stack (max 100).",
			{ BF_Mul(StatKey::CapacityMultiplier, 1.1) } },
		{ L"Puffshroom Blessing", L"Blessing",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 100, 1, false, L"stacks",
			L"+10% Pollen, +10% Capacity, +10% Honey From Tokens per stack (max 100).",
			{ BF_Pct(StatKey::PollenTotal, 10.0),
			  BF_Pct(StatKey::CapacityMultiplier, 10.0),
			  BF_Pct(StatKey::HoneyFromToken, 10.0) } },
		{ L"Robo Party Blessing", L"Blessing",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 100, 1, false, L"stacks",
			L"+100k Cap, +50% Crit Power, +50% W/R/B Pollen per stack (max 100).",
			{ BF_Flat(StatKey::Capacity, 100000.0),
			  BF_Pct(StatKey::CriticalPower, 50.0),
			  BF_Pct(StatKey::WhitePollen, 50.0),
			  BF_Pct(StatKey::RedPollen, 50.0),
			  BF_Pct(StatKey::BluePollen, 50.0) } },
		{ L"Festive Nymph Blessing", L"Beesmas",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 250, 5, false, L"stacks",
			L"+1,000 Capacity per stack (max 250).",
			{ BF_Flat(StatKey::Capacity, 1000.0) } },
		{ L"Wealth Clock", L"Blessing",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 5, 1, false, L"stacks",
			L"x1.01 Honey Per Pollen per stack (max 5).",
			{ BF_Mul(StatKey::HoneyPerPollen, 1.01) } },
		{ L"Honeycomb", L"Blessing",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 100, 1, false, L"stacks",
			L"x1.05 Honey Per Pollen per stack (max 100).",
			{ BF_Mul(StatKey::HoneyPerPollen, 1.05) } },
		{ L"Reindeer Guidance", L"Beesmas",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 10, 1, false, L"stacks",
			L"x1.01 Capacity per stack (max 10).",
			{ BF_Mul(StatKey::CapacityMultiplier, 1.01) } },
		{ L"Beesmas Cheer", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x2 Bee Movespeed, x1.5 Pollen.",
			{ BF_Mul(StatKey::BeeMoveSpeed, 2.0), BF_Mul(StatKey::PollenTotal, 1.5) } },
		{ L"Beesmas Repentance", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x1.05 Cap, +1% Bubble/Blue/Attack/Loot Luck.",
			{ BF_Mul(StatKey::CapacityMultiplier, 1.05),
			  BF_Pct(StatKey::BubblePollen, 1.0),
			  BF_Pct(StatKey::BluePollen, 1.0),
			  BF_Pct(StatKey::AttackMultiplier, 1.0),
			  BF_Pct(StatKey::LootLuck, 1.0) } },
		{ L"Festive Blessing", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+100% Instant Conversion, x2 Convert Rate.",
			{ BF_Pct(StatKey::InstantConversion, 100.0), BF_Mul(StatKey::ConvertRate, 2.0) } },
		{ L"Honeyday", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x2 Pollen, x2 Convert Rate.",
			{ BF_Mul(StatKey::PollenTotal, 2.0), BF_Mul(StatKey::ConvertRate, 2.0) } },
		// ==================== BEESMAS ORNAMENTS / DECORATIONS ====================
		{ L"Ornament: Black Bear (Honey Jar)", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% Convert Rate, +5% Honey Per Pollen (+25% Sunflower Cap field-specific).",
			{ BF_Pct(StatKey::ConvertRate, 25.0), BF_Pct(StatKey::HoneyPerPollen, 5.0) } },
		{ L"Ornament: Mother Bear (Stuffed Heart)", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% Convert Rate, +10% Bee Gather Pollen (+25% Strawberry Cap field-specific).",
			{ BF_Pct(StatKey::ConvertRate, 25.0), BF_Pct(StatKey::BeeGatherPollen, 10.0) } },
		{ L"Ornament: Brown Bear (Royal Jelly)", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% Convert Rate, +20% Bomb Pollen (+25% Clover Cap field-specific).",
			{ BF_Pct(StatKey::ConvertRate, 25.0), BF_Pct(StatKey::BombPollen, 20.0) } },
		{ L"Ornament: Panda Bear (Boxing Glove)", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% Convert Rate, +5% Bee Attack (+25% Bamboo Cap field-specific).",
			{ BF_Pct(StatKey::ConvertRate, 25.0), BF_Pct(StatKey::AttackMultiplier, 5.0) } },
		{ L"Ornament: Science Bear (Conical Flask)", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% Convert Rate, +25% Convert Rate At Hive (+25% Pineapple Cap field-specific).",
			{ BF_Pct(StatKey::ConvertRate, 25.0), BF_Pct(StatKey::ConvertRateAtHive, 25.0) } },
		{ L"Ornament: Polar Bear (Cast Iron Skillet)", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% Convert Rate (+25% Pumpkin Cap, +3% Colorless Bee Pollen field/color-specific).",
			{ BF_Pct(StatKey::ConvertRate, 25.0) } },
		{ L"Ornament: Dapper Bear (Potpourri)", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% Convert Rate, +5% Nectar (+25% Dandelion Cap field-specific).",
			{ BF_Pct(StatKey::ConvertRate, 25.0), BF_Pct(StatKey::Nectar, 5.0) } },
		{ L"Ornament: Onett (Candy Cane Reindeer)", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% Convert Rate, +20% Tool Pollen (+25% Mountain Top Cap field-specific).",
			{ BF_Pct(StatKey::ConvertRate, 25.0), BF_Pct(StatKey::ToolPollen, 20.0) } },
		{ L"Ornament: Spirit Bear (Memory Match)", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% Convert Rate, +5% Bee Ability Pollen (+25% Stump Cap field-specific).",
			{ BF_Pct(StatKey::ConvertRate, 25.0), BF_Pct(StatKey::BeeAbilityPollen, 5.0) } },
		{ L"Ornament: Gifted Riley Bee (Electric Candle)", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% Convert Rate, +15% Flame Pollen (+25% Mushroom & Rose Cap field-specific).",
			{ BF_Pct(StatKey::ConvertRate, 25.0), BF_Pct(StatKey::FlamePollen, 15.0) } },
		{ L"Ornament: Gifted Bucko Bee (Blue Ornament)", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% Convert Rate, +10% Blue Field Capacity (+25% Blue Flower & Pine Tree Cap field-specific).",
			{ BF_Pct(StatKey::ConvertRate, 25.0), BF_Pct(StatKey::BlueFieldCapacity, 10.0) } },
		{ L"Ornament: Stick Bug (Partridge)", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% Convert Rate, +5% Gifted Bee Pollen (+25% Cactus & Pepper Cap field-specific).",
			{ BF_Pct(StatKey::ConvertRate, 25.0), BF_Pct(StatKey::GiftedBeePollen, 5.0) } },
		{ L"Ornament: Honey Bee (Bag Of Honey)", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% Convert Rate, +10% Epic Bee Pollen.",
			{ BF_Pct(StatKey::ConvertRate, 25.0), BF_Pct(StatKey::EpicBeePollen, 10.0) } },
		{ L"Ornament: Gummy Bear (Gummy Ornament)", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+10% Capacity, +10% Goo, +1% Super-Crit Chance (+25% Coconut Cap field-specific).",
			{ BF_Pct(StatKey::CapacityMultiplier, 10.0), BF_Pct(StatKey::Goo, 10.0), BF_Pct(StatKey::SuperCritChance, 1.0) } },
		{ L"Ornament: Robo Bear (Digital Pet)", L"Beesmas",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+10% Capacity, +10% Event Bee Pollen, +5% Duped Ability Pollen (+25% Spider Cap field-specific).",
			{ BF_Pct(StatKey::CapacityMultiplier, 10.0), BF_Pct(StatKey::EventBeePollen, 10.0), BF_Pct(StatKey::DupedAbilityPollen, 5.0) } },
		{ L"Cool Breeze", L"Blessing",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% ConvAtHive/Tool/BeeGather, +5% HPP, +10% Loot, x1.25 Cap.",
			{ BF_Pct(StatKey::ConvertRateAtHive, 25.0),
			  BF_Pct(StatKey::ToolPollen, 25.0),
			  BF_Pct(StatKey::BeeGatherPollen, 25.0),
			  BF_Pct(StatKey::HoneyPerPollen, 5.0),
			  BF_Pct(StatKey::LootLuck, 10.0),
			  BF_Mul(StatKey::CapacityMultiplier, 1.25) } },
		{ L"Cloud Boost", L"Blessing",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% Pollen.",
			{ BF_Pct(StatKey::PollenTotal, 25.0) } },
		{ L"Cloud Boost+", L"Blessing",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+50% Pollen.",
			{ BF_Pct(StatKey::PollenTotal, 50.0) } },
		{ L"Bug Blessing", L"Blessing",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x1.5 Pollen.",
			{ BF_Mul(StatKey::PollenTotal, 1.5) } },
		{ L"Aphid Boost", L"Blessing",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x1.5 Pollen.",
			{ BF_Mul(StatKey::PollenTotal, 1.5) } },
		{ L"Capacity Boost", L"Blessing",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x2 Capacity.",
			{ BF_Mul(StatKey::CapacityMultiplier, 2.0) } },
		{ L"Capacity Code", L"Blessing",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x2 Capacity, x2 Convert Rate At Hive.",
			{ BF_Mul(StatKey::CapacityMultiplier, 2.0), BF_Mul(StatKey::ConvertRateAtHive, 2.0) } },
		{ L"Conversion Boost", L"Blessing",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x2 Convert Rate.",
			{ BF_Mul(StatKey::ConvertRate, 2.0) } },
		{ L"Hive Conversion Boost", L"Blessing",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x2 Convert Rate At Hive.",
			{ BF_Mul(StatKey::ConvertRateAtHive, 2.0) } },
		{ L"Pollen Boost", L"Blessing",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x2 Pollen.",
			{ BF_Mul(StatKey::PollenTotal, 2.0) } },
		{ L"Whirligig Boost", L"Blessing",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+100% Convert Rate At Hive.",
			{ BF_Pct(StatKey::ConvertRateAtHive, 100.0) } },
		{ L"Galentine's Blessing", L"Blessing",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+50% Cap, +5% Loot Luck, +1% Super-Crit Chance.",
			{ BF_Pct(StatKey::CapacityMultiplier, 50.0),
			  BF_Pct(StatKey::LootLuck, 5.0),
			  BF_Pct(StatKey::SuperCritChance, 1.0) } },
		{ L"Console Launch Boost", L"Blessing",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x1.25 Tool/Gather, +100 Conv, +50% Cap, +10% Nectar, +1% Crit/SC.",
			{ BF_Mul(StatKey::ToolPollen, 1.25),
			  BF_Mul(StatKey::BeeGatherPollen, 1.25),
			  BF_Flat(StatKey::BonusConvertAmount, 100.0),
			  BF_Pct(StatKey::CapacityMultiplier, 50.0),
			  BF_Pct(StatKey::Nectar, 10.0),
			  BF_Pct(StatKey::CriticalChance, 1.0),
			  BF_Pct(StatKey::SuperCritChance, 1.0) } },

		// ======================== NECTARS (DAPPER BEAR, 0-24h) ========================
		{ L"Comforting Nectar", L"Nectar",
			BuffScaleMode::DurationHours, BuffFormula::NectarPow07, 24, 0.5, false, L"h",
			L"Wiki: min+(max-min)*(t/24)^0.7. HPP x1.01-1.05, Blue x1.1-1.5, ConvAtHive x1.1-2.0.",
			{ BF_Range(StatKey::HoneyPerPollen, BuffOp::Multiplier, 1.01, 1.05),
			  BF_Range(StatKey::BluePollen, BuffOp::Multiplier, 1.1, 1.5),
			  BF_Range(StatKey::ConvertRateAtHive, BuffOp::Multiplier, 1.1, 2.0) } },
		{ L"Invigorating Nectar", L"Nectar",
			BuffScaleMode::DurationHours, BuffFormula::NectarPow07, 24, 0.5, false, L"h",
			L"Wiki: min+(max-min)*(t/24)^0.7. HPP x1.01-1.05, Conv x1.1-1.5, Red x1.1-1.5, Atk x1.02-1.1.",
			{ BF_Range(StatKey::HoneyPerPollen, BuffOp::Multiplier, 1.01, 1.05),
			  BF_Range(StatKey::ConvertRate, BuffOp::Multiplier, 1.1, 1.5),
			  BF_Range(StatKey::RedPollen, BuffOp::Multiplier, 1.1, 1.5),
			  BF_Range(StatKey::AttackMultiplier, BuffOp::Multiplier, 1.02, 1.1) } },
		{ L"Motivating Nectar", L"Nectar",
			BuffScaleMode::DurationHours, BuffFormula::NectarPow07, 24, 0.5, false, L"h",
			L"Wiki: min+(max-min)*(t/24)^0.7. HPP x1.01-1.05, Conv x1.1-1.5, Blue x1.1-1.5, BAR +1-5%.",
			{ BF_Range(StatKey::HoneyPerPollen, BuffOp::Multiplier, 1.01, 1.05),
			  BF_Range(StatKey::ConvertRate, BuffOp::Multiplier, 1.1, 1.5),
			  BF_Range(StatKey::BluePollen, BuffOp::Multiplier, 1.1, 1.5),
			  BF_Range(StatKey::BeeAbilityRate, BuffOp::Percent, 1.0, 5.0) } },
		{ L"Refreshing Nectar", L"Nectar",
			BuffScaleMode::DurationHours, BuffFormula::NectarPow07, 24, 0.5, false, L"h",
			L"Wiki: min+(max-min)*(t/24)^0.7. HPP x1.01-1.05, Red x1.1-1.5.",
			{ BF_Range(StatKey::HoneyPerPollen, BuffOp::Multiplier, 1.01, 1.05),
			  BF_Range(StatKey::RedPollen, BuffOp::Multiplier, 1.1, 1.5) } },
		{ L"Satisfying Nectar", L"Nectar",
			BuffScaleMode::DurationHours, BuffFormula::NectarPow07, 24, 0.5, false, L"h",
			L"Wiki: min+(max-min)*(t/24)^0.7. HPP x1.01-1.05, White x1.2-2.0, HoneyAtHive x1.1-1.5.",
			{ BF_Range(StatKey::HoneyPerPollen, BuffOp::Multiplier, 1.01, 1.05),
			  BF_Range(StatKey::WhitePollen, BuffOp::Multiplier, 1.2, 2.0),
			  BF_Range(StatKey::HoneyAtHive, BuffOp::Multiplier, 1.1, 1.5) } },

		// ======================== CONSUMABLES ========================
		{ L"Super Smoothie", L"Consumable",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x1.5 Cap, x1.6 W/R/B, x1.4 Gather/Tool, x1.5 Conv/Hive, +20% IC, +6% Crit, +1% SC, x1.25 Spd.",
			{ BF_Mul(StatKey::CapacityMultiplier, 1.5),
			  BF_Mul(StatKey::RedPollen, 1.6),
			  BF_Mul(StatKey::BluePollen, 1.6),
			  BF_Mul(StatKey::WhitePollen, 1.6),
			  BF_Mul(StatKey::BeeGatherPollen, 1.4),
			  BF_Mul(StatKey::ToolPollen, 1.4),
			  BF_Mul(StatKey::ConvertRate, 1.5),
			  BF_Mul(StatKey::ConvertRateAtHive, 1.5),
			  BF_Pct(StatKey::InstantConversion, 20.0),
			  BF_Pct(StatKey::SuperCritChance, 1.0),
			  BF_Pct(StatKey::CriticalChance, 6.0),
			  BF_Mul(StatKey::BeeMoveSpeed, 1.25),
			  BF_Mul(StatKey::MoveSpeed, 1.25) } },
		{ L"Purple Potion", L"Consumable",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x1.25 Cap/ConvAtHive, x1.5 Red/Blue, x1.3 BeeGather/Tool.",
			{ BF_Mul(StatKey::CapacityMultiplier, 1.25),
			  BF_Mul(StatKey::ConvertRateAtHive, 1.25),
			  BF_Mul(StatKey::RedPollen, 1.5),
			  BF_Mul(StatKey::BluePollen, 1.5),
			  BF_Mul(StatKey::BeeGatherPollen, 1.3),
			  BF_Mul(StatKey::ToolPollen, 1.3) } },
		{ L"Oil", L"Consumable",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x1.2 Bee Movespeed, x1.2 Player Movespeed.",
			{ BF_Mul(StatKey::BeeMoveSpeed, 1.2), BF_Mul(StatKey::MoveSpeed, 1.2) } },
		{ L"Enzymes", L"Consumable",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+10% Instant Conversion, x1.25 Convert Rate.",
			{ BF_Pct(StatKey::InstantConversion, 10.0), BF_Mul(StatKey::ConvertRate, 1.25) } },
		{ L"Glue", L"Consumable",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x1.25 Bee Gather Pollen, x1.25 Tool Pollen.",
			{ BF_Mul(StatKey::BeeGatherPollen, 1.25), BF_Mul(StatKey::ToolPollen, 1.25) } },
		{ L"Stinger", L"Consumable",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x1.5 Bee Attack.",
			{ BF_Mul(StatKey::AttackMultiplier, 1.5) } },
		{ L"Red Extract", L"Consumable",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x1.25 Red Pollen.",
			{ BF_Mul(StatKey::RedPollen, 1.25) } },
		{ L"Blue Extract", L"Consumable",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x1.25 Blue Pollen.",
			{ BF_Mul(StatKey::BluePollen, 1.25) } },
		{ L"Tropical Drink", L"Consumable",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"x1.25 White Pollen, +10% Instant Conversion, +5% Crit Chance.",
			{ BF_Mul(StatKey::WhitePollen, 1.25),
			  BF_Pct(StatKey::InstantConversion, 10.0),
			  BF_Pct(StatKey::CriticalChance, 5.0) } },
		{ L"Marshmallow Bee", L"Consumable",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+50% White Pollen, +50% Capacity, +250% Convert Rate.",
			{ BF_Pct(StatKey::WhitePollen, 50.0),
			  BF_Pct(StatKey::CapacityMultiplier, 50.0),
			  BF_Pct(StatKey::ConvertRate, 250.0) } },
		{ L"Jelly Bean Sharing Bonus", L"Consumable",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+100% Convert Rate, +10% W/R/B Pollen.",
			{ BF_Pct(StatKey::ConvertRate, 100.0),
			  BF_Pct(StatKey::WhitePollen, 10.0),
			  BF_Pct(StatKey::RedPollen, 10.0),
			  BF_Pct(StatKey::BluePollen, 10.0) } },

		// ======================== JELLY BEANS (0-3) ========================
		{ L"Black Jelly Bean", L"Jelly Bean", BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 3, 1, false, L"stacks", L"+25% Bomb Pollen per stack (max 3).", { BF_Pct(StatKey::BombPollen, 25.0) } },
		{ L"Blue Jelly Bean", L"Jelly Bean", BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 3, 1, false, L"stacks", L"+25% Blue Pollen per stack (max 3).", { BF_Pct(StatKey::BluePollen, 25.0) } },
		{ L"Brown Jelly Bean", L"Jelly Bean", BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 3, 1, false, L"stacks", L"+25% Instant Bomb Conv per stack (max 3).", { BF_Pct(StatKey::InstantBombConversion, 25.0) } },
		{ L"Green Jelly Bean", L"Jelly Bean", BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 3, 1, false, L"stacks", L"+3% Critical Chance per stack (max 3).", { BF_Pct(StatKey::CriticalChance, 3.0) } },
		{ L"Maroon Jelly Bean", L"Jelly Bean", BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 3, 1, false, L"stacks", L"+10% Instant Red Conv per stack (max 3).", { BF_Pct(StatKey::InstantRedConversion, 10.0) } },
		{ L"Marigold Jelly Bean", L"Jelly Bean", BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 3, 1, false, L"stacks", L"+10% Instant Conv per stack (max 3).", { BF_Pct(StatKey::InstantConversion, 10.0) } },
		{ L"Navy Jelly Bean", L"Jelly Bean", BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 3, 1, false, L"stacks", L"+10% Instant Blue Conv per stack (max 3).", { BF_Pct(StatKey::InstantBlueConversion, 10.0) } },
		{ L"Periwinkle Jelly Bean", L"Jelly Bean", BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 3, 1, false, L"stacks", L"+25% Pollen per stack (max 3).", { BF_Pct(StatKey::PollenTotal, 25.0) } },
		{ L"Red Jelly Bean", L"Jelly Bean", BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 3, 1, false, L"stacks", L"+25% Red Pollen per stack (max 3).", { BF_Pct(StatKey::RedPollen, 25.0) } },
		{ L"Slate Jelly Bean", L"Jelly Bean", BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 3, 1, false, L"stacks", L"+10% Instant White Conv per stack (max 3).", { BF_Pct(StatKey::InstantWhiteConversion, 10.0) } },
		{ L"White Jelly Bean", L"Jelly Bean", BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 3, 1, false, L"stacks", L"+25% White Pollen per stack (max 3).", { BF_Pct(StatKey::WhitePollen, 25.0) } },
		{ L"Yellow Jelly Bean", L"Jelly Bean", BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 3, 1, false, L"stacks", L"x1.1 Convert Rate per stack (max 3).", { BF_Mul(StatKey::ConvertRate, 1.1) } },

		// ======================== CHICK BLESSINGS ========================
		{ L"Mondo Chick Blessing", L"Chick",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 10, 1, false, L"stacks",
			L"+10% Pollen, x1.02 Cap & x1.02 Conv At Hive per stack (max 10).",
			{ BF_Pct(StatKey::PollenTotal, 10.0),
			  BF_Mul(StatKey::CapacityMultiplier, 1.02),
			  BF_Mul(StatKey::ConvertRateAtHive, 1.02) } },
		{ L"Ultimate Mondo Chick Blessing", L"Chick",
			BuffScaleMode::Stacks, BuffFormula::LinearPerStack, 10, 1, false, L"stacks",
			L"x1.15 Cap, x1.5 Conv At Hive, +25% Pollen, +5% Crit Chance per stack (max 10).",
			{ BF_Mul(StatKey::CapacityMultiplier, 1.15),
			  BF_Mul(StatKey::ConvertRateAtHive, 1.5),
			  BF_Pct(StatKey::PollenTotal, 25.0),
			  BF_Pct(StatKey::CriticalChance, 5.0) } },
		{ L"Blue Chick Blessing", L"Chick",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% Cap, +50% Conv At Hive, +25% Blue Pollen.",
			{ BF_Pct(StatKey::CapacityMultiplier, 25.0),
			  BF_Pct(StatKey::ConvertRateAtHive, 50.0),
			  BF_Pct(StatKey::BluePollen, 25.0) } },
		{ L"Red Chick Blessing", L"Chick",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% Cap, +50% Conv At Hive, +25% Red Pollen.",
			{ BF_Pct(StatKey::CapacityMultiplier, 25.0),
			  BF_Pct(StatKey::ConvertRateAtHive, 50.0),
			  BF_Pct(StatKey::RedPollen, 25.0) } },
		{ L"Spirit Chick Blessing", L"Chick",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+75% Cap, +125% Conv At Hive, +50% White Pollen.",
			{ BF_Pct(StatKey::CapacityMultiplier, 75.0),
			  BF_Pct(StatKey::ConvertRateAtHive, 125.0),
			  BF_Pct(StatKey::WhitePollen, 50.0) } },
		{ L"Commando Chick Blessing", L"Chick",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"+25% Cap, +50% Conv At Hive, +25% Crit Power.",
			{ BF_Pct(StatKey::CapacityMultiplier, 25.0),
			  BF_Pct(StatKey::ConvertRateAtHive, 50.0),
			  BF_Pct(StatKey::CriticalPower, 25.0) } },
		{ L"Hostage Chick Blessing", L"Chick",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"Egg Hunt 2020: +25% Cap, +50% Conv At Hive, +25% Honey From Tokens.",
			{ BF_Pct(StatKey::CapacityMultiplier, 25.0),
			  BF_Pct(StatKey::ConvertRateAtHive, 50.0),
			  BF_Pct(StatKey::HoneyFromToken, 25.0) } },
		{ L"Swarming Egg of the Hive", L"Chick",
			BuffScaleMode::Toggle, BuffFormula::ToggleFixed, 1, 1, false, L"",
			L"Egg Hunt 2020: x1.05 Cap, x1.05 Conv Rate, +105% Conv At Hive.",
			{ BF_Mul(StatKey::CapacityMultiplier, 1.05),
			  BF_Mul(StatKey::ConvertRate, 1.05),
			  BF_Pct(StatKey::ConvertRateAtHive, 105.0) } },
	};
	return buffs;
}

inline ScalableBuffDefinition const* FindScalableBuff(std::wstring_view name) noexcept
{
	for (auto const& b : KnownScalableBuffs())
	{
		if (b.name == name)
		{
			return &b;
		}
	}
	return nullptr;
}
