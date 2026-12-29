#pragma once

#include "hive_optimizer.h"

#include <array>
#include <string_view>

struct BeeDefinition
{
	BeeType type;
	std::wstring_view name;
	std::wstring_view color;
	std::wstring_view rarity;
	double energy;
	double speed;
	double attack;
	double gatherAmount;
	double convertAmount;
	double gatherTime;
	double convertTime;
	double giftedInstantConversion;
	bool noSleep;
};

inline constexpr std::array<BeeDefinition, 46> BeeDefinitions = {{
	{ BeeType::Baby, L"Baby", L"white", L"legendary", 15, 10.5, 0, 10, 80, 5, 5, 0, false },
	{ BeeType::Basic, L"Basic", L"white", L"common", 20, 14, 1, 10, 80, 4, 4, 0, false },
	{ BeeType::Bear, L"Bear", L"white", L"event", 35, 14, 5, 15, 200, 2, 2, 0, false },
	{ BeeType::Bomber, L"Bomber", L"white", L"rare", 20, 15.4, 2, 10, 120, 4, 4, 0, false },
	{ BeeType::Brave, L"Brave", L"white", L"rare", 30, 16.8, 6, 10, 200, 4, 4, 0, false },
	{ BeeType::Bubble, L"Bubble", L"blue", L"epic", 20, 16.1, 3, 10, 160, 4, 4, 0, false },
	{ BeeType::Bucko, L"Bucko", L"blue", L"epic", 30, 15.4, 6, 17, 80, 4, 3, 0, false },
	{ BeeType::Bumble, L"Bumble", L"blue", L"rare", 40, 10.5, 1, 18, 80, 4, 4, 0, false },
	{ BeeType::Buoyant, L"Buoyant", L"blue", L"mythic", 60, 14, 4, 15, 150, 5, 3, 0, false },
	{ BeeType::Carpenter, L"Carpenter", L"white", L"legendary", 25, 11.2, 5, 10, 120, 3, 4, 0, false },
	{ BeeType::Cobalt, L"Cobalt", L"blue", L"event", 35, 18.2, 7, 10, 140, 4, 3, .1, false },
	{ BeeType::Commander, L"Commander", L"white", L"epic", 30, 14, 4, 15, 80, 4, 4, 0, false },
	{ BeeType::Cool, L"Cool", L"blue", L"rare", 20, 14, 2, 10, 120, 3, 4, 0, false },
	{ BeeType::Crimson, L"Crimson", L"red", L"event", 35, 18.2, 7, 10, 140, 4, 3, .1, false },
	{ BeeType::Demo, L"Demo", L"white", L"epic", 20, 16.8, 3, 10, 330, 4, 4, 0, false },
	{ BeeType::Demon, L"Demon", L"red", L"legendary", 20, 10.5, 8, 35, 60, 4, 4, .3, false },
	{ BeeType::Diamond, L"Diamond", L"blue", L"legendary", 20, 14, 1, 10, 1000, 4, 4, 0, false },
	{ BeeType::Digital, L"Digital", L"white", L"event", 20, 11.9, 1, 10, 80, 4, 4, 0, false },
	{ BeeType::Exhausted, L"Exhausted", L"white", L"epic", 0, 10.5, 2, 10, 240, 4.6, 4, 0, true },
	{ BeeType::Festive, L"Festive", L"red", L"event", 20, 16.1, 1, 40, 150, 4, 1, 0, false },
	{ BeeType::Fire, L"Fire", L"red", L"epic", 25, 11.2, 4, 10, 80, 4, 4, 0, false },
	{ BeeType::Frosty, L"Frosty", L"blue", L"epic", 25, 11.2, 2, 10, 80, 4, 4, 0, false },
	{ BeeType::Fuzzy, L"Fuzzy", L"white", L"mythic", 50, 11.9, 3, 100, 40, 6, 6, 0, false },
	{ BeeType::Gummy, L"Gummy", L"white", L"event", 50, 14, 4, 10, 700, 4, 4, 0, false },
	{ BeeType::Hasty, L"Hasty", L"white", L"rare", 20, 19.6, 1, 10, 80, 3, 3, 0, false },
	{ BeeType::Honey, L"Honey", L"white", L"epic", 20, 14, 2, 10, 360, 4, 2, 0, false },
	{ BeeType::Lion, L"Lion", L"white", L"legendary", 60, 19.6, 10, 20, 180, 4, 2, 0, false },
	{ BeeType::Looker, L"Looker", L"white", L"rare", 20, 14, 1, 13, 160, 4, 4, 0, false },
	{ BeeType::Music, L"Music", L"white", L"legendary", 20, 16.1, 1, 16, 240, 4, 4, 0, false },
	{ BeeType::Ninja, L"Ninja", L"blue", L"legendary", 20, 21, 4, 10, 80, 2, 2, 0, false },
	{ BeeType::Photon, L"Photon", L"white", L"event", 0, 21, 4, 20, 240, 2, 2, 0, true },
	{ BeeType::Precise, L"Precise", L"red", L"mythic", 40, 11.2, 8, 20, 80, 4, 4, 0, false },
	{ BeeType::Puppy, L"Puppy", L"white", L"event", 40, 16.1, 2, 25, 280, 4, 4, 0, false },
	{ BeeType::Rad, L"Rad", L"red", L"rare", 20, 14, 1, 13, 80, 4, 3, 0, false },
	{ BeeType::Rage, L"Rage", L"red", L"epic", 20, 15.4, 5, 10, 80, 4, 4, 0, false },
	{ BeeType::Rascal, L"Rascal", L"red", L"rare", 20, 16.1, 3, 10, 80, 4, 4, 0, false },
	{ BeeType::Riley, L"Riley", L"red", L"epic", 25, 15.4, 6, 10, 140, 2, 4, 0, false },
	{ BeeType::Shocked, L"Shocked", L"white", L"epic", 20, 19.6, 2, 10, 80, 4, 2, 0, false },
	{ BeeType::Shy, L"Shy", L"red", L"legendary", 40, 18.2, 2, 10, 320, 2, 4, 0, false },
	{ BeeType::Spicy, L"Spicy", L"red", L"mythic", 20, 14, 5, 14, 300, 4, 2, 0, false },
	{ BeeType::Stubborn, L"Stubborn", L"white", L"rare", 20, 11.9, 2, 10, 80, 4, 3, 0, false },
	{ BeeType::Tabby, L"Tabby", L"white", L"event", 28, 16.1, 4, 10, 160, 4, 3, 0, false },
	{ BeeType::Tadpole, L"Tadpole", L"blue", L"mythic", 10, 11.2, 1, 10, 120, 6, 4, 0, false },
	{ BeeType::Vector, L"Vector", L"white", L"mythic", 45.6, 16.24, 5, 18, 144, 4, 2.72, 0, false },
	{ BeeType::Vicious, L"Vicious", L"blue", L"event", 50, 17.5, 9, 10, 80, 4, 4, 0, false },
	{ BeeType::Windy, L"Windy", L"white", L"event", 20, 19.6, 4, 10, 180, 4, 2, 0, false },
}};

inline BeeDefinition const* FindBeeDefinition(BeeType type) noexcept
{
	for (auto const& definition : BeeDefinitions)
	{
		if (definition.type == type)
		{
			return &definition;
		}
	}
	return nullptr;
}