-- Profession trainers become the Dalaran Grand Master trainers (the old ones stopped at Expert,
-- Artisan or Master), and the Food & Drink and Ammo vendors become ones that sell for every level.
-- mod-individual-progression's ProfessionTierCap still limits the ranks a trainer offers.

-- Position list: the new NPC takes the old one's spot. Enchanting, Jewelcrafting and Inscription
-- had a trainer per faction; the Horde spot is kept and the Alliance row is dropped.
DELETE FROM `guild_house_spawns` WHERE `entry` = 18773; -- Enchanting (Alliance)
DELETE FROM `guild_house_spawns` WHERE `entry` = 18774; -- Jewelcrafting (Alliance)
DELETE FROM `guild_house_spawns` WHERE `entry` = 30721; -- Inscription (Alliance)
UPDATE `guild_house_spawns` SET `entry` = 28703, `comment` = 'Alchemy' WHERE `entry` = 19052;
UPDATE `guild_house_spawns` SET `entry` = 28694, `comment` = 'Blacksmithing' WHERE `entry` = 2836;
UPDATE `guild_house_spawns` SET `entry` = 28697, `comment` = 'Engineering' WHERE `entry` = 8736;
UPDATE `guild_house_spawns` SET `entry` = 28699, `comment` = 'Tailoring' WHERE `entry` = 2627;
UPDATE `guild_house_spawns` SET `entry` = 28700, `comment` = 'Leatherworking' WHERE `entry` = 19187;
UPDATE `guild_house_spawns` SET `entry` = 28696, `comment` = 'Skinning' WHERE `entry` = 19180;
UPDATE `guild_house_spawns` SET `entry` = 28698, `comment` = 'Mining' WHERE `entry` = 8128;
UPDATE `guild_house_spawns` SET `entry` = 28704, `comment` = 'Herbalism' WHERE `entry` = 908;
UPDATE `guild_house_spawns` SET `entry` = 28693, `comment` = 'Enchanting' WHERE `entry` = 18753;
UPDATE `guild_house_spawns` SET `entry` = 28701, `comment` = 'Jewelcrafting' WHERE `entry` = 18751;
UPDATE `guild_house_spawns` SET `entry` = 28702, `comment` = 'Inscription' WHERE `entry` = 30722;
UPDATE `guild_house_spawns` SET `entry` = 28706, `comment` = 'First Aid' WHERE `entry` = 19184;
UPDATE `guild_house_spawns` SET `entry` = 28742, `comment` = 'Fishing' WHERE `entry` = 2834;
UPDATE `guild_house_spawns` SET `entry` = 28705, `comment` = 'Cooking' WHERE `entry` = 19185;
UPDATE `guild_house_spawns` SET `entry` = 32631, `comment` = 'Food & Drink' WHERE `entry` = 19572;
UPDATE `guild_house_spawns` SET `entry` = 5134, `comment` = 'Ammo & Repair' WHERE `entry` = 29493;

-- NPCs already bought in a guild house are swapped in place, keeping their position.
UPDATE `creature` SET `id` = 28703 WHERE `id` = 19052 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Alchemy
UPDATE `creature` SET `id` = 28694 WHERE `id` = 2836 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Blacksmithing
UPDATE `creature` SET `id` = 28697 WHERE `id` = 8736 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Engineering
UPDATE `creature` SET `id` = 28699 WHERE `id` = 2627 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Tailoring
UPDATE `creature` SET `id` = 28700 WHERE `id` = 19187 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Leatherworking
UPDATE `creature` SET `id` = 28696 WHERE `id` = 19180 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Skinning
UPDATE `creature` SET `id` = 28698 WHERE `id` = 8128 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Mining
UPDATE `creature` SET `id` = 28704 WHERE `id` = 908 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Herbalism
UPDATE `creature` SET `id` = 28693 WHERE `id` = 18753 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Enchanting
UPDATE `creature` SET `id` = 28701 WHERE `id` = 18751 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Jewelcrafting
UPDATE `creature` SET `id` = 28702 WHERE `id` = 30722 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Inscription
UPDATE `creature` SET `id` = 28706 WHERE `id` = 19184 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- First Aid
UPDATE `creature` SET `id` = 28742 WHERE `id` = 2834 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Fishing
UPDATE `creature` SET `id` = 28705 WHERE `id` = 19185 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Cooking
UPDATE `creature` SET `id` = 32631 WHERE `id` = 19572 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Food & Drink
UPDATE `creature` SET `id` = 5134 WHERE `id` = 29493 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Ammo & Repair
UPDATE `creature` SET `id` = 28693 WHERE `id` = 18773 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Enchanting
UPDATE `creature` SET `id` = 28701 WHERE `id` = 18774 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Jewelcrafting
UPDATE `creature` SET `id` = 28702 WHERE `id` = 30721 AND `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000; -- Inscription
