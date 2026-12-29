#pragma once

#include "bee_catalog.h"
#include "beequip_catalog.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <map>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

struct MutationDefinition
{
	std::wstring_view name;
	std::wstring_view shortTag;
	std::wstring_view rangeText;
	uint8_t r;
	uint8_t g;
	uint8_t b;
	bool darkText;
};

// The 8 Bee Swarm Simulator mutations with verified in-game colors from the BSS Wiki.
inline constexpr std::array<MutationDefinition, 8> KnownMutations = {{
	{ L"Gather Amount",      L"GAT", L"+10-30% / +2-10",  34,  197,  94,  true  }, // Green
	{ L"Convert Amount",     L"CNV", L"+10-30% / +20-80", 249, 115,  22,  true  }, // Orange
	{ L"Attack",             L"ATK", L"+5-20% / +1-2",   239,   68,  68,  false }, // Red
	{ L"Energy",             L"ENG", L"+10-40%",          59,  130, 246,  false }, // Blue
	{ L"Movespeed",          L"SPD", L"+2-6",             79,  184, 240,  true  }, // #4fb8f0 Blue-Cyan
	{ L"Critical Chance",    L"CRT", L"+1-3%",            71,  207, 114,  true  }, // #47cf72 Green
	{ L"Ability Rate",       L"BAR", L"+1-5%",           168,   85, 247,  false }, // Purple
	{ L"Instant Conversion", L"INS", L"+8-20%",          243,  254,  30,  true  }  // #f3fe1e Yellow
}};

inline MutationDefinition const* FindMutationDefinition(std::wstring_view name) noexcept
{
	if (name.empty())
	{
		return nullptr;
	}
	for (auto const& mutation : KnownMutations)
	{
		if (mutation.name == name)
		{
			return &mutation;
		}
	}
	return nullptr;
}

struct HiveBeeInput
{
	std::wstring name;
	double baseGather = 0.0;
	double baseConvert = 0.0;
	double baseAttack = 0.0;
	double baseSpeed = 0.0;
	double baseEnergy = 0.0;
	double gatherTime = 0.0;
	double convertTime = 0.0;
	double giftedInstantConversion = 0.0;
	bool noSleep = false;
	int level = 1;
	bool gifted = false;
	double gatherAdd = 0.0;
	double gatherMultiplier = 1.0;
	double convertAdd = 0.0;
	double convertMultiplier = 1.0;
	double attackAdd = 0.0;
	double attackMultiplier = 1.0;
	double speedAdd = 0.0;
	double speedMultiplier = 1.0;
	double energyAdd = 0.0;
	double energyMultiplier = 1.0;
	// Hive-wide bonuses applied in the same order as tinh_hive.py.
	double globalConvertAdd = 0.0;
	double globalAttackAdd = 0.0;
	double globalGatherFactor = 1.0;
	double globalConvertFactor = 1.0;
	double globalAttackFactor = 1.0;
	double globalSpeedFactor = 1.0;
	double globalEnergyFactor = 1.0;
};

struct HiveBeeResult
{
	std::wstring name;
	int level = 1;
	bool gifted = false;
	double baseGather = 0.0;
	double baseConvert = 0.0;
	double baseAttack = 0.0;
	double baseSpeed = 0.0;
	double baseEnergy = 0.0;
	double gather = 0.0;
	double convert = 0.0;
	double attack = 0.0;
	double speed = 0.0;
	double energy = 0.0;
	double gatherTime = 0.0;
	double convertTime = 0.0;
	double instantConversion = 0.0;
	double gatherLevelGainPct = 0.0;
	double convertLevelGainPct = 0.0;
	double speedLevelGainPct = 0.0;
	double energyLevelGainPct = 0.0;
	bool hasEnergy = false;
	bool dataAvailable = false;
};

struct HiveCalculationResult
{
	std::vector<HiveBeeResult> bees;
	std::map<std::wstring, double> totals;
};

inline HiveCalculationResult CalculateHive(std::vector<HiveBeeInput> const& inputs)
{
	if (inputs.size() > 50)
	{
		throw std::invalid_argument("A hive cannot contain more than 50 bees.");
	}

	HiveCalculationResult result;
	for (auto const& input : inputs)
	{
		if (input.level < 1 || input.level > 25)
		{
			throw std::invalid_argument("Bee level must be between 1 and 25.");
		}

		auto level = input.level - 1;
		auto giftedMultiplier = input.gifted ? 1.5 : 1.0;
		auto gatherLevelFactor = 1.0 + 0.05 * level;
		auto convertLevelFactor = 1.0 + 0.10 * level;
		auto speedLevelFactor = 1.0 + 0.03 * level;
		auto energyLevelFactor = 1.0 + 0.05 * level;

		HiveBeeResult bee;
		bee.name = input.name;
		bee.level = input.level;
		bee.gifted = input.gifted;
		bee.baseGather = input.baseGather;
		bee.baseConvert = input.baseConvert;
		bee.baseAttack = input.baseAttack;
		bee.baseSpeed = input.baseSpeed;
		bee.baseEnergy = input.noSleep ? 0.0 : input.baseEnergy;
		bee.gatherLevelGainPct = 5.0 * level;
		bee.convertLevelGainPct = 10.0 * level;
		bee.speedLevelGainPct = 3.0 * level;
		bee.energyLevelGainPct = input.noSleep ? 0.0 : 5.0 * level;

		// Match reference tinh_hive.py order & rounding:
		// floor((base + add) * (1 + 0.05*k) + 0.5) * gifted * mul
		bee.gather = std::floor((input.baseGather + input.gatherAdd) * gatherLevelFactor + 0.5)
			* giftedMultiplier * input.gatherMultiplier * input.globalGatherFactor;
		// (base + add + globalFlatConvert) * (1 + 0.10*k) * gifted * mul * convertRateFactor
		bee.convert = (input.baseConvert + input.convertAdd + input.globalConvertAdd)
			* convertLevelFactor * giftedMultiplier * input.convertMultiplier * input.globalConvertFactor;
		// Bees with 0 base attack (e.g. Baby Bee) do not gain flat attack bonuses.
		bee.attack = input.baseAttack > 0.0
			? (input.baseAttack + input.attackAdd + input.globalAttackAdd)
				* giftedMultiplier * input.attackMultiplier * input.globalAttackFactor
			: 0.0;
		bee.speed = (input.baseSpeed + input.speedAdd)
			* speedLevelFactor * input.speedMultiplier * input.globalSpeedFactor;
		bee.gatherTime = input.gatherTime;
		bee.convertTime = input.convertTime;
		bee.instantConversion = input.gifted ? input.giftedInstantConversion * 100.0 : 0.0;
		bee.hasEnergy = !input.noSleep;
		bee.energy = input.noSleep
			? 0.0
			: (std::max)(0.0, (input.baseEnergy + input.energyAdd) * energyLevelFactor * input.energyMultiplier * input.globalEnergyFactor);
		bee.dataAvailable = input.baseGather != 0.0 || input.baseConvert != 0.0
			|| input.baseAttack != 0.0 || input.baseSpeed != 0.0;
		result.bees.push_back(bee);
		result.totals[L"Bee Gather Pollen"] += bee.gather;
		result.totals[L"Bee Convert Amount"] += bee.convert;
		result.totals[L"Bee Attack"] += bee.attack;
		result.totals[L"Bee Movespeed"] += bee.speed;
		result.totals[L"Bee Energy"] += bee.energy;
	}
	return result;
}

inline HiveBeeInput MakeHiveBeeInput(
	BeeType type,
	int level,
	bool gifted,
	std::wstring const& mutation = {},
	std::wstring const& beequip = {},
	int beequipScale = 100)
{
	auto definition = FindBeeDefinition(type);
	if (definition == nullptr)
	{
		HiveBeeInput unavailable;
		unavailable.name = L"Unknown";
		unavailable.level = level;
		unavailable.gifted = gifted;
		return unavailable;
	}

	HiveBeeInput input;
	input.name = std::wstring(definition->name);
	input.baseGather = definition->gatherAmount;
	input.baseConvert = definition->convertAmount;
	input.baseAttack = definition->attack;
	input.baseSpeed = definition->speed;
	input.baseEnergy = definition->energy;
	input.gatherTime = definition->gatherTime;
	input.convertTime = definition->convertTime;
	input.giftedInstantConversion = definition->giftedInstantConversion;
	input.noSleep = definition->noSleep;
	input.level = level;
	input.gifted = gifted;
	input.energyMultiplier = 1.0;

	// Max-build mode: apply the maximum listed percentage/flat roll for the
	// bee's mutation from max_stats_reference.h. Hive-wide mutations (Critical
	// Chance, Ability Rate, Instant Conversion) are aggregated in ToolWindow.
	if (mutation == L"Gather Amount")
	{
		input.gatherMultiplier = 1.30;
	}
	else if (mutation == L"Convert Amount")
	{
		input.convertMultiplier = 1.30;
	}
	else if (mutation == L"Attack")
	{
		input.attackMultiplier = 1.20;
	}
	else if (mutation == L"Energy")
	{
		input.energyMultiplier = 1.40;
	}
	else if (mutation == L"Movespeed")
	{
		input.speedAdd = 6.0;
	}

	if (auto bq = FindBeequip(beequip))
	{
		for (auto const& stat : bq->stats)
		{
			if (stat.isHiveBonus)
			{
				continue;
			}
			auto val = stat.Evaluate(beequipScale);
			switch (stat.target)
			{
			case BeequipStatTarget::BeeGatherAdd:   input.gatherAdd += val; break;
			case BeequipStatTarget::BeeGatherPct:   input.gatherMultiplier *= (1.0 + val / 100.0); break;
			case BeequipStatTarget::BeeConvertAdd:  input.convertAdd += val; break;
			case BeequipStatTarget::BeeConvertPct:  input.convertMultiplier *= (1.0 + val / 100.0); break;
			case BeequipStatTarget::BeeAttackAdd:   input.attackAdd += val; break;
			case BeequipStatTarget::BeeAttackPct:   input.attackMultiplier *= (1.0 + val / 100.0); break;
			case BeequipStatTarget::BeeSpeedAdd:    input.speedAdd += val; break;
			case BeequipStatTarget::BeeSpeedPct:    input.speedMultiplier *= (1.0 + val / 100.0); break;
			case BeequipStatTarget::BeeEnergyAdd:   input.energyAdd += val; break;
			case BeequipStatTarget::BeeEnergyPct:   input.energyMultiplier *= (std::max)(0.05, 1.0 + val / 100.0); break;
			default: break;
			}
		}
	}
	return input;
}

