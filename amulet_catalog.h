// Copyright (c) 2026 huyngolol. All rights reserved.
// Proprietary source. See LICENSE before using or distributing this file.

#pragma once

#include "stats_catalog.h"

#include <string>
#include <string_view>
#include <vector>

enum class AmuletFamily
{
	None,
	Moon,
	KingBeetle,
	StickBug,
	Ant,
	Shell,
	Cog,
	Star,
	Other
};

inline AmuletFamily GetAmuletFamily(std::wstring_view name) noexcept
{
	if (name == L"No amulet selected") return AmuletFamily::None;
	if (name == L"Moon Amulet") return AmuletFamily::Moon;
	if (name == L"King Beetle Amulet") return AmuletFamily::KingBeetle;
	if (name.find(L"Stick Bug Amulet") != std::wstring_view::npos) return AmuletFamily::StickBug;
	if (name.find(L"Ant Amulet") != std::wstring_view::npos) return AmuletFamily::Ant;
	if (name.find(L"Shell Amulet") != std::wstring_view::npos) return AmuletFamily::Shell;
	if (name.find(L"Cog Amulet") != std::wstring_view::npos) return AmuletFamily::Cog;
	if (name.find(L"Star Amulet") != std::wstring_view::npos) return AmuletFamily::Star;
	return AmuletFamily::Other;
}

inline std::wstring_view AmuletFamilyDisplayName(AmuletFamily fam) noexcept
{
	switch (fam)
	{
	case AmuletFamily::Moon:       return L"Moon";
	case AmuletFamily::KingBeetle: return L"King Beetle";
	case AmuletFamily::StickBug:   return L"Stick Bug";
	case AmuletFamily::Ant:        return L"Ant";
	case AmuletFamily::Shell:      return L"Shell";
	case AmuletFamily::Cog:        return L"Cog";
	case AmuletFamily::Star:       return L"Star";
	default:                       return L"Other";
	}
}

struct AmuletStatRollDef
{
	StatKey key;
	std::wstring_view label;
	EffectOp op;
	double minVal;
	double maxVal;
	double step;
	bool guaranteed;
	std::wstring_view unit;
};

// Returns the valid rollable stats & exact min..max ranges for a given amulet tier.
// Optional/random lines start at 0 (or 1.0 for multipliers) so users can turn off
// lines their in-game amulet did not roll; guaranteed stats start at their tier floor.
inline std::vector<AmuletStatRollDef> GetAmuletRollStats(std::wstring_view name)
{
	using K = StatKey;
	using O = EffectOp;

	// --- Moon ---
	if (name == L"Moon Amulet")
	{
		return {
			{ K::Capacity,           L"Capacity",            O::Flat,    25000, 250000, 25000, true,  L"" },
			{ K::TicketChance,       L"Ticket Chance",       O::Percent, 0,     5,      1,     false, L"%" },
			{ K::MovementCollection, L"Movement Collection", O::Flat,    0,     3,      1,     false, L"" },
			{ K::BondFromTreats,     L"Bond From Treats",    O::Percent, 0,     10,     1,     false, L"%" },
			{ K::BondFromBattle,     L"Bond From Battle",    O::Percent, 0,     12,     1,     false, L"%" },
			{ K::WhitePollen,        L"White Pollen",        O::Percent, 0,     50,     1,     false, L"%" },
			{ K::PollenTotal,        L"Pollen",              O::Percent, 0,     5,      1,     false, L"%" },
			{ K::HoneyPerPollen,     L"Honey Per Pollen",    O::Percent, 0,     8,      1,     false, L"%" },
			{ K::InstantConversion,  L"Instant Conversion",  O::Percent, 0,     5,      1,     false, L"%" },
			{ K::ToolPollen,         L"Tool Pollen",         O::Percent, 0,     20,     1,     false, L"%" },
			{ K::BeeGatherPollen,    L"Bee Gather Pollen",   O::Percent, 0,     25,     1,     false, L"%" }
		};
	}

	// --- King Beetle ---
	if (name == L"King Beetle Amulet")
	{
		return {
			{ K::ConvertRate,   L"Convert Rate",   O::Percent, 25, 100, 1, true,  L"%" },
			{ K::BeeAttack,     L"Bee Attack",     O::Flat,    0,  1,   1, false, L"" },
			{ K::RedBeeAttack,  L"Red Bee Attack", O::Flat,    0,  1,   1, false, L"" },
			{ K::BlueBeeAttack, L"Blue Bee Attack",O::Flat,    0,  1,   1, false, L"" }
		};
	}

	// --- Stick Bug ---
	if (name == L"Bronze Stick Bug Amulet")
	{
		return {
			{ K::Capacity,    L"Capacity",     O::Flat,       25000, 75000, 5000, true, L"" },
			{ K::ConvertRate, L"Convert Rate", O::Multiplier, 1.01,  1.08,  0.01, true, L"x" },
			{ K::ToolPollen,  L"Tool Pollen",  O::Percent,    0,     10,    1,    false, L"%" }
		};
	}
	if (name == L"Silver Stick Bug Amulet")
	{
		return {
			{ K::Capacity,       L"Capacity",         O::Flat,       75000, 125000, 5000, true,  L"" },
			{ K::ConvertRate,    L"Convert Rate",     O::Multiplier, 1.03,  1.12,   0.01, true,  L"x" },
			{ K::ToolPollen,     L"Tool Pollen",      O::Percent,    0,     12,     1,    false, L"%" },
			{ K::BondFromBattle, L"Bond From Battle", O::Percent,    0,     8,      1,    false, L"%" },
			{ K::BeeAttack,      L"Bee Attack",       O::Flat,       0,     1,      1,    false, L"" }
		};
	}
	if (name == L"Gold Stick Bug Amulet")
	{
		return {
			{ K::Capacity,       L"Capacity",         O::Flat,       125000, 200000, 5000, true,  L"" },
			{ K::ConvertRate,    L"Convert Rate",     O::Multiplier, 1.05,   1.18,   0.01, true,  L"x" },
			{ K::ToolPollen,     L"Tool Pollen",      O::Percent,    0,      15,     1,    false, L"%" },
			{ K::BondFromBattle, L"Bond From Battle", O::Percent,    0,      12,     1,    false, L"%" },
			{ K::BeeAttack,      L"Bee Attack",       O::Flat,       0,      1,      1,    false, L"" },
			{ K::RedBeeAttack,   L"Red Bee Attack",   O::Flat,       0,      1,      1,    false, L"" },
			{ K::BlueBeeAttack,  L"Blue Bee Attack",  O::Flat,       0,      1,      1,    false, L"" },
			{ K::PollenTotal,    L"Pollen",           O::Percent,    0,      6,      1,    false, L"%" }
		};
	}
	if (name == L"Diamond Stick Bug Amulet")
	{
		return {
			{ K::Capacity,         L"Capacity",           O::Flat,       200000, 300000, 5000, true,  L"" },
			{ K::ConvertRate,      L"Convert Rate",       O::Multiplier, 1.05,   1.25,   0.01, true,  L"x" },
			{ K::ToolPollen,       L"Tool Pollen",        O::Percent,    0,      20,     1,    false, L"%" },
			{ K::BondFromBattle,   L"Bond From Battle",   O::Percent,    0,      15,     1,    false, L"%" },
			{ K::BeeAttack,        L"Bee Attack",         O::Flat,       0,      1,      1,    false, L"" },
			{ K::RedBeeAttack,     L"Red Bee Attack",     O::Flat,       0,      2,      1,    false, L"" },
			{ K::BlueBeeAttack,    L"Blue Bee Attack",    O::Flat,       0,      2,      1,    false, L"" },
			{ K::AttackMultiplier, L"Bee Attack %",       O::Percent,    0,      10,     1,    false, L"%" },
			{ K::PollenTotal,      L"Pollen",             O::Percent,    0,      10,     1,    false, L"%" },
			{ K::HoneyFromToken,   L"Honey From Tokens",  O::Percent,    0,      100,    1,    false, L"%" },
			{ K::BombPollen,       L"Bomb Pollen",        O::Percent,    0,      15,     1,    false, L"%" }
		};
	}

	// --- Ant ---
	if (name == L"Bronze Ant Amulet")
	{
		return {
			{ K::ConvertRate,   L"Convert Rate",   O::Percent, 15, 35, 1, true,  L"%" },
			{ K::WhitePollen,   L"White Pollen",   O::Percent, 0,  5,  1, false, L"%" },
			{ K::RedPollen,     L"Red Pollen",     O::Percent, 0,  5,  1, false, L"%" },
			{ K::BluePollen,    L"Blue Pollen",    O::Percent, 0,  5,  1, false, L"%" }
		};
	}
	if (name == L"Silver Ant Amulet")
	{
		return {
			{ K::ConvertRate,   L"Convert Rate",   O::Percent, 30, 50, 1, true,  L"%" },
			{ K::MoveSpeed,     L"Player Movespeed",O::Flat,   0,  2,  1, false, L"" },
			{ K::CriticalPower, L"Critical Power", O::Percent, 0,  20, 1, false, L"%" },
			{ K::WhitePollen,   L"White Pollen",   O::Percent, 0,  10, 1, false, L"%" },
			{ K::RedPollen,     L"Red Pollen",     O::Percent, 0,  10, 1, false, L"%" },
			{ K::BluePollen,    L"Blue Pollen",    O::Percent, 0,  10, 1, false, L"%" }
		};
	}
	if (name == L"Gold Ant Amulet")
	{
		return {
			{ K::ConvertRate,    L"Convert Rate",    O::Percent, 50, 70, 1, true,  L"%" },
			{ K::MoveSpeed,      L"Player Movespeed",O::Flat,    0,  2,  1, false, L"" },
			{ K::CriticalChance, L"Critical Chance", O::Percent, 0,  2,  1, false, L"%" },
			{ K::CriticalPower,  L"Critical Power",  O::Percent, 0,  30, 1, false, L"%" },
			{ K::WhitePollen,    L"White Pollen",    O::Percent, 0,  15, 1, false, L"%" },
			{ K::RedPollen,      L"Red Pollen",      O::Percent, 0,  15, 1, false, L"%" },
			{ K::BluePollen,     L"Blue Pollen",     O::Percent, 0,  15, 1, false, L"%" }
		};
	}
	if (name == L"Diamond Ant Amulet")
	{
		return {
			{ K::ConvertRate,    L"Convert Rate",    O::Percent, 70, 90, 1, true,  L"%" },
			{ K::MoveSpeed,      L"Player Movespeed",O::Flat,    0,  3,  1, false, L"" },
			{ K::CriticalChance, L"Critical Chance", O::Percent, 0,  3,  1, false, L"%" },
			{ K::CriticalPower,  L"Critical Power",  O::Percent, 0,  40, 1, false, L"%" },
			{ K::BeeAttack,      L"Bee Attack",      O::Flat,    0,  1,  1, false, L"" },
			{ K::PollenTotal,    L"Pollen",          O::Percent, 0,  3,  1, false, L"%" },
			{ K::WhitePollen,    L"White Pollen",    O::Percent, 0,  20, 1, false, L"%" },
			{ K::RedPollen,      L"Red Pollen",      O::Percent, 0,  20, 1, false, L"%" },
			{ K::BluePollen,     L"Blue Pollen",     O::Percent, 0,  20, 1, false, L"%" }
		};
	}
	if (name == L"Supreme Ant Amulet")
	{
		return {
			{ K::ConvertRate,    L"Convert Rate",    O::Percent, 90, 110, 1, true,  L"%" },
			{ K::MoveSpeed,      L"Player Movespeed",O::Flat,    0,  3,   1, false, L"" },
			{ K::CriticalChance, L"Critical Chance", O::Percent, 0,  3,   1, false, L"%" },
			{ K::CriticalPower,  L"Critical Power",  O::Percent, 0,  50,  1, false, L"%" },
			{ K::BeeAttack,      L"Bee Attack",      O::Flat,    0,  1,   1, false, L"" },
			{ K::PollenTotal,    L"Pollen",          O::Percent, 0,  5,   1, false, L"%" },
			{ K::WhitePollen,    L"White Pollen",    O::Percent, 0,  30,  1, false, L"%" },
			{ K::RedPollen,      L"Red Pollen",      O::Percent, 0,  30,  1, false, L"%" },
			{ K::BluePollen,     L"Blue Pollen",     O::Percent, 0,  30,  1, false, L"%" }
		};
	}

	// --- Shell ---
	if (name == L"Bronze Shell Amulet")
	{
		return {
			{ K::Goo,            L"Goo",               O::Percent, 1, 4,  1, true,  L"%" },
			{ K::GooConversion,  L"Goo Conversion",    O::Percent, 0, 2,  1, false, L"%" },
			{ K::HoneyFromToken, L"Honey From Tokens", O::Percent, 0, 15, 1, false, L"%" }
		};
	}
	if (name == L"Silver Shell Amulet")
	{
		return {
			{ K::Goo,            L"Goo",               O::Percent, 3, 6,  1, true,  L"%" },
			{ K::GooConversion,  L"Goo Conversion",    O::Percent, 0, 3,  1, false, L"%" },
			{ K::HoneyFromToken, L"Honey From Tokens", O::Percent, 0, 25, 1, false, L"%" },
			{ K::BondFromBattle, L"Bond From Battle",  O::Percent, 0, 8,  1, false, L"%" }
		};
	}
	if (name == L"Gold Shell Amulet")
	{
		return {
			{ K::Goo,                L"Goo",               O::Percent, 5, 9,  1, true,  L"%" },
			{ K::GooConversion,      L"Goo Conversion",    O::Percent, 0, 5,  1, false, L"%" },
			{ K::HoneyFromToken,     L"Honey From Tokens", O::Percent, 0, 35, 1, false, L"%" },
			{ K::BondFromBattle,     L"Bond From Battle",  O::Percent, 0, 12, 1, false, L"%" },
			{ K::BonusConvertAmount, L"Convert Amount",    O::Flat,    0, 12, 1, false, L"" },
			{ K::WhitePollen,        L"White Pollen",      O::Percent, 0, 20, 1, false, L"%" }
		};
	}
	if (name == L"Diamond Shell Amulet")
	{
		return {
			{ K::Goo,                L"Goo",               O::Percent, 8, 12, 1, true,  L"%" },
			{ K::GooConversion,      L"Goo Conversion",    O::Percent, 0, 8,  1, false, L"%" },
			{ K::HoneyFromToken,     L"Honey From Tokens", O::Percent, 0, 45, 1, false, L"%" },
			{ K::BondFromBattle,     L"Bond From Battle",  O::Percent, 0, 16, 1, false, L"%" },
			{ K::BonusConvertAmount, L"Convert Amount",    O::Flat,    0, 18, 1, false, L"" },
			{ K::Defense,            L"Defense",           O::Percent, 0, 3,  1, false, L"%" },
			{ K::ToolPollen,         L"Tool Pollen",       O::Percent, 0, 15, 1, false, L"%" },
			{ K::WhitePollen,        L"White Pollen",      O::Percent, 0, 30, 1, false, L"%" }
		};
	}
	if (name == L"Supreme Shell Amulet")
	{
		return {
			{ K::Goo,                L"Goo",               O::Percent, 10, 15, 1, true,  L"%" },
			{ K::GooConversion,      L"Goo Conversion",    O::Percent, 0,  10, 1, false, L"%" },
			{ K::HoneyFromToken,     L"Honey From Tokens", O::Percent, 0,  50, 1, false, L"%" },
			{ K::BondFromBattle,     L"Bond From Battle",  O::Percent, 0,  20, 1, false, L"%" },
			{ K::BonusConvertAmount, L"Convert Amount",    O::Flat,    0,  25, 1, false, L"" },
			{ K::Defense,            L"Defense",           O::Percent, 0,  5,  1, false, L"%" },
			{ K::ToolPollen,         L"Tool Pollen",       O::Percent, 0,  20, 1, false, L"%" },
			{ K::PollenTotal,        L"Pollen",            O::Percent, 0,  5,  1, false, L"%" },
			{ K::WhitePollen,        L"White Pollen",      O::Percent, 0,  40, 1, false, L"%" }
		};
	}

	// --- Cog ---
	if (name == L"Bronze Cog Amulet")
	{
		return {
			{ K::Capacity,         L"Capacity",      O::Flat,    25000, 75000, 5000, true,  L"" },
			{ K::AttackMultiplier, L"Bee Attack %",  O::Percent, 0,     3,     1,    false, L"%" }
		};
	}
	if (name == L"Silver Cog Amulet")
	{
		return {
			{ K::Capacity,         L"Capacity",       O::Flat,    50000, 100000, 5000, true,  L"" },
			{ K::AttackMultiplier, L"Bee Attack %",   O::Percent, 0,     5,      1,    false, L"%" },
			{ K::RedBeeAttack,     L"Red Bee Attack", O::Flat,    0,     1,      1,    false, L"" },
			{ K::ColorlessAttack,  L"Colorless Atk",  O::Flat,    0,     1,      1,    false, L"" },
			{ K::BlueBeeAttack,    L"Blue Bee Attack",O::Flat,    0,     1,      1,    false, L"" }
		};
	}
	if (name == L"Gold Cog Amulet")
	{
		return {
			{ K::Capacity,         L"Capacity",          O::Flat,    75000, 150000, 5000, true,  L"" },
			{ K::AttackMultiplier, L"Bee Attack %",      O::Percent, 0,     8,      1,    false, L"%" },
			{ K::RedBeeAttack,     L"Red Bee Attack",    O::Flat,    0,     1,      1,    false, L"" },
			{ K::ColorlessAttack,  L"Colorless Atk",     O::Flat,    0,     1,      1,    false, L"" },
			{ K::BlueBeeAttack,    L"Blue Bee Attack",   O::Flat,    0,     1,      1,    false, L"" },
			{ K::PollenTotal,      L"Pollen",            O::Percent, 0,     5,      1,    false, L"%" },
			{ K::BubblePollen,     L"Bubble Pollen",     O::Percent, 0,     15,     1,    false, L"%" },
			{ K::FlamePollen,      L"Flame Pollen",      O::Percent, 0,     15,     1,    false, L"%" },
			{ K::BeeGatherPollen,  L"Bee Gather Pollen", O::Percent, 0,     15,     1,    false, L"%" }
		};
	}
	if (name == L"Diamond Cog Amulet")
	{
		return {
			{ K::Capacity,         L"Capacity",          O::Flat,    125000, 200000, 5000, true,  L"" },
			{ K::AttackMultiplier, L"Bee Attack %",      O::Percent, 0,      12,     1,    false, L"%" },
			{ K::RedBeeAttack,     L"Red Bee Attack",    O::Flat,    0,      2,      1,    false, L"" },
			{ K::ColorlessAttack,  L"Colorless Atk",     O::Flat,    0,      2,      1,    false, L"" },
			{ K::BlueBeeAttack,    L"Blue Bee Attack",   O::Flat,    0,      2,      1,    false, L"" },
			{ K::PollenTotal,      L"Pollen",            O::Percent, 0,      8,      1,    false, L"%" },
			{ K::BubblePollen,     L"Bubble Pollen",     O::Percent, 0,      22,     1,    false, L"%" },
			{ K::FlamePollen,      L"Flame Pollen",      O::Percent, 0,      22,     1,    false, L"%" },
			{ K::BeeGatherPollen,  L"Bee Gather Pollen", O::Percent, 0,      22,     1,    false, L"%" },
			{ K::SuperCritPower,   L"Super-Crit Power",  O::Percent, 0,      15,     1,    false, L"%" },
			{ K::HoneyFromToken,   L"Honey From Tokens", O::Percent, 0,      50,     1,    false, L"%" }
		};
	}
	if (name == L"Supreme Cog Amulet")
	{
		return {
			{ K::Capacity,             L"Capacity",          O::Flat,    200000, 250000, 5000, true,  L"" },
			{ K::AttackMultiplier,     L"Bee Attack %",      O::Percent, 0,      15,     1,    false, L"%" },
			{ K::RedBeeAttack,         L"Red Bee Attack",    O::Flat,    0,      2,      1,    false, L"" },
			{ K::ColorlessAttack,      L"Colorless Atk",     O::Flat,    0,      2,      1,    false, L"" },
			{ K::BlueBeeAttack,        L"Blue Bee Attack",   O::Flat,    0,      2,      1,    false, L"" },
			{ K::PollenTotal,          L"Pollen",            O::Percent, 0,      10,     1,    false, L"%" },
			{ K::BubblePollen,         L"Bubble Pollen",     O::Percent, 0,      30,     1,    false, L"%" },
			{ K::FlamePollen,          L"Flame Pollen",      O::Percent, 0,      30,     1,    false, L"%" },
			{ K::BeeGatherPollen,      L"Bee Gather Pollen", O::Percent, 0,      30,     1,    false, L"%" },
			{ K::SuperCritPower,       L"Super-Crit Power",  O::Percent, 0,      25,     1,    false, L"%" },
			{ K::HoneyFromToken,       L"Honey From Tokens", O::Percent, 0,      75,     1,    false, L"%" },
			{ K::Nectar,               L"Nectar",            O::Percent, 0,      5,      1,    false, L"%" },
			{ K::AbilityTokenLifespan, L"Token Lifespan",    O::Percent, 0,      10,     1,    false, L"%" }
		};
	}

	// --- Star ---
	if (name == L"Bronze Star Amulet")
	{
		return {
			{ K::CapacityMultiplier, L"Capacity", O::Multiplier, 1.25, 1.25, 0.01, true, L"x" }
		};
	}
	if (name == L"Silver Star Amulet")
	{
		return {
			{ K::CapacityMultiplier, L"Capacity",          O::Multiplier, 1.5, 1.5, 0.01, true,  L"x" },
			{ K::PollenTotal,        L"Pollen",            O::Percent,    0,   5,   1,    false, L"%" },
			{ K::WhitePollen,        L"White Pollen",      O::Percent,    0,   15,  1,    false, L"%" },
			{ K::RedPollen,          L"Red Pollen",        O::Percent,    0,   15,  1,    false, L"%" },
			{ K::BluePollen,         L"Blue Pollen",       O::Percent,    0,   15,  1,    false, L"%" },
			{ K::BeeGatherPollen,    L"Bee Gather Pollen", O::Percent,    0,   15,  1,    false, L"%" }
		};
	}
	if (name == L"Gold Star Amulet")
	{
		return {
			{ K::CapacityMultiplier, L"Capacity",           O::Multiplier, 1.75, 1.75, 0.01, true,  L"x" },
			{ K::PollenTotal,        L"Pollen",             O::Percent,    0,    10,   1,    false, L"%" },
			{ K::WhitePollen,        L"White Pollen",       O::Percent,    0,    30,   1,    false, L"%" },
			{ K::RedPollen,          L"Red Pollen",         O::Percent,    0,    30,   1,    false, L"%" },
			{ K::BluePollen,         L"Blue Pollen",        O::Percent,    0,    30,   1,    false, L"%" },
			{ K::BeeGatherPollen,    L"Bee Gather Pollen",  O::Percent,    0,    30,   1,    false, L"%" },
			{ K::InstantConversion,  L"Instant Conversion", O::Percent,    0,    5,    1,    false, L"%" }
		};
	}
	if (name == L"Diamond Star Amulet")
	{
		return {
			{ K::CapacityMultiplier, L"Capacity",           O::Multiplier, 2.0,  2.0,  0.01, true,  L"x" },
			{ K::ConvertRate,        L"Convert Rate",       O::Multiplier, 1.00, 1.15, 0.01, false, L"x" },
			{ K::PollenTotal,        L"Pollen",             O::Percent,    0,    15,   1,    false, L"%" },
			{ K::WhitePollen,        L"White Pollen",       O::Percent,    0,    50,   1,    false, L"%" },
			{ K::RedPollen,          L"Red Pollen",         O::Percent,    0,    50,   1,    false, L"%" },
			{ K::BluePollen,         L"Blue Pollen",        O::Percent,    0,    50,   1,    false, L"%" },
			{ K::BeeGatherPollen,    L"Bee Gather Pollen",  O::Percent,    0,    50,   1,    false, L"%" },
			{ K::InstantConversion,  L"Instant Conversion", O::Percent,    0,    8,    1,    false, L"%" },
			{ K::BeeAbilityRate,     L"Bee Ability Rate",   O::Percent,    0,    5,    1,    false, L"%" },
			{ K::CriticalChance,     L"Critical Chance",    O::Percent,    0,    5,    1,    false, L"%" }
		};
	}
	if (name == L"Supreme Star Amulet")
	{
		return {
			{ K::CapacityMultiplier, L"Capacity",           O::Multiplier, 2.5,  2.5,  0.01, true,  L"x" },
			{ K::ConvertRate,        L"Convert Rate",       O::Multiplier, 1.00, 1.25, 0.01, false, L"x" },
			{ K::PollenTotal,        L"Pollen",             O::Percent,    0,    20,   1,    false, L"%" },
			{ K::WhitePollen,        L"White Pollen",       O::Percent,    0,    70,   1,    false, L"%" },
			{ K::RedPollen,          L"Red Pollen",         O::Percent,    0,    70,   1,    false, L"%" },
			{ K::BluePollen,         L"Blue Pollen",        O::Percent,    0,    70,   1,    false, L"%" },
			{ K::BeeGatherPollen,    L"Bee Gather Pollen",  O::Percent,    0,    70,   1,    false, L"%" },
			{ K::InstantConversion,  L"Instant Conversion", O::Percent,    0,    12,   1,    false, L"%" },
			{ K::BeeAbilityRate,     L"Bee Ability Rate",   O::Percent,    0,    7,    1,    false, L"%" },
			{ K::CriticalChance,     L"Critical Chance",    O::Percent,    0,    7,    1,    false, L"%" }
		};
	}

	return {};
}

