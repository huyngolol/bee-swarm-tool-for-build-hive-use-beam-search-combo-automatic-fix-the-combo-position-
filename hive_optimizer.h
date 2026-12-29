// Copyright (c) 2026 huyngolol. All rights reserved.
// Proprietary source. See LICENSE before using or distributing this file.

#pragma once

#include <array>
#include <cstddef>
#include <functional>
#include <string>
#include <unordered_set>
#include <unordered_map>
#include <utility>
#include <vector>

enum class BeeType
{
	Empty,
	Brave,
	Carpenter,
	Cobalt,
	Exhausted,
	Frosty,
	Festive,
	Honey,
	Rascal,
	Demo,
	Demon,
	Fuzzy,
	Precise,
	Spicy,
	Music,
	Commander,
	Looker,
	Photon,
	Tabby,
	Shy,
	Fire,
	Crimson,
	Bear,
	Vicious,
	Buoyant,
	Bumble,
	Digital,
	Rage,
	Stubborn,
	Basic,
	Hasty,
	Ninja,
	Lion,
	Gummy,
	Vector,
	Shocked,
	Bomber,
	Rad,
	Riley,
	Bucko,
	Cool,
	Diamond,
	Windy,
	Puppy,
	Tadpole,
	Baby,
	Bubble,
	Bomb,
	Unknown
};

struct ComboSlot
{
	int column = 0;
	int up = 0;
	BeeType type = BeeType::Empty;
};

inline bool IsEventBee(BeeType type) noexcept
{
	switch (type)
	{
	case BeeType::Bear:
	case BeeType::Cobalt:
	case BeeType::Crimson:
	case BeeType::Digital:
	case BeeType::Festive:
	case BeeType::Gummy:
	case BeeType::Photon:
	case BeeType::Puppy:
	case BeeType::Tabby:
	case BeeType::Vicious:
	case BeeType::Windy:
		return true;
	default:
		return false;
	}
}

struct BeePlacement
{
	BeeType type = BeeType::Empty;
	std::wstring image;
	int level = 1;
	bool gifted = false;
	std::wstring mutation;
	std::wstring beequip;
	int beequipScale = 100;
};

struct HiveSlot
{
	BeeType type = BeeType::Empty;
	std::wstring image;
	int level = 1;
	bool gifted = false;
	std::wstring mutation;
	std::wstring beequip;
	int beequipScale = 100;

	bool IsEmpty() const noexcept
	{
		return type == BeeType::Empty;
	}

};

struct PlacementResult
{
	bool placed = false;
	int firstSlot = 0;
	std::vector<int> slots;
};

class HiveOptimizer
{
public:
	static constexpr int SlotCount = 50;

	PlacementResult TryPlace(
		std::vector<BeePlacement> const& bees)
	{
		if (bees.empty() || bees.size() > SlotCount || !ValidBeeMetadata(bees))
		{
			return {};
		}

		for (int firstSlot = 1; firstSlot <= SlotCount; ++firstSlot)
		{
			auto result = TryPlaceFrom(firstSlot, bees);
			if (result.placed)
			{
				return result;
			}
		}

		return {};
	}

	PlacementResult TryPlace(
		std::vector<BeePlacement> const& bees,
		std::vector<ComboSlot> const& layout)
	{
		if (bees.empty() || bees.size() != layout.size()
			|| bees.size() > SlotCount || !ValidBeeMetadata(bees))
		{
			return {};
		}

		if (!IsExactComboOrder(bees, layout))
		{
			return {};
		}

		for (int firstSlot = 1; firstSlot <= SlotCount; ++firstSlot)
		{
			auto result = TryPlaceExactFrom(firstSlot, bees, layout);
			if (result.placed)
			{
				return result;
			}
		}

		return {};
	}

	PlacementResult TryPlaceAt(
		int firstSlot,
		std::vector<BeePlacement> const& bees)
	{
		if (firstSlot < 1
			|| firstSlot > SlotCount
			|| bees.empty()
		|| bees.size() > static_cast<std::size_t>(SlotCount - firstSlot + 1)
		|| !ValidBeeMetadata(bees))
		{
			return {};
		}
		return TryPlaceFrom(firstSlot, bees);
	}

	PlacementResult TryPlaceAt(
		int firstSlot,
		std::vector<BeePlacement> const& bees,
		std::vector<ComboSlot> const& layout)
	{
		if (firstSlot < 1
			|| firstSlot > SlotCount
			|| bees.empty()
			|| bees.size() != layout.size()
			|| !ValidBeeMetadata(bees))
		{
			return {};
		}
		if (!IsExactComboOrder(bees, layout))
		{
			return {};
		}
		return TryPlaceExactFrom(firstSlot, bees, layout);
	}

	HiveSlot const& GetSlot(int slot) const
	{
		static HiveSlot emptySlot;

		if (slot < 1 || slot > SlotCount)
		{
			return emptySlot;
		}

		return slots[slot - 1];
	}

	HiveSlot& GetSlot(int slot)
	{
		static HiveSlot emptySlot;

		if (slot < 1 || slot > SlotCount)
		{
			return emptySlot;
		}

		return slots[slot - 1];
	}

	bool HasBee(BeeType type) const noexcept
	{
		for (auto const& slot : slots)
		{
			if (slot.type == type)
			{
				return true;
			}
		}
		return false;
	}

	int EmptySlotCount() const noexcept
	{
		int count = 0;
		for (auto const& slot : slots)
		{
			if (slot.IsEmpty())
			{
				++count;
			}
		}
		return count;
	}

	std::size_t RequiredNewSlots(
		std::vector<BeePlacement> const& bees) const
	{
		// Combos cannot share or merge bees/slots: every bee in a combo
		// requires its own empty hive slot.
		return bees.size();
	}

	// Returns the index of the leftmost bee in `layout` (breaking ties by
	// lowest `up` coordinate so the anchor is deterministic).
	static std::size_t LeftmostAnchorIndex(std::vector<ComboSlot> const& layout) noexcept
	{
		std::size_t anchorIndex = 0;
		for (std::size_t i = 1; i < layout.size(); ++i)
		{
			if (layout[i].column < layout[anchorIndex].column
				|| (layout[i].column == layout[anchorIndex].column
					&& layout[i].up < layout[anchorIndex].up))
			{
				anchorIndex = i;
			}
		}
		return anchorIndex;
	}

	// Returns the 1-based hive slot indices occupied by `layout` when its
	// leftmost bee is anchored at `firstSlot`, or false if out of bounds,
	// bad parity, or overlapping any already-occupied slot.
	bool TryGetExactSlots(
		int firstSlot,
		std::vector<ComboSlot> const& layout,
		std::vector<int>& outSlots) const
	{
		outSlots.clear();
		if (firstSlot < 1 || firstSlot > SlotCount || layout.empty())
		{
			return false;
		}

		auto const& ref = layout[LeftmostAnchorIndex(layout)];
		auto anchor = ToCoordinate(firstSlot);
		auto anchorColumn = anchor.column + 1;
		auto anchorUp = UpCoordinate(anchor);
		outSlots.reserve(layout.size());

		for (auto const& layoutSlot : layout)
		{
			auto column = anchorColumn + layoutSlot.column - ref.column;
			auto up = anchorUp + layoutSlot.up - ref.up;
			if (column < 1 || column > 5
				|| ((up - (column - 1) % 2) & 1) != 0)
			{
				outSlots.clear();
				return false;
			}

			auto coordinate = FromUpCoordinate(column - 1, up);
			if (coordinate.row < 0 || coordinate.row >= 10)
			{
				outSlots.clear();
				return false;
			}

			auto slot = ToSlot(coordinate);
			if (!slots[slot - 1].IsEmpty())
			{
				outSlots.clear();
				return false;
			}
			outSlots.push_back(slot);
		}
		return true;
	}

	static std::vector<int> Neighbors(int slot)
	{
		auto coordinate = ToCoordinate(slot);
		std::vector<int> result;

		auto add = [&result](int row, int column)
		{
			if (row >= 0 && row < 10 && column >= 0 && column < 5)
			{
				result.push_back(ToSlot({ row, column }));
			}
		};

		add(coordinate.row - 1, coordinate.column);
		add(coordinate.row + 1, coordinate.column);
		if (coordinate.column % 2 == 0)
		{
			add(coordinate.row, coordinate.column - 1);
			add(coordinate.row - 1, coordinate.column - 1);
			add(coordinate.row, coordinate.column + 1);
			add(coordinate.row - 1, coordinate.column + 1);
		}
		else
		{
			add(coordinate.row, coordinate.column - 1);
			add(coordinate.row + 1, coordinate.column - 1);
			add(coordinate.row, coordinate.column + 1);
			add(coordinate.row + 1, coordinate.column + 1);
		}

		return result;
	}

	void Reset() noexcept
	{
		slots = {};
	}

private:
	static bool ValidBeeMetadata(std::vector<BeePlacement> const& bees) noexcept
	{
		for (auto const& bee : bees)
		{
			if (bee.level < 1 || bee.level > 25)
			{
				return false;
			}
		}
		return true;
	}

	struct Coordinate
	{
		int row;
		int column;
	};

	static Coordinate ToCoordinate(int slot) noexcept
	{
		return { (slot - 1) / 5, (slot - 1) % 5 };
	}

	static int ToSlot(Coordinate coordinate) noexcept
	{
		return coordinate.row * 5 + coordinate.column + 1;
	}

	static int UpCoordinate(Coordinate coordinate) noexcept
	{
		return coordinate.row * 2 + coordinate.column % 2;
	}

	static Coordinate FromUpCoordinate(int column, int up) noexcept
	{
		return { (up - column % 2) / 2, column };
	}

	static bool IsExactComboOrder(
		std::vector<BeePlacement> const& bees,
		std::vector<ComboSlot> const& layout)
	{
		std::unordered_set<long long> coordinates;
		for (std::size_t index = 0; index < layout.size(); ++index)
		{
			if (bees[index].type != layout[index].type)
			{
				return false;
			}

			auto key = (static_cast<long long>(layout[index].column) << 32)
				| static_cast<unsigned int>(layout[index].up);
			if (!coordinates.insert(key).second)
			{
				return false;
			}
		}
		return true;
	}

	PlacementResult TryPlaceFrom(
		int firstSlot,
		std::vector<BeePlacement> const& bees)
	{
		auto candidate = slots;
		std::vector<int> path;
		std::array<bool, SlotCount> visited{};

		std::function<bool(int, std::size_t)> search =
			[&](int slot, std::size_t index)
		{
			if (index >= bees.size()
				|| slot < 1
				|| slot > SlotCount
				|| visited[slot - 1])
			{
				return false;
			}

			// Strict disjoint placement: combos cannot share or overwrite any slot.
			if (!candidate[slot - 1].IsEmpty())
			{
				return false;
			}

			visited[slot - 1] = true;
			path.push_back(slot);
			if (index + 1 == bees.size())
			{
				return true;
			}

			for (auto next : Neighbors(slot))
			{
				if (search(next, index + 1))
				{
					return true;
				}
			}

			path.pop_back();
			visited[slot - 1] = false;
			return false;
		};

		if (!search(firstSlot, 0))
		{
			return {};
		}

		for (std::size_t index = 0; index < path.size(); ++index)
		{
			auto& target = candidate[path[index] - 1];
			target.type = bees[index].type;
			target.image = bees[index].image;
			target.level = bees[index].level;
			target.gifted = bees[index].gifted;
			target.mutation = bees[index].mutation;
			target.beequip = bees[index].beequip;
			target.beequipScale = bees[index].beequipScale;
		}

		slots = std::move(candidate);
		return { true, firstSlot, std::move(path) };
	}

	PlacementResult TryPlaceExactFrom(
		int firstSlot,
		std::vector<BeePlacement> const& bees,
		std::vector<ComboSlot> const& layout)
	{
		std::vector<int> placementSlots;
		if (!TryGetExactSlots(firstSlot, layout, placementSlots))
		{
			return {};
		}

		for (std::size_t index = 0; index < placementSlots.size(); ++index)
		{
			auto& target = slots[placementSlots[index] - 1];
			target.type = layout[index].type;
			target.image = bees[index].image;
			target.level = bees[index].level;
			target.gifted = bees[index].gifted;
			target.mutation = bees[index].mutation;
			target.beequip = bees[index].beequip;
			target.beequipScale = bees[index].beequipScale;
		}

		return { true, firstSlot, std::move(placementSlots) };
	}

	std::array<HiveSlot, SlotCount> slots{};
};
