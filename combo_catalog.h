// Copyright (c) 2026 huyngolol. All rights reserved.
// Proprietary source. See LICENSE before using or distributing this file.
// Combo dataset synced from https://beeswarm.live/hive-combos (204 combos).

#pragma once

#include "hive_optimizer.h"
#include "online_combo_layouts.h"

#include <string_view>
#include <initializer_list>
#include <iterator>
#include <vector>

struct ComboDefinition
{
	std::wstring_view name;
	std::wstring_view group;
	bool conflictGroup = true;
	std::vector<BeePlacement> bees;
	std::wstring_view buff = L"";
	std::vector<ComboSlot> layout;
	std::wstring_view mutation = L"";
	std::wstring_view id = L"";
};

inline std::wstring_view ComboBuff(std::wstring_view name, std::wstring_view fallback)
{
	if (name == L"Battle Momentum") return L"Haste grants +2% Bee Attack Speed per stack";
	if (name == L"Jugglers") return L"+1 Lob Bounce / Fetch lobs Buzz Bomb";
	if (name == L"Detonation Team") return L"+1 Max Bomb Combo Stacks";
	if (name == L"Honey Fountain") return L"Honey Marks lob Honey Gift when first activated";
	if (name == L"Colors Of The World Unite") return L"Red and Blue Pulse each lob a Colorless Pulse / +25% Pulse Pollen / +25% Instant Pulse Conversion";
	if (name == L"Mythic Trio") return L"+5% Mythic Bee Pollen";
	if (name == L"Snowball Fighters") return L"+20% chance for Blue Bomb to lob Blue Bomb";
	if (name == L"Molotovers") return L"+20% chance for Red Bomb to lob Red Bomb";
	if (name == L"Limit Breakers") return L"+1 Max Color Boost Stacks";
	if (name == L"Locked In") return L"+1 Max Focus Stacks";
	if (name == L"Flow State") return L"+10% Focus Duration";
	if (name == L"Cat Nap") return L"+25% Tabby Bee Pollen / Tabby Love lobs 2 Inspires";
	if (name == L"Malice") return L"+25% Unique Instant Bomb Conversion";
	if (name == L"Rare Squad") return L"+20% Rare Bee Pollen";
	if (name == L"Epic Squad") return L"+20% Epic Bee Pollen";
	if (name == L"Legendary Squad") return L"+20% Legendary Bee Pollen";
	if (name == L"Basic Squad") return L"+20% Basic Bee Pollen";
	if (name == L"Gummy Force") return L"+5% Honey Per Goo / Bombs lob Globs";
	if (name == L"The Radicals") return L"+1 Max Red Boost Stacks";
	if (name == L"The Non-Chalanters") return L"+1 Max Blue Boost Stacks";
	if (name == L"Hot Potato") return L"Fuzz Bombs lob Inferno";
	if (name == L"Ray Of Light") return L"Beamstorm fully Pollinates hit flowers";
	if (name == L"The Observed") return L"+10% Critical Power";
	if (name == L"The Defenders") return L"+2 Rare Bee Attack";
	if (name == L"Peekaboo") return L"Baby Love lobs Buzz Bomb";
	if (name == L"Traffic Jam") return L"+1 Max Rage Stacks";
	if (name == L"Hot Air Balloon") return L"Balloons over Flames lob 1 Buzz Bomb every 5 seconds / x1.2 Hive Balloon Convert Rate";
	if (name == L"The Infants") return L"+10% Baby Love Duration";
	if (name == L"The Synthesizers") return L"+20% Melody Duration";
	if (name == L"Triangle Trap") return L"Enemies caught in a Triangulate are Impaled";
	if (name == L"Pyronado") return L"Flames hit by Tornado lob Red Bombs";
	if (name == L"Explosively Cool") return L"+10% chance for Blue Boost to lob Buzz Bomb";
	if (name == L"Call of The Pride") return L"Scratch causes every Lion Bee to lob a Buzz Bomb+";
	if (name == L"Tis The Season") return L"Festive Gift lobs Snowflakes (during Beesmas Only)";
	if (name == L"Wish Upon A Star") return L"Melody has a 25% chance to spawn a Shooting Star";
	if (name == L"Timmy's Wish") return L"Lion Bees have a 10% chance to spawn a Shooting Star when gathering";
	if (name == L"Wishful Wealth") return L"Honey Gifts spawns a Shooting Star";
	if (name == L"Fervent Wish") return L"+10% Dark Flame Pollen / Dark Flames have a 5% chance to summon a Shooting Star when spawned";
	if (name == L"Floating Wish") return L"+10% Capacity / Hitting a Balloon with a Tidal Wave spawns a Shooting Star";
	if (name == L"Leader's Wish") return L"x1.2 Tool Pollen / Every 40th Collector Swing spawns a Shooting Star";
	if (name == L"Chubby Cheeks") return L"+25% Capacity";
	if (name == L"Mischief Maker") return L"+1 Lob Bounce / Defeating an enemy on a field lobs a Red Bomb";
	if (name == L"Swift Scooper") return L"+10% Collector Speed";
	if (name == L"Crater Conversion") return L"+50% Unique Instant Buzz Bomb Conversion";
	if (name == L"Myth-O-Logy") return L"x1.1 Capacity / Mythic Bees have a 5% chance to lob copies of their ability when spawning an Ability Token";
	if (name == L"Traitor") return L"Bubbles have a 10% chance to lob Red Bomb";
	if (name == L"Cayennester") return L"x1.1 Red Field Capacity";
	if (name == L"Tough Crowd") return L"Focus has a 20% chance to lob Rage";
	if (name == L"Microboosters") return L"+5% Pollen";
	if (name == L"Bumble Buddies") return L"+10% Capacity";
	if (name == L"Sillies") return L"+25% Capacity";
	if (name == L"TNT Time") return L"+20% Bomb Pollen";
	if (name == L"Red Handed") return L"+20% Red Field Capacity";
	if (name == L"Big Jug") return L"+20% White Field Capacity";
	if (name == L"Flower Power") return L"Blooms may summon a Shooting Star. Chance increases with Bloom level.";
	if (name == L"Teddy Toss") return L"Bear Morph lobs Inspire";
	if (name == L"Furry Frenzy") return L"+20% chance for Buzz Bomb to lob Buzz Bomb";
	if (name == L"Frisbee Team") return L"+20% chance for Blue Boost to lob Buzz Bomb";
	if (name == L"Big Snowman") return L"+20% Blue Field Capacity";
	if (name == L"Hateful Heart") return L"+20% Red Field Capacity";
	if (name == L"Secret Assault") return L"Ninja Bees have a 50% chance to lob Blue Bomb when gathering";
	if (name == L"Unbelievable Bloat") return L"+20% Capacity";
	if (name == L"Sensei's Speed") return L"+100% Brave Bee Attack Speed / +25% Brave Bee Movespeed / +2 Brave Bee Attack";
	if (name == L"Unexpected Surprise") return L"+20% Capacity / Bombs have a 0.5% chance to lob Inspire";
	if (name == L"Inciner-Hate") return L"+20% Unique Instant Conversion";
	if (name == L"Soda Sippers") return L"+5% Refreshing Nectar";
	if (name == L"Pre-Workout") return L"+5% Invigorating Nectar";
	if (name == L"Meal Replacement") return L"+5% Satisfying Nectar";
	if (name == L"Brilliant Blend") return L"+5% Motivating Nectar";
	if (name == L"Sleepy-Time Tea") return L"+5% Comforting Nectar";
	if (name == L"Nectar Of The Gods") return L"+5% Nectar";
	if (name == L"King Of Fighters") return L"+1 Bee Attack";
	if (name == L"Red Team Go!") return L"+15% Red Pollen";
	if (name == L"Blue Team Go!") return L"+15% Blue Pollen";
	if (name == L"The Undyed") return L"+10% White Pollen";
	if (name == L"The Handsome") return L"Honey Gift has a 75% chance to lob Honey Gift";
	if (name == L"Red Riches") return L"+10% Red Pollen / +10% Honey From Tokens / Honey Gift lobs Red Boost";
	if (name == L"Crystal Snowballs") return L"+10% Convert Rate / +10% Blue Pollen / Honey Gift lobs Blue Bomb+";
	if (name == L"Winds Of Wealth") return L"Honey Gift lobs White Boost";
	if (name == L"Hot Shot") return L"+5% Critical Power / +15% Unique Instant Red Conversion";
	if (name == L"Stuck In Our Ways") return L"Pollen Marks lob Buzz Bomb+ when first activated";
	if (name == L"Popular Pupil") return L"+20% Instant Blue Bomb Conversion";
	if (name == L"My Mixtape") return L"Melody has a 5% chance to lob Inferno";
	if (name == L"Chain Of Stars") return L"Inspire has a 25% chance to spawn a Shooting Star";
	if (name == L"Happy Cat") return L"Scratch Pollinates flowers / Scratch lobs Inspire";
	if (name == L"Emboldening Song") return L"Melody grants +25% Capacity";
	if (name == L"Normies") return L"+10% Pollen / +10% Capacity";
	if (name == L"Forest Fire") return L"Bear Morphs grant +25% Unique Instant Conversion / Bear Morph grants +25% Flame Pollen";
	if (name == L"Hyper Pop") return L"+20% Bubble Pollen / Melody spawns 2 Bubbles on the field";
	if (name == L"Melting Malice") return L"+20% Unique Instant Conversion";
	if (name == L"Red Buds") return L"Blooms lob Red Boost";
	if (name == L"Blue Buds") return L"Blooms lob Blue Bomb+";
	if (name == L"Buzz Buds") return L"Blooms lob Buzz Bomb+";
	if (name == L"Sip Of Life") return L"+5% Honey Per Goo / Bees have a 10% chance to lob Inspire when sipping from Planters";
	if (name == L"The Three Kings") return L"+10% Pollen / +10% Capacity";
	if (name == L"Safari") return L"+10% Pollen";
	if (name == L"Little Legion") return L"+1 Bee Attack";
	if (name == L"Epic Winners") return L"Epic Bees have a 5% chance to lob Inspire when gathering";
	if (name == L"Prairie Dogs") return L"Fetch lobs Focus";
	if (name == L"Tri-Top Triad") return L"Triangulates spawn a Shooting Star for every Red or Blue Boost they collect";
	if (name == L"Courage") return L"+4 Brave Bee Attack";
	if (name == L"Lucky Stars") return L"+10% Loot Luck";
	if (name == L"Rock Star") return L"Melody grants +25% Super-Crit Power / Melody has a 50% chance to spawn a Shooting Star";
	if (name == L"Baby Hate") return L"Baby Love grants +25% Unique Instant Conversion";
	if (name == L"Melting Point") return L"+20% Unique Instant Conversion";
	if (name == L"Evapor-Hate") return L"Blue Boost grants +5% Unique Instant Conversion per Stack";
	if (name == L"Fusion Bomb") return L"+20% Unique Instant Bomb Conversion / +20% Bomb Pollen";
	if (name == L"Lickity Split") return L"+25% Unique Instant Bomb Conversion / Frogs lob Buzz Bomb+ when they lick a Balloon";
	if (name == L"Demo Derby") return L"Haste lobs Buzz Bomb";
	if (name == L"Distraction") return L"Focus lobs Buzz Bomb";
	if (name == L"Brave Bomber") return L"Brave Bee lobs Buzz Bomb+ when Gathering";
	if (name == L"Buzzble Buddies") return L"Bubbles have a 5% chance to lob Buzz Bomb+";
	if (name == L"Red Faction") return L"+1 Max Red Boost Stacks";
	if (name == L"Static Fur") return L"+25% Bee Gather Pollen / +25% Instant Bee Gather Conversion";
	if (name == L"Quick Converters") return L"x1.1 Convert Rate";
	if (name == L"Bloat Buddies") return L"+20% Capacity";
	if (name == L"Viscous Bee") return L"+1 Blue Bee Attack / Honey Mark lobs Blue Bomb+";
	if (name == L"Money Mark") return L"Pollen Marks lob Honey Gift when first activated";
	if (name == L"Detonation Marks") return L"Marks lob Buzz Bomb when first activated";
	if (name == L"The Diligent") return L"+50% Unique Instant Bee Gather Conversion";
	if (name == L"Getting Revenge") return L"+15% White Pollen / +15% Red Pollen / +5% Unique Instant Conversion / -30% Blue Pollen";
	if (name == L"Chain Of Command") return L"Token Links lob Buzz Bomb";
	if (name == L"Anger Unmanagement") return L"Rage grants +10% Critical Power per stack";
	if (name == L"The Furious") return L"Rage grants +1% Super Crit Chance per stack";
	if (name == L"Candlestack") return L"Bomb Combo grants +10% Flame Pollen per stack";
	if (name == L"Better Off Alone") return L"+5% Pollen / +5% Red Pollen / +5% White Pollen / +5% Blue Pollen / +5% Capacity / +5% Convert Rate / +5% Convert Rate At Hive / +5% Honey At Hive / +5% Honey From Tokens / +5% Unique Instant Conversion";
	if (name == L"Imploders") return L"+10% Bomb Pollen / +10% Bubble Pollen";
	if (name == L"Tri-Toss") return L"+10% White Pollen / Buzz Bombs collected with Triangulate lob Buzz Bomb+";
	if (name == L"Goo Unit") return L"+5% Honey Per Goo / +5% Honey From Tokens";
	if (name == L"Bounce Brigade") return L"+2 Lob Bounces / +20% Lob Pollen";
	if (name == L"Boundary Bouncers") return L"+1 Lob Field Boundary Bounce / +20% Lob Pollen";
	if (name == L"The Pluckers") return L"+10% Bubble Pollen / Catching a Bloom Petal spawns a Bubble on the field";
	if (name == L"Super Rangers") return L"Photon Bee learns Colorless Pulse / Colorless Pulse lobs Red and Blue Pulse / +25% Instant Pulse Conversion";
	if (name == L"Big Brothers") return L"+10% Pollen / +10% Bee Attack";
	if (name == L"Feel The Force") return L"+25% Bomb Pollen / +25% Unique Instant Bomb Conversion";
	if (name == L"The Kindlers") return L"Catching a Bloom Petal has a 50% chance to spawn a Flame on the field";
	if (name == L"Rest Azured") return L"+10% Blue Pollen / +10% Blue Bomb Pollen / +10% Bee Energy";
	if (name == L"Spelunky Pup") return L"Puppy Love lobs Treats";
	if (name == L"Petals in the Wind") return L"Blooms have a 5%-75% chance to lob White Boost. Chance increases with Bloom Level.";
	if (name == L"Natural Disaster") return L"Tornado lobs Buzz Bombs+";
	if (name == L"Brilliant Bombs") return L"+10% Blue Pollen / +10% Bomb Pollen / Honey Gift lobs Buzz Bomb+";
	if (name == L"Flames of Fury") return L"+10% Flame Pollen / Inferno lobs Rage / Rage grants +10% Flame Pollen per stack";
	if (name == L"Bet It All On Boosts") return L"+3 Max Color Boost Stacks / x0.5 Color Boost duration";
	if (name == L"Fleeting Focus") return L"+2 Max Focus Stacks / x0.5 Focus Duration";
	if (name == L"The Sprinters") return L"+2 Max Haste Stacks / x0.5 Haste Duration";
	if (name == L"Tenuous Collaboration") return L"Color Boosts grant +1% Pollen per stack / x0.75 Color Boost Duration";
	if (name == L"Boosted Bombs") return L"+10% Bomb Pollen / Buzz Bombs have a 25-75% chance to lob Red or Blue Boost at random. Chance scales with bee lvl.";
	if (name == L"Balloon Barrage") return L"+10% Bomb Pollen / +10% Lob Pollen / Hitting a Balloon with a Tidal Wave always lobs a Buzz Bomb+";
	if (name == L"Epic Jugglers") return L"+10% Lob Pollen / +10% Unique Lob Instant Conversion / +100% Epic Bee Ability Rate / Epic Bees lob Abilities instead of making Ability Tokens";
	if (name == L"Gotta Go Fast") return L"+1% Bee Movespeed / +5% Bee Attack Speed";
	if (name == L"Blitzkrieg Pop") return L"Haste lobs Buzz Bomb / Haste spawns a Bubble on the Field";
	if (name == L"Fast Fetchers") return L"+50% Lob Pollen / +25% Lob Speed";
	if (name == L"Tiny Dancers") return L"+50% Lob Pollen / -40% Lob Size";
	if (name == L"Rascal Traps") return L"+1 Lob Field Boundary Bounce / +10% Red Bomb Pollen / Blooms lob Red Bomb";
	if (name == L"Bluems") return L"Blooms lob Blue Boost";
	if (name == L"Honey Buds") return L"+10% Honey From Tokens / Blooms lob Honey Gift";
	if (name == L"Duping Dippers") return L"Bees lob one of their abilities when sipping from a Planter";
	if (name == L"Cosmic Coconuts") return L"Catching a Coconut has a 50% chance to spawn a Shooting Star";
	if (name == L"Lobbing Links") return L"Token Link lobs Buzz Bomb";
	if (name == L"Blunter Gatherers") return L"+10% Blue Pollen / +10% Bee Gather Pollen / +5% Blue Bee Attack";
	if (name == L"Hive Hustle") return L"x1.2 Convert Rate at Hive";
	if (name == L"Loose Tooth") return L"+1 Lion Bee Attack / Lion Bee has a tiny chance to lob a Stinger when attacking (increases with bee lvl)";
	if (name == L"Extra Oomphers") return L"+25% Bomb Pollen";
	if (name == L"Liquid Gold") return L"+1 Lob Field Boundary Bounce / Golden Bubbles lob Honey Gift";
	if (name == L"Leafy Landmines") return L"Leaves lob Buzz Bomb+";
	if (name == L"Blue Barrage") return L"+10% Bomb Pollen / +10% Blue Bomb Pollen / Balloons lobs Blue Bomb when hit by a Lob";
	if (name == L"Instant Gratification") return L"+10% White Pollen / +10% Unique Instant Conversion / +10% Honey From Instant Conversion";
	if (name == L"Pentamarks") return L"+5% Mark Ability Pollen / Catching 5 or more Marks in a Triangulate spawns a Shooting Star";
	if (name == L"Frog's Farewell") return L"+10% Bubble Pollen / +10% Bomb Pollen / Frogs lob Blue Bomb+ when they despawn / Gifted Frogs have a 5% chance to lob Inspire when they despawn";
	if (name == L"Greyscale") return L"+10% White Pollen / +10% White Field Capacity / +10% Bomb Pollen";
	if (name == L"Bullies") return L"x1.2 Bomb Pollen / +10% Unique Instant Conversion / +10% Bee Attack / -25% Baby Love Duration";
	if (name == L"Yellow Magic Orchestra") return L"Melody grants +25% Honey From Tokens / Melody has a 25% chance to lob Honey Gift";
	if (name == L"Walk On The Wild Side") return L"x1.2 Capacity / Haste grants x1.05 Pollen per Stack / x0.5 Haste Duration";
	if (name == L"Forever Young") return L"Gifted Basic Bees with Ability Rate Mutations lob Inspire when gathering / x0.75 Pollen / x0.75 Inspire Duration / x0.75 Lob Size";
	if (name == L"Boom, Boom, Boom, Boom!!") return L"+10% Bomb Pollen / +10% Unique Instant Bomb Conversion / Bombs lob small copies of themselves";
	if (name == L"Puddle Buddies") return L"+10% Blue Field Capacity / +10% Blue Pollen";
	if (name == L"Knock On Wood") return L"+10% Bomb Pollen / Catching a Coconut lobs a Buzz Bomb+";
	if (name == L"Furry Friends") return L"+10% Event Bee Pollen / +10% Capacity";
	if (name == L"Wish Upon a Mark") return L"+10% White Pollen / Standing in a Mark for 5 seconds spawns a Shooting Star";
	if (name == L"Sprout Slayers") return L"+10% Bee Gather Pollen / x2 Damage to Sprouts";
	if (name == L"I Want My Honey And I Want It Now") return L"+10% Honey From Tokens / x1.2 Convert Rate";
	if (name == L"Fighter Jet") return L"+10% White Pollen / +10% White Field Capacity / +10% Unique Instant Conversion / Triangulates lob Buzz Bomb+";
	if (name == L"Trampoline") return L"+1 Lob Field Boundary Bounce / +10% Triangulate Pollen / Lobs bounce off of Triangulates";
	if (name == L"True Blue") return L"+10% Blue Pollen / +10% Blue Bomb Pollen / +10% Blue Field Capacity";
	if (name == L"Bubblegum Grenades") return L"+5% Honey Per Goo / Bubbles popped over Goo are empowered. They consume the Goo to collect more pollen, lob a Buzz Bomb+, and deal damage to nearby enemies.";
	if (name == L"Degunkulation") return L"+10% White Pollen / Triangulates consume Goo to gain between x1.1-x2 Pollen";
	if (name == L"On The Mark") return L"Hitting a Mark with a Petal Shuriken, Gummyball, or Tidal Wave lobs Buzz Bomb";
	if (name == L"The Accelerators") return L"Color Boosts grant an additional 10% Pollen of their color per stack / x0.5 Color Boost Duration";
	if (name == L"Fleeting Tune") return L"Melody grants an additional +50% Critical Power / x0.5 Melody Duration";
	if (name == L"The Overclockers") return L"x2 Duped Ability Pollen / +50% Unique Instant Duped Ability Conversion / x0.5 Duped Ability Token Duration";
	if (name == L"Aphid Hunters") return L"+5% Bee Attack / x2 Damage to Aphids / Aphids drop a Stinger";
	if (name == L"White Out") return L"+20% Unique Instant Triangulate Conversion / +20% Unique Instant Bomb Conversion / Catching a lobbed Bomb has a 5% chance to lob White Boost";
	if (name == L"Out Of Reach") return L"+25% Lob Pollen / Token Link no longer collects Tokens / Token Link lobs Buzz Bomb+ twice";
	if (name == L"Fertile Fields") return L"+1 Max Field Boost Stacks";
	if (name == L"Double Time") return L"All Ability Tokens have a 10% chance to lob copies of themselves / x0.5 Ability Token Lifespan";
	if (name == L"Reaction Time") return L"x1.25 Capacity / x0.5 Ability Token Lifespan";
	if (name == L"Shuriken Shards") return L"Popping a Bubble with a Petal Shuriken or Tidal Wave lobs a Blue Bomb";
	if (name == L"The Main Event") return L"x1.05 Event Bee Pollen / x1.05 Bee Gather Pollen / x1.05 Capacity / x1.05 Convert Rate";
	if (name == L"Bleached Boosters") return L"x1.05 White Pollen / x1.05 Bomb Pollen / x1.05 Coconut Field Pollen";
	if (name == L"Culling Polygons") return L"+20% Triangulate Pollen / Every Flame or Bubble caught in a Triangulate is consumed to lob a Buzz Bomb+";
	if (name == L"Lobflation") return L"+10% Capacity / +25% Lob Size";
	if (name == L"Cool Catchers") return L"+1 Lob Bounce / +10% Lob Size / -10% Lob Speed";
	if (name == L"Dazzling Drain") return L"x1.05 Convert Rate / Diamond Drain lobs 3 Blue Bomb+ / Diamond Drain lobs 3 Buzz Bomb+ / Diamond Drain lobs 3 Inspires";
	if (name == L"Fleeting Marks") return L"+2 Max Pollen Mark Stacks / +2 Max Honey Mark Stacks / x0.75 Pollen Mark Duration / x0.75 Honey Mark Duration";
	if (name == L"Non-Chalanters") return L"+1 Max Blue Boost Stacks";
	return fallback.empty() ? L"Buff description unavailable" : fallback;
}

inline std::wstring ComboDisplayText(
	std::wstring_view name,
	std::wstring_view buff)
{
	return std::wstring(name) + L" | " + std::wstring(buff);
}

inline std::wstring_view OnlineBeeImage(BeeType type)
{
	switch (type)
	{
	case BeeType::Baby: return L"Assets/babybee.png";
	case BeeType::Basic: return L"Assets/basicbee.png";
	case BeeType::Bomber: return L"Assets/bomberbee.png";
	case BeeType::Brave: return L"Assets/bravebee.png";
	case BeeType::Bubble: return L"Assets/bubblebee.png";
	case BeeType::Bucko: return L"Assets/buckobee.png";
	case BeeType::Bumble: return L"Assets/Bumblebee.png";
	case BeeType::Buoyant: return L"Assets/buoyantbee.png";
	case BeeType::Carpenter: return L"Assets/carpenterbee.png";
	case BeeType::Cobalt: return L"Assets/cobaltbee.png";
	case BeeType::Commander: return L"Assets/commanderbee.png";
	case BeeType::Cool: return L"Assets/coolbee.png";
	case BeeType::Crimson: return L"Assets/crimsonbee.png";
	case BeeType::Demon: return L"Assets/demonbee.png";
	case BeeType::Diamond: return L"Assets/diamondbee.png";
	case BeeType::Digital: return L"Assets/digitalbee.png";
	case BeeType::Exhausted: return L"Assets/exhaustedbee.png";
	case BeeType::Fire: return L"Assets/firebee.png";
	case BeeType::Frosty: return L"Assets/frostybee.png";
	case BeeType::Fuzzy: return L"Assets/fuzzybee.png";
	case BeeType::Gummy: return L"Assets/gummybee.png";
	case BeeType::Hasty: return L"Assets/hastybee.png";
	case BeeType::Honey: return L"Assets/honeybee.png";
	case BeeType::Lion: return L"Assets/lionbee.png";
	case BeeType::Looker: return L"Assets/lookerbee.png";
	case BeeType::Music: return L"Assets/musicbee.png";
	case BeeType::Ninja: return L"Assets/ninjabee.png";
	case BeeType::Photon: return L"Assets/photonbee.png";
	case BeeType::Precise: return L"Assets/precisebee.png";
	case BeeType::Puppy: return L"Assets/puppybee.png";
	case BeeType::Rad: return L"Assets/radbee.png";
	case BeeType::Rage: return L"Assets/ragebee.png";
	case BeeType::Rascal: return L"Assets/rascalbee.png";
	case BeeType::Riley: return L"Assets/rilleybee.png";
	case BeeType::Demo: return L"Assets/demobee.png";
	case BeeType::Bear: return L"Assets/bearbee.png";
	case BeeType::Shocked: return L"Assets/shockedbee.png";
	case BeeType::Shy: return L"Assets/shybee.png";
	case BeeType::Spicy: return L"Assets/spicybee.png";
	case BeeType::Stubborn: return L"Assets/stubbornbee.png";
	case BeeType::Tabby: return L"Assets/tabbybee.png";
	case BeeType::Tadpole: return L"Assets/tadpolebee.png";
	case BeeType::Vector: return L"Assets/vectorbee.png";
	case BeeType::Vicious: return L"Assets/viciousbee.png";
	case BeeType::Windy: return L"Assets/windybee.png";
	case BeeType::Festive: return L"Assets/festivebee.png";
	default: return L"Assets/basicbee.png";
	}
}

struct ManualBeeDefinition
{
	std::wstring_view name;
	BeePlacement placement;
};

inline std::vector<ManualBeeDefinition> KnownManualBees()
{
	return {
		{ L"Rascal Bee", { BeeType::Rascal, L"Assets/rascalbee.png" } },
		{ L"Demo Bee", { BeeType::Demo, L"Assets/demobee.png" } },
		{ L"Demon Bee", { BeeType::Demon, L"Assets/demonbee.png" } },
		{ L"Fuzzy Bee", { BeeType::Fuzzy, L"Assets/fuzzybee.png" } },
		{ L"Precise Bee", { BeeType::Precise, L"Assets/precisebee.png" } },
		{ L"Spicy Bee", { BeeType::Spicy, L"Assets/spicybee.png" } },
		{ L"Music Bee", { BeeType::Music, L"Assets/musicbee.png" } },
		{ L"Commander Bee", { BeeType::Commander, L"Assets/commanderbee.png" } },
		{ L"Looker Bee", { BeeType::Looker, L"Assets/lookerbee.png" } },
		{ L"Photon Bee", { BeeType::Photon, L"Assets/photonbee.png" } },
		{ L"Tabby Bee", { BeeType::Tabby, L"Assets/tabbybee.png" } },
		{ L"Shy Bee", { BeeType::Shy, L"Assets/shybee.png" } },
		{ L"Fire Bee", { BeeType::Fire, L"Assets/firebee.png" } },
		{ L"Crimson Bee", { BeeType::Crimson, L"Assets/crimsonbee.png" } },
		{ L"Vicious Bee", { BeeType::Vicious, L"Assets/viciousbee.png" } },
		{ L"Rad Bee", { BeeType::Rad, L"Assets/radbee.png" } },
		{ L"Riley Bee", { BeeType::Riley, L"Assets/rilleybee.png" } },
		{ L"Bucko Bee", { BeeType::Bucko, L"Assets/buckobee.png" } },
		{ L"Cool Bee", { BeeType::Cool, L"Assets/coolbee.png" } },
		{ L"Diamond Bee", { BeeType::Diamond, L"Assets/diamondbee.png" } },
		{ L"Windy Bee", { BeeType::Windy, L"Assets/windybee.png" } },
		{ L"Puppy Bee", { BeeType::Puppy, L"Assets/puppybee.png" } },
		{ L"Tadpole Bee", { BeeType::Tadpole, L"Assets/tadpolebee.png" } },
		{ L"Baby Bee", { BeeType::Baby, L"Assets/babybee.png" } },
		{ L"Bomber Bee", { BeeType::Bomber, L"Assets/bomberbee.png" } },
		{ L"Gummy Bee", { BeeType::Gummy, L"Assets/gummybee.png" } },
		{ L"Vector Bee", { BeeType::Vector, L"Assets/vectorbee.png" } },
		{ L"Hasty Bee", { BeeType::Hasty, L"Assets/hastybee.png" } },
		{ L"Ninja Bee", { BeeType::Ninja, L"Assets/ninjabee.png" } },
		{ L"Lion Bee", { BeeType::Lion, L"Assets/lionbee.png" } },
		{ L"Basic Bee", { BeeType::Basic, L"Assets/basicbee.png" } },
		{ L"Stubborn Bee", { BeeType::Stubborn, L"Assets/stubbornbee.png" } },
		{ L"Bumble Bee", { BeeType::Bumble, L"Assets/Bumblebee.png" } },
		{ L"Buoyant Bee", { BeeType::Buoyant, L"Assets/buoyantbee.png" } },
		{ L"Digital Bee", { BeeType::Digital, L"Assets/digitalbee.png" } },
		{ L"Shocked Bee", { BeeType::Shocked, L"Assets/shockedbee.png" } },
		{ L"Rage Bee", { BeeType::Rage, L"Assets/ragebee.png" } },
		{ L"Bear Bee", { BeeType::Bear, L"Assets/bearbee.png" } },
		{ L"Brave Bee", { BeeType::Brave, L"Assets/bravebee.png" } },
		{ L"Bubble Bee", { BeeType::Bubble, L"Assets/bubblebee.png" } },
		{ L"Carpenter Bee", { BeeType::Carpenter, L"Assets/carpenterbee.png" } },
		{ L"Cobalt Bee", { BeeType::Cobalt, L"Assets/cobaltbee.png" } },
		{ L"Exhausted Bee", { BeeType::Exhausted, L"Assets/exhaustedbee.png" } },
		{ L"Festive Bee", { BeeType::Festive, L"Assets/festivebee.png" } },
		{ L"Frosty Bee", { BeeType::Frosty, L"Assets/frostybee.png" } },
		{ L"Honey Bee", { BeeType::Honey, L"Assets/honeybee.png" } }
	};
}

inline ManualBeeDefinition const* FindManualBee(std::wstring_view name)
{
	static auto bees = KnownManualBees();
	for (auto const& bee : bees)
	{
		if (bee.name == name)
		{
			return &bee;
		}
	}
	return nullptr;
}

inline ComboDefinition MakeCatalogCombo(
	std::wstring_view id,
	std::wstring_view name,
	std::wstring_view buff,
	std::wstring_view mutation,
	std::initializer_list<bool> giftedFlags)
{
	ComboDefinition combo{ name, L"beeswarm.live", false, {}, buff, {}, mutation, id };
	auto onlineLayout = FindOnlineComboLayout(name);
	if (onlineLayout != nullptr)
	{
		combo.layout = onlineLayout->slots;
		combo.bees.reserve(combo.layout.size());
		auto giftedIt = giftedFlags.begin();
		for (auto const& slot : combo.layout)
		{
			BeePlacement placement;
			placement.type = slot.type;
			placement.image = std::wstring(OnlineBeeImage(slot.type));
			if (giftedIt != giftedFlags.end())
			{
				placement.gifted = *giftedIt++;
			}
			if (!mutation.empty())
			{
				placement.mutation = std::wstring(mutation);
			}
			combo.bees.push_back(std::move(placement));
		}
	}
	return combo;
}

inline std::vector<ComboDefinition> KnownCombos()
{
	return {
		MakeCatalogCombo(L"HC301", L"Battle Momentum", L"Haste grants +2% Bee Attack Speed per stack", L"", { false, false, false }),
		MakeCatalogCombo(L"HC302", L"Jugglers", L"+1 Lob Bounce / Fetch lobs Buzz Bomb", L"", { false, false, false }),
		MakeCatalogCombo(L"HC303", L"Detonation Team", L"+1 Max Bomb Combo Stacks", L"", { false, false, false }),
		MakeCatalogCombo(L"HC304", L"Honey Fountain", L"Honey Marks lob Honey Gift when first activated", L"", { false, false, false }),
		MakeCatalogCombo(L"HC305", L"Colors Of The World Unite", L"Red and Blue Pulse each lob a Colorless Pulse / +25% Pulse Pollen / +25% Instant Pulse Conversion", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC306", L"Mythic Trio", L"+5% Mythic Bee Pollen", L"", { false, false, false }),
		MakeCatalogCombo(L"HC307", L"Snowball Fighters", L"+20% chance for Blue Bomb to lob Blue Bomb", L"", { false, false, false }),
		MakeCatalogCombo(L"HC308", L"Molotovers", L"+20% chance for Red Bomb to lob Red Bomb", L"", { false, false, false }),
		MakeCatalogCombo(L"HC309", L"Limit Breakers", L"+1 Max Color Boost Stacks", L"", { false, false, false }),
		MakeCatalogCombo(L"HC310", L"Locked In", L"+1 Max Focus Stacks", L"", { false, false, false }),
		MakeCatalogCombo(L"HC311", L"Flow State", L"+10% Focus Duration", L"Energy", { true, true, true }),
		MakeCatalogCombo(L"HC312", L"Cat Nap", L"+25% Tabby Bee Pollen / Tabby Love lobs 2 Inspires", L"", { true, true, true }),
		MakeCatalogCombo(L"HC313", L"Malice", L"+25% Unique Instant Bomb Conversion", L"", { false, false, false }),
		MakeCatalogCombo(L"HC314", L"Rare Squad", L"+20% Rare Bee Pollen", L"", { false, false, false, false, false }),
		MakeCatalogCombo(L"HC315", L"Epic Squad", L"+20% Epic Bee Pollen", L"", { false, false, false, false, false }),
		MakeCatalogCombo(L"HC316", L"Legendary Squad", L"+20% Legendary Bee Pollen", L"", { false, false, false, false, false }),
		MakeCatalogCombo(L"HC317", L"Basic Squad", L"+20% Basic Bee Pollen", L"", { false, false, false, false, false }),
		MakeCatalogCombo(L"HC318", L"Gummy Force", L"+5% Honey Per Goo / Bombs lob Globs", L"", { true, true, true, true }),
		MakeCatalogCombo(L"HC319", L"The Radicals", L"+1 Max Red Boost Stacks", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC320", L"The Non-Chalanters", L"+1 Max Blue Boost Stacks", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC321", L"Hot Potato", L"Fuzz Bombs lob Inferno", L"", { true, true, true, true }),
		MakeCatalogCombo(L"HC322", L"Ray Of Light", L"Beamstorm fully Pollinates hit flowers", L"", { false, true, false }),
		MakeCatalogCombo(L"HC323", L"The Observed", L"+10% Critical Power", L"", { false, false, false }),
		MakeCatalogCombo(L"HC324", L"The Defenders", L"+2 Rare Bee Attack", L"", { false, false, false }),
		MakeCatalogCombo(L"HC325", L"Peekaboo", L"Baby Love lobs Buzz Bomb", L"", { false, false, false }),
		MakeCatalogCombo(L"HC326", L"Traffic Jam", L"+1 Max Rage Stacks", L"", { false, false, false }),
		MakeCatalogCombo(L"HC327", L"Hot Air Balloon", L"Balloons over Flames lob 1 Buzz Bomb every 5 seconds / x1.2 Hive Balloon Convert Rate", L"", { true, true, false, true }),
		MakeCatalogCombo(L"HC328", L"The Infants", L"+10% Baby Love Duration", L"", { true, true, true }),
		MakeCatalogCombo(L"HC329", L"The Synthesizers", L"+20% Melody Duration", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC330", L"Triangle Trap", L"Enemies caught in a Triangulate are Impaled", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC331", L"Pyronado", L"Flames hit by Tornado lob Red Bombs", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC332", L"Explosively Cool", L"+10% chance for Blue Boost to lob Buzz Bomb", L"", { false, false, false }),
		MakeCatalogCombo(L"HC333", L"Call of The Pride", L"Scratch causes every Lion Bee to lob a Buzz Bomb+", L"", { false, false, false }),
		MakeCatalogCombo(L"HC334", L"Tis The Season", L"Festive Gift lobs Snowflakes (during Beesmas Only)", L"", { true, true, true, true }),
		MakeCatalogCombo(L"HC336", L"Wish Upon A Star", L"Melody has a 25% chance to spawn a Shooting Star", L"", { true, true, true }),
		MakeCatalogCombo(L"HC337", L"Timmy's Wish", L"Lion Bees have a 10% chance to spawn a Shooting Star when gathering", L"", { true, true, true }),
		MakeCatalogCombo(L"HC338", L"Wishful Wealth", L"Honey Gifts spawns a Shooting Star", L"", { true, true, true }),
		MakeCatalogCombo(L"HC339", L"Fervent Wish", L"+10% Dark Flame Pollen / Dark Flames have a 5% chance to summon a Shooting Star when spawned", L"Ability Rate", { true, true, true, true }),
		MakeCatalogCombo(L"HC340", L"Floating Wish", L"+10% Capacity / Hitting a Balloon with a Tidal Wave spawns a Shooting Star", L"Ability Rate", { true, true, true, true }),
		MakeCatalogCombo(L"HC341", L"Leader's Wish", L"x1.2 Tool Pollen / Every 40th Collector Swing spawns a Shooting Star", L"", { true, true, true, true, true }),
		MakeCatalogCombo(L"HC342", L"Chubby Cheeks", L"+25% Capacity", L"", { true, true, true }),
		MakeCatalogCombo(L"HC343", L"Mischief Maker", L"+1 Lob Bounce / Defeating an enemy on a field lobs a Red Bomb", L"", { false, false, false }),
		MakeCatalogCombo(L"HC344", L"Swift Scooper", L"+10% Collector Speed", L"", { false, false, false }),
		MakeCatalogCombo(L"HC345", L"Crater Conversion", L"+50% Unique Instant Buzz Bomb Conversion", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC346", L"Myth-O-Logy", L"x1.1 Capacity / Mythic Bees have a 5% chance to lob copies of their ability when spawning an Ability Token", L"", { false, false, false, false, false, false }),
		MakeCatalogCombo(L"HC347", L"Traitor", L"Bubbles have a 10% chance to lob Red Bomb", L"", { false, false, false }),
		MakeCatalogCombo(L"HC348", L"Cayennester", L"x1.1 Red Field Capacity", L"", { false, false, false }),
		MakeCatalogCombo(L"HC349", L"Tough Crowd", L"Focus has a 20% chance to lob Rage", L"", { false, false, false }),
		MakeCatalogCombo(L"HC350", L"Microboosters", L"+5% Pollen", L"", { false, false, false }),
		MakeCatalogCombo(L"HC351", L"Bumble Buddies", L"+10% Capacity", L"", { false, false, false }),
		MakeCatalogCombo(L"HC352", L"Sillies", L"+25% Capacity", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC353", L"TNT Time", L"+20% Bomb Pollen", L"", { false, false, false }),
		MakeCatalogCombo(L"HC354", L"Red Handed", L"+20% Red Field Capacity", L"", { false, false, false }),
		MakeCatalogCombo(L"HC355", L"Big Jug", L"+20% White Field Capacity", L"", { false, false, false }),
		MakeCatalogCombo(L"HC356", L"Flower Power", L"Blooms may summon a Shooting Star. Chance increases with Bloom level.", L"", { true, true, true, true, true }),
		MakeCatalogCombo(L"HC358", L"Teddy Toss", L"Bear Morph lobs Inspire", L"", { true, true, true, true }),
		MakeCatalogCombo(L"HC359", L"Furry Frenzy", L"+20% chance for Buzz Bomb to lob Buzz Bomb", L"", { false, false, false }),
		MakeCatalogCombo(L"HC360", L"Frisbee Team", L"+20% chance for Blue Boost to lob Buzz Bomb", L"", { false, false, false }),
		MakeCatalogCombo(L"HC361", L"Big Snowman", L"+20% Blue Field Capacity", L"", { false, false, false }),
		MakeCatalogCombo(L"HC362", L"Hateful Heart", L"+20% Red Field Capacity", L"", { false, false, false }),
		MakeCatalogCombo(L"HC363", L"Secret Assault", L"Ninja Bees have a 50% chance to lob Blue Bomb when gathering", L"", { false, false, false }),
		MakeCatalogCombo(L"HC364", L"Unbelievable Bloat", L"+20% Capacity", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC365", L"Sensei's Speed", L"+100% Brave Bee Attack Speed / +25% Brave Bee Movespeed / +2 Brave Bee Attack", L"", { false, false, false }),
		MakeCatalogCombo(L"HC366", L"Unexpected Surprise", L"+20% Capacity / Bombs have a 0.5% chance to lob Inspire", L"Critical Chance", { true, false, true }),
		MakeCatalogCombo(L"HC367", L"Inciner-Hate", L"+20% Unique Instant Conversion", L"", { false, false, false }),
		MakeCatalogCombo(L"HC368", L"Soda Sippers", L"+5% Refreshing Nectar", L"Convert Amount", { false, false, false }),
		MakeCatalogCombo(L"HC369", L"Pre-Workout", L"+5% Invigorating Nectar", L"Attack", { false, false, false }),
		MakeCatalogCombo(L"HC370", L"Meal Replacement", L"+5% Satisfying Nectar", L"Convert Amount", { false, false, false }),
		MakeCatalogCombo(L"HC371", L"Brilliant Blend", L"+5% Motivating Nectar", L"Ability Rate", { false, false, false }),
		MakeCatalogCombo(L"HC372", L"Sleepy-Time Tea", L"+5% Comforting Nectar", L"Convert Amount", { false, false, false }),
		MakeCatalogCombo(L"HC373", L"Nectar Of The Gods", L"+5% Nectar", L"Convert Amount", { true, true, true }),
		MakeCatalogCombo(L"HC374", L"King Of Fighters", L"+1 Bee Attack", L"Attack", { true, true, true }),
		MakeCatalogCombo(L"HC375", L"Red Team Go!", L"+15% Red Pollen", L"", { false, false, false }),
		MakeCatalogCombo(L"HC376", L"Blue Team Go!", L"+15% Blue Pollen", L"", { false, false, false }),
		MakeCatalogCombo(L"HC377", L"The Undyed", L"+10% White Pollen", L"", { false, false, false }),
		MakeCatalogCombo(L"HC378", L"The Handsome", L"Honey Gift has a 75% chance to lob Honey Gift", L"", { false, false, false }),
		MakeCatalogCombo(L"HC379", L"Red Riches", L"+10% Red Pollen / +10% Honey From Tokens / Honey Gift lobs Red Boost", L"Convert Amount", { false, false, false }),
		MakeCatalogCombo(L"HC380", L"Crystal Snowballs", L"+10% Convert Rate / +10% Blue Pollen / Honey Gift lobs Blue Bomb+", L"Convert Amount", { false, false, false }),
		MakeCatalogCombo(L"HC381", L"Winds Of Wealth", L"Honey Gift lobs White Boost", L"", { true, true, true }),
		MakeCatalogCombo(L"HC382", L"Hot Shot", L"+5% Critical Power / +15% Unique Instant Red Conversion", L"", { false, false, false }),
		MakeCatalogCombo(L"HC383", L"Stuck In Our Ways", L"Pollen Marks lob Buzz Bomb+ when first activated", L"", { false, false, false }),
		MakeCatalogCombo(L"HC384", L"Popular Pupil", L"+20% Instant Blue Bomb Conversion", L"", { false, false, false }),
		MakeCatalogCombo(L"HC385", L"My Mixtape", L"Melody has a 5% chance to lob Inferno", L"", { false, false, false }),
		MakeCatalogCombo(L"HC386", L"Chain Of Stars", L"Inspire has a 25% chance to spawn a Shooting Star", L"", { true, true, true, true }),
		MakeCatalogCombo(L"HC387", L"Happy Cat", L"Scratch Pollinates flowers / Scratch lobs Inspire", L"", { true, true, true }),
		MakeCatalogCombo(L"HC388", L"Emboldening Song", L"Melody grants +25% Capacity", L"", { false, false, false }),
		MakeCatalogCombo(L"HC389", L"Normies", L"+10% Pollen / +10% Capacity", L"", { false, false, false, false, false }),
		MakeCatalogCombo(L"HC390", L"Forest Fire", L"Bear Morphs grant +25% Unique Instant Conversion / Bear Morph grants +25% Flame Pollen", L"", { false, false, false }),
		MakeCatalogCombo(L"HC391", L"Hyper Pop", L"+20% Bubble Pollen / Melody spawns 2 Bubbles on the field", L"Energy", { true, true, true }),
		MakeCatalogCombo(L"HC392", L"Melting Malice", L"+20% Unique Instant Conversion", L"", { true, true, true }),
		MakeCatalogCombo(L"HC393", L"Red Buds", L"Blooms lob Red Boost", L"", { false, false, false }),
		MakeCatalogCombo(L"HC394", L"Blue Buds", L"Blooms lob Blue Bomb+", L"", { false, false, false }),
		MakeCatalogCombo(L"HC395", L"Buzz Buds", L"Blooms lob Buzz Bomb+", L"", { false, false, false }),
		MakeCatalogCombo(L"HC396", L"Sip Of Life", L"+5% Honey Per Goo / Bees have a 10% chance to lob Inspire when sipping from Planters", L"Gather Amount", { true, true, true }),
		MakeCatalogCombo(L"HC397", L"The Three Kings", L"+10% Pollen / +10% Capacity", L"", { false, false, false }),
		MakeCatalogCombo(L"HC398", L"Safari", L"+10% Pollen", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC399", L"Little Legion", L"+1 Bee Attack", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC400", L"Epic Winners", L"Epic Bees have a 5% chance to lob Inspire when gathering", L"", { true, true, true, true, true }),
		MakeCatalogCombo(L"HC401", L"Prairie Dogs", L"Fetch lobs Focus", L"", { false, false, false }),
		MakeCatalogCombo(L"HC402", L"Tri-Top Triad", L"Triangulates spawn a Shooting Star for every Red or Blue Boost they collect", L"", { true, true, true }),
		MakeCatalogCombo(L"HC403", L"Courage", L"+4 Brave Bee Attack", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC404", L"Lucky Stars", L"+10% Loot Luck", L"", { true, true, true, true }),
		MakeCatalogCombo(L"HC405", L"Rock Star", L"Melody grants +25% Super-Crit Power / Melody has a 50% chance to spawn a Shooting Star", L"Critical Chance", { true, true, true, true, true }),
		MakeCatalogCombo(L"HC406", L"Baby Hate", L"Baby Love grants +25% Unique Instant Conversion", L"Convert Amount", { false, false, false }),
		MakeCatalogCombo(L"HC407", L"Melting Point", L"+20% Unique Instant Conversion", L"Convert Amount", { false, false, false }),
		MakeCatalogCombo(L"HC408", L"Evapor-Hate", L"Blue Boost grants +5% Unique Instant Conversion per Stack", L"", { false, false, false }),
		MakeCatalogCombo(L"HC409", L"Fusion Bomb", L"+20% Unique Instant Bomb Conversion / +20% Bomb Pollen", L"", { false, false, false }),
		MakeCatalogCombo(L"HC410", L"Lickity Split", L"+25% Unique Instant Bomb Conversion / Frogs lob Buzz Bomb+ when they lick a Balloon", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC411", L"Demo Derby", L"Haste lobs Buzz Bomb", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC412", L"Distraction", L"Focus lobs Buzz Bomb", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC413", L"Brave Bomber", L"Brave Bee lobs Buzz Bomb+ when Gathering", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC414", L"Buzzble Buddies", L"Bubbles have a 5% chance to lob Buzz Bomb+", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC415", L"Red Faction", L"+1 Max Red Boost Stacks", L"", { true, true, true }),
		MakeCatalogCombo(L"HC416", L"Static Fur", L"+25% Bee Gather Pollen / +25% Instant Bee Gather Conversion", L"Gather Amount", { false, false, false }),
		MakeCatalogCombo(L"HC417", L"Quick Converters", L"x1.1 Convert Rate", L"Convert Amount", { false, false, false }),
		MakeCatalogCombo(L"HC418", L"Bloat Buddies", L"+20% Capacity", L"", { false, false, false }),
		MakeCatalogCombo(L"HC419", L"Viscous Bee", L"+1 Blue Bee Attack / Honey Mark lobs Blue Bomb+", L"Attack", { false, false, false }),
		MakeCatalogCombo(L"HC420", L"Money Mark", L"Pollen Marks lob Honey Gift when first activated", L"", { false, false, false }),
		MakeCatalogCombo(L"HC421", L"Detonation Marks", L"Marks lob Buzz Bomb when first activated", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC422", L"The Diligent", L"+50% Unique Instant Bee Gather Conversion", L"Gather Amount", { false, false, false }),
		MakeCatalogCombo(L"HC423", L"Getting Revenge", L"+15% White Pollen / +15% Red Pollen / +5% Unique Instant Conversion / -30% Blue Pollen", L"", { false, false, false }),
		MakeCatalogCombo(L"HC424", L"Chain Of Command", L"Token Links lob Buzz Bomb", L"", { true, true, true }),
		MakeCatalogCombo(L"HC425", L"Anger Unmanagement", L"Rage grants +10% Critical Power per stack", L"Attack", { false, false, false }),
		MakeCatalogCombo(L"HC426", L"The Furious", L"Rage grants +1% Super Crit Chance per stack", L"Critical Chance", { true, true, true }),
		MakeCatalogCombo(L"HC427", L"Candlestack", L"Bomb Combo grants +10% Flame Pollen per stack", L"", { false, false, false }),
		MakeCatalogCombo(L"HC428", L"Better Off Alone", L"+5% Pollen / +5% Red Pollen / +5% White Pollen / +5% Blue Pollen / +5% Capacity / +5% Convert Rate / +5% Convert Rate At Hive / +5% Honey At Hive / +5% Honey From Tokens / +5% Unique Instant Conversion", L"", { true, true, true }),
		MakeCatalogCombo(L"HC429", L"Imploders", L"+10% Bomb Pollen / +10% Bubble Pollen", L"", { false, false, false }),
		MakeCatalogCombo(L"HC430", L"Tri-Toss", L"+10% White Pollen / Buzz Bombs collected with Triangulate lob Buzz Bomb+", L"", { false, false, false }),
		MakeCatalogCombo(L"HC431", L"Goo Unit", L"+5% Honey Per Goo / +5% Honey From Tokens", L"", { false, false, false }),
		MakeCatalogCombo(L"HC432", L"Bounce Brigade", L"+2 Lob Bounces / +20% Lob Pollen", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC433", L"Boundary Bouncers", L"+1 Lob Field Boundary Bounce / +20% Lob Pollen", L"", { false, false, false }),
		MakeCatalogCombo(L"HC434", L"The Pluckers", L"+10% Bubble Pollen / Catching a Bloom Petal spawns a Bubble on the field", L"", { true, false, false, true }),
		MakeCatalogCombo(L"HC435", L"Super Rangers", L"Photon Bee learns Colorless Pulse / Colorless Pulse lobs Red and Blue Pulse / +25% Instant Pulse Conversion", L"", { true, true, true }),
		MakeCatalogCombo(L"HC436", L"Big Brothers", L"+10% Pollen / +10% Bee Attack", L"", { true, true, true }),
		MakeCatalogCombo(L"HC437", L"Feel The Force", L"+25% Bomb Pollen / +25% Unique Instant Bomb Conversion", L"Gather Amount", { false, false, false }),
		MakeCatalogCombo(L"HC438", L"The Kindlers", L"Catching a Bloom Petal has a 50% chance to spawn a Flame on the field", L"Gather Amount", { true, true, true }),
		MakeCatalogCombo(L"HC439", L"Rest Azured", L"+10% Blue Pollen / +10% Blue Bomb Pollen / +10% Bee Energy", L"Gather Amount", { false, false, false }),
		MakeCatalogCombo(L"HC440", L"Spelunky Pup", L"Puppy Love lobs Treats", L"", { false, false, false }),
		MakeCatalogCombo(L"HC441", L"Petals in the Wind", L"Blooms have a 5%-75% chance to lob White Boost. Chance increases with Bloom Level.", L"", { true, true, true }),
		MakeCatalogCombo(L"HC442", L"Natural Disaster", L"Tornado lobs Buzz Bombs+", L"", { false, false, false }),
		MakeCatalogCombo(L"HC443", L"Brilliant Bombs", L"+10% Blue Pollen / +10% Bomb Pollen / Honey Gift lobs Buzz Bomb+", L"", { true, true, true }),
		MakeCatalogCombo(L"HC444", L"Flames of Fury", L"+10% Flame Pollen / Inferno lobs Rage / Rage grants +10% Flame Pollen per stack", L"Critical Chance", { true, true, true }),
		MakeCatalogCombo(L"HC445", L"Bet It All On Boosts", L"+3 Max Color Boost Stacks / x0.5 Color Boost duration", L"Ability Rate", { true, true, true, true }),
		MakeCatalogCombo(L"HC446", L"Fleeting Focus", L"+2 Max Focus Stacks / x0.5 Focus Duration", L"Ability Rate", { false, false, false }),
		MakeCatalogCombo(L"HC447", L"The Sprinters", L"+2 Max Haste Stacks / x0.5 Haste Duration", L"Ability Rate", { false, false, false }),
		MakeCatalogCombo(L"HC448", L"Tenuous Collaboration", L"Color Boosts grant +1% Pollen per stack / x0.75 Color Boost Duration", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC449", L"Boosted Bombs", L"+10% Bomb Pollen / Buzz Bombs have a 25-75% chance to lob Red or Blue Boost at random. Chance scales with bee lvl.", L"Ability Rate", { false, false, false }),
		MakeCatalogCombo(L"HC450", L"Balloon Barrage", L"+10% Bomb Pollen / +10% Lob Pollen / Hitting a Balloon with a Tidal Wave always lobs a Buzz Bomb+", L"Gather Amount", { false, false, false }),
		MakeCatalogCombo(L"HC451", L"Epic Jugglers", L"+10% Lob Pollen / +10% Unique Lob Instant Conversion / +100% Epic Bee Ability Rate / Epic Bees lob Abilities instead of making Ability Tokens", L"Ability Rate", { false, false, false, false }),
		MakeCatalogCombo(L"HC452", L"Gotta Go Fast", L"+1% Bee Movespeed / +5% Bee Attack Speed", L"Movespeed", { false, false, false }),
		MakeCatalogCombo(L"HC453", L"Blitzkrieg Pop", L"Haste lobs Buzz Bomb / Haste spawns a Bubble on the Field", L"Movespeed", { false, false, false, false, false }),
		MakeCatalogCombo(L"HC454", L"Fast Fetchers", L"+50% Lob Pollen / +25% Lob Speed", L"Movespeed", { false, false, false }),
		MakeCatalogCombo(L"HC455", L"Tiny Dancers", L"+50% Lob Pollen / -40% Lob Size", L"Gather Amount", { false, false, false }),
		MakeCatalogCombo(L"HC456", L"Rascal Traps", L"+1 Lob Field Boundary Bounce / +10% Red Bomb Pollen / Blooms lob Red Bomb", L"", { false, false, false }),
		MakeCatalogCombo(L"HC457", L"Bluems", L"Blooms lob Blue Boost", L"", { false, false, false }),
		MakeCatalogCombo(L"HC458", L"Honey Buds", L"+10% Honey From Tokens / Blooms lob Honey Gift", L"", { false, false, false }),
		MakeCatalogCombo(L"HC459", L"Duping Dippers", L"Bees lob one of their abilities when sipping from a Planter", L"Ability Rate", { false, false, false }),
		MakeCatalogCombo(L"HC460", L"Cosmic Coconuts", L"Catching a Coconut has a 50% chance to spawn a Shooting Star", L"", { true, true, true }),
		MakeCatalogCombo(L"HC461", L"Lobbing Links", L"Token Link lobs Buzz Bomb", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC462", L"Blunter Gatherers", L"+10% Blue Pollen / +10% Bee Gather Pollen / +5% Blue Bee Attack", L"Gather Amount", { false, false, false }),
		MakeCatalogCombo(L"HC463", L"Hive Hustle", L"x1.2 Convert Rate at Hive", L"Convert Amount", { false, false, false }),
		MakeCatalogCombo(L"HC464", L"Loose Tooth", L"+1 Lion Bee Attack / Lion Bee has a tiny chance to lob a Stinger when attacking (increases with bee lvl)", L"Critical Chance", { false, false, false }),
		MakeCatalogCombo(L"HC465", L"Extra Oomphers", L"+25% Bomb Pollen", L"", { true, true, true }),
		MakeCatalogCombo(L"HC466", L"Liquid Gold", L"+1 Lob Field Boundary Bounce / Golden Bubbles lob Honey Gift", L"", { true, true, true }),
		MakeCatalogCombo(L"HC467", L"Leafy Landmines", L"Leaves lob Buzz Bomb+", L"", { false, false, false }),
		MakeCatalogCombo(L"HC468", L"Blue Barrage", L"+10% Bomb Pollen / +10% Blue Bomb Pollen / Balloons lobs Blue Bomb when hit by a Lob", L"Gather Amount", { false, false, false }),
		MakeCatalogCombo(L"HC469", L"Instant Gratification", L"+10% White Pollen / +10% Unique Instant Conversion / +10% Honey From Instant Conversion", L"Instant Conversion", { true, true, true, true }),
		MakeCatalogCombo(L"HC470", L"Pentamarks", L"+5% Mark Ability Pollen / Catching 5 or more Marks in a Triangulate spawns a Shooting Star", L"Gather Amount", { true, true, true, true, true }),
		MakeCatalogCombo(L"HC471", L"Frog's Farewell", L"+10% Bubble Pollen / +10% Bomb Pollen / Frogs lob Blue Bomb+ when they despawn / Gifted Frogs have a 5% chance to lob Inspire when they despawn", L"Gather Amount", { false, false, false, false }),
		MakeCatalogCombo(L"HC472", L"Greyscale", L"+10% White Pollen / +10% White Field Capacity / +10% Bomb Pollen", L"", { false, false, false }),
		MakeCatalogCombo(L"HC473", L"Bullies", L"x1.2 Bomb Pollen / +10% Unique Instant Conversion / +10% Bee Attack / -25% Baby Love Duration", L"Attack", { false, false, false }),
		MakeCatalogCombo(L"HC474", L"Yellow Magic Orchestra", L"Melody grants +25% Honey From Tokens / Melody has a 25% chance to lob Honey Gift", L"", { false, false, false }),
		MakeCatalogCombo(L"HC475", L"Walk On The Wild Side", L"x1.2 Capacity / Haste grants x1.05 Pollen per Stack / x0.5 Haste Duration", L"", { true, true, true, true, true }),
		MakeCatalogCombo(L"HC476", L"Forever Young", L"Gifted Basic Bees with Ability Rate Mutations lob Inspire when gathering / x0.75 Pollen / x0.75 Inspire Duration / x0.75 Lob Size", L"Ability Rate", { true, true, true, true, true }),
		MakeCatalogCombo(L"HC477", L"Boom, Boom, Boom, Boom!!", L"+10% Bomb Pollen / +10% Unique Instant Bomb Conversion / Bombs lob small copies of themselves", L"", { true, false, true, true }),
		MakeCatalogCombo(L"HC478", L"Puddle Buddies", L"+10% Blue Field Capacity / +10% Blue Pollen", L"", { false, false, false, false }),
		MakeCatalogCombo(L"HC479", L"Knock On Wood", L"+10% Bomb Pollen / Catching a Coconut lobs a Buzz Bomb+", L"", { false, false, false }),
		MakeCatalogCombo(L"HC480", L"Furry Friends", L"+10% Event Bee Pollen / +10% Capacity", L"", { false, false, false }),
		MakeCatalogCombo(L"HC481", L"Wish Upon a Mark", L"+10% White Pollen / Standing in a Mark for 5 seconds spawns a Shooting Star", L"", { true, true, true, true }),
		MakeCatalogCombo(L"HC482", L"Sprout Slayers", L"+10% Bee Gather Pollen / x2 Damage to Sprouts", L"Gather Amount", { false, false, false }),
		MakeCatalogCombo(L"HC483", L"I Want My Honey And I Want It Now", L"+10% Honey From Tokens / x1.2 Convert Rate", L"Convert Amount", { true, true, true, true }),
		MakeCatalogCombo(L"HC484", L"Fighter Jet", L"+10% White Pollen / +10% White Field Capacity / +10% Unique Instant Conversion / Triangulates lob Buzz Bomb+", L"Movespeed", { true, true, true, true, true }),
		MakeCatalogCombo(L"HC485", L"Trampoline", L"+1 Lob Field Boundary Bounce / +10% Triangulate Pollen / Lobs bounce off of Triangulates", L"", { false, false, false }),
		MakeCatalogCombo(L"HC486", L"True Blue", L"+10% Blue Pollen / +10% Blue Bomb Pollen / +10% Blue Field Capacity", L"", { false, false, false, false, false, false }),
		MakeCatalogCombo(L"HC487", L"Bubblegum Grenades", L"+5% Honey Per Goo / Bubbles popped over Goo are empowered. They consume the Goo to collect more pollen, lob a Buzz Bomb+, and deal damage to nearby enemies.", L"", { false, true, false, false }),
		MakeCatalogCombo(L"HC488", L"Degunkulation", L"+10% White Pollen / Triangulates consume Goo to gain between x1.1-x2 Pollen", L"Ability Rate", { true, true, true }),
		MakeCatalogCombo(L"HC489", L"On The Mark", L"Hitting a Mark with a Petal Shuriken, Gummyball, or Tidal Wave lobs Buzz Bomb", L"", { true, true, true }),
		MakeCatalogCombo(L"HC490", L"The Accelerators", L"Color Boosts grant an additional 10% Pollen of their color per stack / x0.5 Color Boost Duration", L"", { true, true, true }),
		MakeCatalogCombo(L"HC491", L"Fleeting Tune", L"Melody grants an additional +50% Critical Power / x0.5 Melody Duration", L"", { false, false, false }),
		MakeCatalogCombo(L"HC492", L"The Overclockers", L"x2 Duped Ability Pollen / +50% Unique Instant Duped Ability Conversion / x0.5 Duped Ability Token Duration", L"", { true, true, true }),
		MakeCatalogCombo(L"HC493", L"Aphid Hunters", L"+5% Bee Attack / x2 Damage to Aphids / Aphids drop a Stinger", L"", { false, false, false }),
		MakeCatalogCombo(L"HC494", L"White Out", L"+20% Unique Instant Triangulate Conversion / +20% Unique Instant Bomb Conversion / Catching a lobbed Bomb has a 5% chance to lob White Boost", L"Instant Conversion", { false, false, false }),
		MakeCatalogCombo(L"HC495", L"Out Of Reach", L"+25% Lob Pollen / Token Link no longer collects Tokens / Token Link lobs Buzz Bomb+ twice", L"", { true, true, true }),
		MakeCatalogCombo(L"HC496", L"Fertile Fields", L"+1 Max Field Boost Stacks", L"Gather Amount", { false, false, false, false }),
		MakeCatalogCombo(L"HC497", L"Double Time", L"All Ability Tokens have a 10% chance to lob copies of themselves / x0.5 Ability Token Lifespan", L"", { true, true, true }),
		MakeCatalogCombo(L"HC498", L"Reaction Time", L"x1.25 Capacity / x0.5 Ability Token Lifespan", L"", { true, true, true, true }),
		MakeCatalogCombo(L"HC499", L"Shuriken Shards", L"Popping a Bubble with a Petal Shuriken or Tidal Wave lobs a Blue Bomb", L"", { true, true, true }),
		MakeCatalogCombo(L"HC500", L"The Main Event", L"x1.05 Event Bee Pollen / x1.05 Bee Gather Pollen / x1.05 Capacity / x1.05 Convert Rate", L"", { false, false, false, false, false, false }),
		MakeCatalogCombo(L"HC501", L"Bleached Boosters", L"x1.05 White Pollen / x1.05 Bomb Pollen / x1.05 Coconut Field Pollen", L"", { true, true, true, true, true }),
		MakeCatalogCombo(L"HC502", L"Culling Polygons", L"+20% Triangulate Pollen / Every Flame or Bubble caught in a Triangulate is consumed to lob a Buzz Bomb+", L"Energy", { false, false, false }),
		MakeCatalogCombo(L"HC503", L"Lobflation", L"+10% Capacity / +25% Lob Size", L"", { false, false, false }),
		MakeCatalogCombo(L"HC504", L"Cool Catchers", L"+1 Lob Bounce / +10% Lob Size / -10% Lob Speed", L"", { false, false, false }),
		MakeCatalogCombo(L"HC505", L"Dazzling Drain", L"x1.05 Convert Rate / Diamond Drain lobs 3 Blue Bomb+ / Diamond Drain lobs 3 Buzz Bomb+ / Diamond Drain lobs 3 Inspires", L"", { true, true, true, true }),
		MakeCatalogCombo(L"HC506", L"Fleeting Marks", L"+2 Max Pollen Mark Stacks / +2 Max Honey Mark Stacks / x0.75 Pollen Mark Duration / x0.75 Honey Mark Duration", L"Movespeed", { true, true, true, true })
	};
}

inline ComboDefinition const* FindCombo(std::wstring_view name)
{
	static auto combos = KnownCombos();
	for (auto const& combo : combos)
	{
		if (combo.name == name)
		{
			return &combo;
		}
	}
	return nullptr;
}
