#pragma once

#include <string_view>
#include <vector>

// Reference values supplied in BSS_Max_Stats_HOAN_THIEN (2).txt.
// These values are displayed as reference data and are not silently added to
// calculated totals when the game value is roll-dependent or conditional.
struct MaxStatsReferenceEntry
{
	std::wstring_view group;
	std::wstring_view name;
	std::wstring_view values;
};

inline std::vector<MaxStatsReferenceEntry> MaxStatsReference()
{
	return {
		{ L"Amulet", L"Supreme Star", L"Capacity x2.5; Convert Rate x1.25; Pollen +20%; White/Red/Blue Pollen +70%; Bee Gather Pollen +70%; Instant Conversion +12%; Bee Ability Rate +7%; Critical Chance +7%; Passives: Guiding, Pop, Shower, Gummy, Scorching, Saw" },
		{ L"Amulet", L"Bronze/Silver/Gold/Diamond Star", L"Capacity x1.25/x1.5/x1.75/x2; Convert Rate x1.15; Pollen +15%; White/Red/Blue Pollen +50%; Bee Gather Pollen +50%; Instant Conversion +10%; Bee Ability Rate +5%; Critical Chance +5%" },
		{ L"Amulet", L"Supreme Ant", L"Convert Rate +110%; Player Movespeed +3; Critical Chance +3%; Critical Power +50%; Bee Attack +1; Pollen +5%; White/Red/Blue Pollen +30%" },
		{ L"Amulet", L"Supreme Shell", L"Goo +15%; Goo Conversion +10%; Honey From Tokens +50%; Bond From Battle +20%; Convert Amount +25; Defense +5%; Tool Pollen +20%; Pollen +5%; White Pollen +40%; Stump Pollen +65%; listed field pollen +30%" },
		{ L"Amulet", L"Diamond Stick Bug", L"Capacity +300,000; Convert Rate x1.25; Tool Pollen +20%; Bond From Battle +15%; Bee Attack +1; Red/Blue Bee Attack +2; Bee Attack +10%; Pollen +10%; Honey From Tokens +100%; Bomb Pollen +15%" },
		{ L"Amulet", L"Supreme Cog", L"Capacity +250,000; Bee Attack +15%; Red/Colorless/Blue Bee Attack +2; Pollen +10%; Bubble/Flame/Bee Gather Pollen +30%; Super-Crit Power +25%; Honey From Tokens +75%; Nectar +5%; Ability Token Lifespan +10%" },
		{ L"Amulet", L"Moon", L"Capacity +250,000; Ticket Chance +5%; Movement Collection +3; Bond From Treats +10%; White Pollen +50%; Pollen +5%; Honey Per Pollen +8%; Instant Conversion +5%; Tool Pollen +20%; Bee Gather Pollen +25%; Pineapple Pollen +150%" },
		{ L"Amulet", L"King Beetle", L"Convert Rate +100%; normal/Red/Blue Bee Attack +1; Mushroom/Blue Flower/Clover/Strawberry/Bamboo Pollen +100%" },
		{ L"Mutation", L"CNV%", L"Convert Amount %: 0.1-0.3; rate 0.172" },
		{ L"Mutation", L"CNV+", L"Convert Amount: 20-80; rate 0.086" },
		{ L"Mutation", L"ATK%", L"Attack %: 0.05-0.2; rate 0.172" },
		{ L"Mutation", L"ATK+", L"Attack: 1-2; rate 0.043" },
		{ L"Mutation", L"GAT%", L"Gather Amount %: 0.1-0.3; rate 0.172" },
		{ L"Mutation", L"GAT+", L"Gather Amount: 2-10; rate 0.086" },
		{ L"Mutation", L"ENG%", L"Energy %: 0.1-0.4; rate 0.172" },
		{ L"Mutation", L"INS/SPD/CRT/BAR%", L"Instant Conversion 0.08-0.2; Movespeed 2-6; Critical Chance 0.01-0.03; Ability Rate 0.01-0.05" },
		{ L"Gear", L"Honey Mask", L"Pollen +25%; Bee Gather Pollen +25%; Capacity x1.25; Honey From Tokens +50%; Convert Amount +80; Defense +30%; Ability Rate +15%; Passive Coin Scatter" },
		{ L"Gear", L"Fire Mask", L"Red Pollen x1.5; Instant Red Conversion +15%; Capacity x1.25; Instant Flame Conversion +50%; Bee Attack +15%; Defense +35%; Ability Rate +15%; Passive Ignite" },
		{ L"Gear", L"Bubble Mask", L"Blue Pollen x1.5; Capacity x1.5; Blue Field Capacity x1.25; Bubble Pollen x1.25; Defense +30%; Ability Rate +15%; Passive Bubble Bombs" },
		{ L"Gear", L"Gummy Mask", L"Goo +75%; Goo Conversion +10%; White Pollen x1.25; Pollen +25%; Capacity x1.5; White Field Capacity x1.5; Defense +30%; Ability Rate +20%; Coin Scatter and Gummy Morph" },
		{ L"Gear", L"Demon Mask", L"Red Pollen x1.5; Pollen +25%; Capacity x1.5; Red Field Capacity x1.5; Instant Red Conversion +20%; Flame Pollen x1.25; Bee Attack +25%; Defense +35%; Ability Rate +20%; Ignite and X-Flame" },
		{ L"Gear", L"Diamond Mask", L"Blue Pollen x1.5; Pollen +25%; Instant Blue Conversion +15%; Bubble Pollen x1.5; Capacity x3; Defense +35%; Ability Rate +20%; Bubble Bombs and Diamond Drain" },
		{ L"Gear", L"Cobalt/Crimson Guard", L"Capacity +250,000; matching color Pollen +50%; matching Bomb Pollen +20%; matching Bee Attack +3; Defense +10%; matching critical bonus +100%/+10%; color pulser passive" },
		{ L"Gear", L"Petal Belt", L"Capacity +250,000 +50%; Convert Amount +100; Loot Luck +101%; Honey From Tokens +75%; Buzz Bomb Pollen +30%; Colorless Bee Attack +1; Petal Storm" },
		{ L"Gear", L"Coconut Belt", L"Capacity +350,000 +75%; Convert Amount +120; Loot Luck +102%; Honey From Tokens +100%; Coconut Field Pollen x1.1; Gifted Bee Pollen +10%; Bee Attack +1; Petal Storm and Combo Coconuts" },
		{ L"Gear", L"Coconut Canister", L"Capacity 1,000,000; Convert Rate +400%; Convert Rate at Hive x1.5; Instant Conversion +10%; Instant White +10%; White Pollen +100%; Emergency Coconut Shield and Inspire Coconuts" },
		{ L"Gear", L"Tools", L"Scooper 5; Rake 8.57; Clippers 15; Magnet 22.5; Vacuum 32.5; Porcelain Dipper ~245; Petal Wand ~634; Tide Popper, Dark Scythe and Gummyballer have dynamic effects" },
		{ L"Gamepass", L"x2 Bee Gather", L"Permanent: Bee Gather Pollen x2" },
		{ L"Gamepass", L"x2 Convert Speed", L"Permanent: Convert Rate At Hive x2" },
		{ L"Hive", L"Combos & Roster", L"204 hive combos synced from beeswarm.live/hive-combos; 46 bees; Level 1-25; strict disjoint placement (no shared bee slots)" },
		{ L"Hive", L"Mutations (8)", L"GAT, CNV, ATK, ENG, SPD, CRT, BAR, INS (color-coded hex outline, tag badge & level text)" }
	};
}
