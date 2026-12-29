// Copyright (c) 2026 huyngolol. All rights reserved.
// Proprietary source. See LICENSE before using or distributing this file.

#pragma once

#include "bee_catalog.h"
#include "combo_catalog.h"
#include "hive_calculator.h"
#include "hive_optimizer.h"
#include "stats_catalog.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <vector>

enum class TeamBuildMode
{
	Red,
	Blue,
	White,
	Universal
};

inline std::wstring_view TeamBuildModeName(TeamBuildMode mode) noexcept
{
	switch (mode)
	{
	case TeamBuildMode::Red: return L"Red";
	case TeamBuildMode::Blue: return L"Blue";
	case TeamBuildMode::White: return L"White";
	case TeamBuildMode::Universal: return L"Universal";
	default: return L"Universal";
	}
}

struct TeamScoreVector
{
	double baseProduction = 0.0;
	double colorSynergy = 0.0;
	double giftedBonus = 0.0;

	double Total() const noexcept
	{
		return baseProduction + colorSynergy + giftedBonus;
	}
};

struct PlannedBeePlacement
{
	int slot = 0;
	BeePlacement placement;
	double contribution = 0.0;
	double baseScore = 0.0;
	double colorScore = 0.0;
	double giftedScore = 0.0;
};

struct TeamBuildSummary
{
	bool alreadyFull = false;
	TeamBuildMode mode = TeamBuildMode::Universal;
	int targetLevel = 1;
	std::size_t beamWidth = 24;
	std::size_t existingBees = 0;
	std::size_t placedBees = 0;
	std::size_t giftedTypesAdded = 0;
	std::size_t eventBeesPlaced = 0;
	std::size_t statesPruned = 0;
	std::size_t unverifiedGiftedSkipped = 0;
	TeamScoreVector score{};
	std::vector<PlannedBeePlacement> placements;
	std::vector<std::pair<std::wstring, int>> composition;
};

namespace team_optimizer_detail
{
	inline double StatWeightForMode(StatKey key, TeamBuildMode mode) noexcept
	{
		bool isRed = (mode == TeamBuildMode::Red);
		bool isBlue = (mode == TeamBuildMode::Blue);
		bool isWhite = (mode == TeamBuildMode::White);
		bool isUni = (mode == TeamBuildMode::Universal);

		switch (key)
		{
		// Core pollen & multipliers (normalized per 1%)
		case StatKey::PollenTotal:            return 1.35;
		case StatKey::BeeGatherPollen:        return 0.70;
		case StatKey::BeeAbilityPollen:       return 1.15;
		case StatKey::ToolPollen:             return 0.80;
		case StatKey::GiftedBeePollen:        return 1.10;
		case StatKey::BombPower:              return 0.85;
		case StatKey::BombPollen:             return 0.75;
		case StatKey::BuzzBombPollen:         return isWhite ? 0.90 : (isUni ? 0.55 : 0.30);

		// Color-specific stats
		case StatKey::RedPollen:              return isRed ? 1.40 : (isUni ? 0.45 : 0.05);
		case StatKey::RedBombPollen:          return isRed ? 0.85 : (isUni ? 0.30 : 0.0);
		case StatKey::FlamePollen:            return isRed ? 0.95 : (isUni ? 0.25 : 0.0);
		case StatKey::FlameDuration:          return isRed ? 0.80 : (isUni ? 0.20 : 0.0);
		case StatKey::InstantRedConversion:   return isRed ? 1.15 : (isUni ? 0.30 : 0.0);
		case StatKey::RedFieldCapacity:       return isRed ? 0.80 : (isUni ? 0.25 : 0.0);

		case StatKey::BluePollen:             return isBlue ? 1.40 : (isUni ? 0.45 : 0.05);
		case StatKey::BlueBombPollen:         return isBlue ? 0.85 : (isUni ? 0.30 : 0.0);
		case StatKey::BubblePollen:           return isBlue ? 1.00 : (isUni ? 0.25 : 0.0);
		case StatKey::BubbleDuration:         return isBlue ? 0.85 : (isUni ? 0.20 : 0.0);
		case StatKey::InstantBlueConversion:  return isBlue ? 1.15 : (isUni ? 0.30 : 0.0);
		case StatKey::BlueFieldCapacity:      return isBlue ? 0.80 : (isUni ? 0.25 : 0.0);

		case StatKey::WhitePollen:            return isWhite ? 1.40 : (isUni ? 0.45 : 0.10);
		case StatKey::InstantWhiteConversion: return isWhite ? 1.10 : (isUni ? 0.30 : 0.05);
		case StatKey::WhiteFieldCapacity:     return isWhite ? 0.80 : (isUni ? 0.25 : 0.05);

		// Conversion & Capacity
		case StatKey::ConvertRate:            return isBlue ? 1.10 : 0.85;
		case StatKey::ConvertRateAtHive:      return isBlue ? 1.00 : 0.70;
		case StatKey::InstantConversion:      return isRed ? 1.35 : (isWhite ? 1.10 : 0.70);
		case StatKey::InstantBombConversion:  return 0.65;
		case StatKey::CapacityMultiplier:     return isBlue ? 1.25 : (isUni ? 1.05 : 0.85);

		// Crit & Attack
		case StatKey::CriticalChance:         return isRed ? 6.00 : (isWhite ? 5.20 : 4.20);
		case StatKey::CriticalPower:          return isRed ? 0.60 : (isWhite ? 0.50 : 0.35);
		case StatKey::SuperCritChance:        return isRed ? 6.80 : (isWhite ? 5.50 : 3.50);
		case StatKey::BeeAttack:              return isRed ? 1.90 : (isUni ? 1.40 : 0.80);

		// Tokens / Support / Economy / Mobility
		case StatKey::AbilityDuplicationChance: return 14.0;
		case StatKey::AbilityTokenLifespan:   return 0.90;
		case StatKey::MarkDuration:           return isWhite ? 1.10 : (isRed ? 0.85 : 0.45);
		case StatKey::HoneyPerPollen:         return 3.40;
		case StatKey::HoneyFromToken:         return 0.45;
		case StatKey::MoveSpeed:              return 0.65;
		case StatKey::LootLuck:               return 0.30;
		case StatKey::BondFromTreats:         return 0.35;
		default:                              return 0.0;
		}
	}

	inline double ColorAffinity(std::wstring_view beeColor, TeamBuildMode mode) noexcept
	{
		switch (mode)
		{
		case TeamBuildMode::Red:
			if (beeColor == L"red") return 14.0;
			if (beeColor == L"white") return 3.0;
			return -4.5;
		case TeamBuildMode::Blue:
			if (beeColor == L"blue") return 14.0;
			if (beeColor == L"white") return 3.0;
			return -4.5;
		case TeamBuildMode::White:
			if (beeColor == L"white") return 14.0;
			return -2.0;
		case TeamBuildMode::Universal:
		default:
			return 4.0;
		}
	}

	struct CandidateInfo
	{
		BeeDefinition const* def = nullptr;
		int index = 0;
		bool isEvent = false;
		double baseScore = 0.0;
		double colorScore = 0.0;
		double giftedBonusScore = 0.0;
		bool giftedHasVerifiedNumericEffect = false;
		double nonGiftedScore = 0.0;
		double giftedScore = 0.0;
		std::wstring image;
	};

	struct BeamState
	{
		std::uint64_t usedEvents = 0;
		std::uint64_t usedGifted = 0;
		TeamScoreVector score{};
		std::size_t unverifiedGiftedSkipped = 0;
		// Parent-link reconstruction keeps beam memory tiny and deterministic.
		int parentIndex = -1;
		int chosenCandidate = -1;
		bool chosenGifted = false;
		double stepContribution = 0.0;
		double stepBase = 0.0;
		double stepColor = 0.0;
		double stepGifted = 0.0;
	};

	struct HistoryLayer
	{
		std::vector<BeamState> states;
	};
}

inline TeamBuildSummary OptimizeFullTeam(
	HiveOptimizer const& currentHive,
	TeamBuildMode mode,
	int targetLevel,
	std::size_t beamWidth = 24)
{
	using namespace team_optimizer_detail;

	targetLevel = (std::clamp)(targetLevel, 1, 25);
	beamWidth = (std::clamp)(beamWidth, std::size_t{ 4 }, std::size_t{ 64 });

	TeamBuildSummary summary;
	summary.mode = mode;
	summary.targetLevel = targetLevel;
	summary.beamWidth = beamWidth;

	std::vector<int> emptySlots;
	emptySlots.reserve(HiveOptimizer::SlotCount);

	// Map BeeType -> catalog index (0..45)
	static_assert(BeeDefinitions.size() <= 64, "Bitmask requires <= 64 bee types.");
	std::array<CandidateInfo, BeeDefinitions.size()> candidates{};
	std::map<BeeType, int> typeToIndex;
	for (std::size_t i = 0; i < BeeDefinitions.size(); ++i)
	{
		auto const& def = BeeDefinitions[i];
		typeToIndex[def.type] = static_cast<int>(i);

		CandidateInfo info;
		info.def = &def;
		info.index = static_cast<int>(i);
		info.isEvent = IsEventBee(def.type);
		info.image = std::wstring(OnlineBeeImage(def.type));

		// Base production score from verified bee_catalog.h stats scaled to targetLevel.
		auto levelFactor = targetLevel - 1;
		double gather = std::floor(def.gatherAmount * (1.0 + 0.05 * levelFactor) + 0.5);
		double convert = def.convertAmount * (1.0 + 0.10 * levelFactor);
		double attack = def.attack;
		double speed = def.speed * (1.0 + 0.03 * levelFactor);
		double gatherRate = gather / (std::max)(1.0, def.gatherTime);
		double convertRate = convert / (std::max)(1.0, def.convertTime);
		double energyNorm = def.noSleep ? 1.5 : (std::min)(1.5, def.energy / 40.0);

		double wGather = 1.0, wConvert = 1.0, wAttack = 1.0, wSpeed = 1.0;
		switch (mode)
		{
		case TeamBuildMode::Red:       wGather = 1.15; wConvert = 0.70; wAttack = 1.50; wSpeed = 0.80; break;
		case TeamBuildMode::Blue:      wGather = 1.00; wConvert = 1.35; wAttack = 0.65; wSpeed = 0.90; break;
		case TeamBuildMode::White:     wGather = 1.25; wConvert = 1.05; wAttack = 0.95; wSpeed = 1.05; break;
		case TeamBuildMode::Universal: wGather = 1.05; wConvert = 1.00; wAttack = 1.00; wSpeed = 1.00; break;
		}

		// Normalized to a readable ~0..30 base scale.
		info.baseScore =
			wGather * (gatherRate / 8.0) * 6.0
			+ wConvert * (convertRate / 90.0) * 6.0
			+ wAttack * (attack / 4.0) * 5.0
			+ wSpeed * (speed / 20.0) * 3.0
			+ energyNorm * 1.5;

		info.colorScore = ColorAffinity(def.color, mode);

		// Verified numeric gifted hive bonus from stats_catalog.h only.
		auto giftedItem = FindStatItemByName(std::wstring(L"Gifted ") + std::wstring(def.name) + L" Bee");
		if (giftedItem != nullptr && !giftedItem->effects.empty())
		{
			double bonus = 0.0;
			for (auto const& effect : giftedItem->effects)
			{
				double numeric = effect.value;
				if (effect.key == StatKey::CapacityMultiplier || effect.key == StatKey::AttackMultiplier)
				{
					numeric = (effect.value - 1.0) * 100.0;
				}
				bonus += numeric * StatWeightForMode(effect.key, mode);
			}
			info.giftedBonusScore = bonus;
			info.giftedHasVerifiedNumericEffect = true;
		}
		else
		{
			info.giftedBonusScore = 0.0;
			info.giftedHasVerifiedNumericEffect = false;
		}

		info.nonGiftedScore = info.baseScore + info.colorScore;
		// Gifted individual copy also gets the verified 1.5x base scaling modifier
		// (matching CalculateHive) plus its distinct gifted hive bonus once per type.
		double giftedBaseDelta = info.baseScore * 0.45;
		info.giftedScore = info.baseScore + giftedBaseDelta + info.colorScore + info.giftedBonusScore;
		candidates[i] = std::move(info);
	}

	std::uint64_t initialEvents = 0;
	std::uint64_t initialGifted = 0;
	for (int slot = 1; slot <= HiveOptimizer::SlotCount; ++slot)
	{
		auto const& hs = currentHive.GetSlot(slot);
		if (hs.IsEmpty())
		{
			emptySlots.push_back(slot);
			continue;
		}
		++summary.existingBees;
		auto it = typeToIndex.find(hs.type);
		if (it != typeToIndex.end())
		{
			std::uint64_t bit = std::uint64_t{ 1 } << it->second;
			if (IsEventBee(hs.type))
			{
				initialEvents |= bit;
			}
			if (hs.gifted)
			{
				initialGifted |= bit;
			}
		}
	}

	if (emptySlots.empty())
	{
		summary.alreadyFull = true;
		return summary;
	}

	// Pre-sort repeatable non-event candidates by non-gifted score descending
	// and gifted candidates by gifted marginal value descending for fast,
	// deterministic beam expansion.
	std::vector<int> giftedOrder;
	std::vector<int> repeatOrder;
	giftedOrder.reserve(candidates.size());
	repeatOrder.reserve(candidates.size());
	for (auto const& c : candidates)
	{
		giftedOrder.push_back(c.index);
		if (!c.isEvent)
		{
			repeatOrder.push_back(c.index);
		}
	}
	auto byGifted = [&candidates](int a, int b)
	{
		if (std::abs(candidates[a].giftedScore - candidates[b].giftedScore) > 1e-9)
		{
			return candidates[a].giftedScore > candidates[b].giftedScore;
		}
		return candidates[a].def->name < candidates[b].def->name;
	};
	auto byRepeat = [&candidates](int a, int b)
	{
		if (std::abs(candidates[a].nonGiftedScore - candidates[b].nonGiftedScore) > 1e-9)
		{
			return candidates[a].nonGiftedScore > candidates[b].nonGiftedScore;
		}
		return candidates[a].def->name < candidates[b].def->name;
	};
	std::sort(giftedOrder.begin(), giftedOrder.end(), byGifted);
	std::sort(repeatOrder.begin(), repeatOrder.end(), byRepeat);

	// Keep top repeatable types to branch quickly while allowing high-scoring stacks.
	if (repeatOrder.size() > 6)
	{
		repeatOrder.resize(6);
	}

	std::vector<HistoryLayer> history;
	history.reserve(emptySlots.size() + 1);
	HistoryLayer initialLayer;
	BeamState root;
	root.usedEvents = initialEvents;
	root.usedGifted = initialGifted;
	initialLayer.states.push_back(root);
	history.push_back(std::move(initialLayer));

	for (std::size_t step = 0; step < emptySlots.size(); ++step)
	{
		auto const& prev = history.back().states;
		std::vector<BeamState> next;
		next.reserve(prev.size() * 14);

		for (int pIdx = 0; pIdx < static_cast<int>(prev.size()); ++pIdx)
		{
			auto const& state = prev[pIdx];

			// Branch A: add up to 10 best unused gifted distinct bee types
			// (event bees included only if not yet placed).
			int giftedAdded = 0;
			for (int cIdx : giftedOrder)
			{
				auto const& c = candidates[cIdx];
				std::uint64_t bit = std::uint64_t{ 1 } << cIdx;
				if ((state.usedGifted & bit) != 0)
				{
					continue;
				}
				if (c.isEvent && (state.usedEvents & bit) != 0)
				{
					continue;
				}

				BeamState child;
				child.usedEvents = state.usedEvents | (c.isEvent ? bit : 0);
				child.usedGifted = state.usedGifted | bit;
				double baseDelta = c.baseScore * 1.45;
				child.score.baseProduction = state.score.baseProduction + baseDelta;
				child.score.colorSynergy = state.score.colorSynergy + c.colorScore;
				child.score.giftedBonus = state.score.giftedBonus + c.giftedBonusScore;
				child.unverifiedGiftedSkipped = state.unverifiedGiftedSkipped
					+ (c.giftedHasVerifiedNumericEffect ? 0 : 1);
				child.parentIndex = pIdx;
				child.chosenCandidate = cIdx;
				child.chosenGifted = true;
				child.stepBase = baseDelta;
				child.stepColor = c.colorScore;
				child.stepGifted = c.giftedBonusScore;
				child.stepContribution = baseDelta + c.colorScore + c.giftedBonusScore;
				next.push_back(child);

				if (++giftedAdded >= 10)
				{
					break;
				}
			}

			// Branch B: repeat non-event bees (non-gifted copy once distinct gifted
			// type is already used or if a high-value color/base bee dominates).
			for (int cIdx : repeatOrder)
			{
				auto const& c = candidates[cIdx];
				BeamState child;
				child.usedEvents = state.usedEvents;
				child.usedGifted = state.usedGifted;
				child.score.baseProduction = state.score.baseProduction + c.baseScore;
				child.score.colorSynergy = state.score.colorSynergy + c.colorScore;
				child.score.giftedBonus = state.score.giftedBonus;
				child.unverifiedGiftedSkipped = state.unverifiedGiftedSkipped;
				child.parentIndex = pIdx;
				child.chosenCandidate = cIdx;
				child.chosenGifted = false;
				child.stepBase = c.baseScore;
				child.stepColor = c.colorScore;
				child.stepGifted = 0.0;
				child.stepContribution = c.nonGiftedScore;
				next.push_back(child);
			}
		}

		// Sort descending with deterministic tie-breaking on masks & candidate index.
		std::sort(next.begin(), next.end(), [](BeamState const& a, BeamState const& b)
		{
			double ta = a.score.Total();
			double tb = b.score.Total();
			if (std::abs(ta - tb) > 1e-9)
			{
				return ta > tb;
			}
			if (a.usedGifted != b.usedGifted)
			{
				return a.usedGifted < b.usedGifted;
			}
			if (a.usedEvents != b.usedEvents)
			{
				return a.usedEvents < b.usedEvents;
			}
			return a.chosenCandidate < b.chosenCandidate;
		});

		// Exact dominance pruning: for identical (usedGifted, usedEvents) at the
		// same slot count, only the highest-scoring state is kept.
		std::vector<BeamState> pruned;
		pruned.reserve((std::min)(next.size(), beamWidth));
		std::map<std::pair<std::uint64_t, std::uint64_t>, bool> seen;
		std::size_t processed = 0;
		for (auto const& st : next)
		{
			++processed;
			auto key = std::make_pair(st.usedGifted, st.usedEvents);
			if (seen.find(key) != seen.end())
			{
				++summary.statesPruned;
				continue;
			}
			seen.emplace(key, true);
			pruned.push_back(st);
			if (pruned.size() >= beamWidth)
			{
				summary.statesPruned += (next.size() - processed);
				break;
			}
		}

		HistoryLayer layer;
		layer.states = std::move(pruned);
		history.push_back(std::move(layer));
	}

	auto const& finalLayer = history.back().states;
	if (finalLayer.empty())
	{
		return summary;
	}

	auto const& best = finalLayer.front();
	summary.score = best.score;
	summary.unverifiedGiftedSkipped = best.unverifiedGiftedSkipped;

	// Reconstruct chosen bees back through parent pointers.
	std::vector<PlannedBeePlacement> chosen;
	chosen.reserve(emptySlots.size());
	int curIdx = 0;
	for (std::size_t step = emptySlots.size(); step > 0; --step)
	{
		auto const& st = history[step].states[curIdx];
		auto const& c = candidates[st.chosenCandidate];
		PlannedBeePlacement planned;
		planned.placement.type = c.def->type;
		planned.placement.image = c.image;
		planned.placement.level = targetLevel;
		planned.placement.gifted = st.chosenGifted;
		planned.contribution = st.stepContribution;
		planned.baseScore = st.stepBase;
		planned.colorScore = st.stepColor;
		planned.giftedScore = st.stepGifted;
		chosen.push_back(std::move(planned));
		curIdx = st.parentIndex;
	}

	// Order placed bees by contribution descending (deterministic tie-break).
	std::sort(chosen.begin(), chosen.end(), [](PlannedBeePlacement const& a, PlannedBeePlacement const& b)
	{
		if (std::abs(a.contribution - b.contribution) > 1e-9)
		{
			return a.contribution > b.contribution;
		}
		if (a.placement.gifted != b.placement.gifted)
		{
			return a.placement.gifted;
		}
		bool aEvent = IsEventBee(a.placement.type);
		bool bEvent = IsEventBee(b.placement.type);
		if (aEvent != bEvent)
		{
			return aEvent;
		}
		auto ad = FindBeeDefinition(a.placement.type);
		auto bd = FindBeeDefinition(b.placement.type);
		return (ad ? ad->name : L"") < (bd ? bd->name : L"");
	});

	std::map<std::wstring, int> comp;
	for (std::size_t i = 0; i < chosen.size(); ++i)
	{
		chosen[i].slot = emptySlots[i];
		auto def = FindBeeDefinition(chosen[i].placement.type);
		std::wstring label = def ? std::wstring(def->name) : L"Unknown";
		if (chosen[i].placement.gifted)
		{
			label = L"Gifted " + label;
			++summary.giftedTypesAdded;
		}
		if (IsEventBee(chosen[i].placement.type))
		{
			++summary.eventBeesPlaced;
		}
		++comp[label];
	}

	summary.placedBees = chosen.size();
	summary.placements = std::move(chosen);
	summary.composition.assign(comp.begin(), comp.end());
	std::sort(summary.composition.begin(), summary.composition.end(),
		[](auto const& a, auto const& b)
		{
			if (a.second != b.second)
			{
				return a.second > b.second;
			}
			return a.first < b.first;
		});
	return summary;
}
