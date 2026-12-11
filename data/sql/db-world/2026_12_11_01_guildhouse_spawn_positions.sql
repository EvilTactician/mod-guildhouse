-- Guild house layout for this fork: positions for NPCs, portals and objects bought from now on.
-- Spawns that already exist keep their own saved positions.

UPDATE `guild_house_spawns` SET `posX`=16244.6, `posY`=16302.2, `posZ`=20.8677, `orientation`=2.37388 WHERE `entry`=500032; -- Innkeeper
UPDATE `guild_house_spawns` SET `posX`=16233.5, `posY`=16308.7, `posZ`=29.2623, `orientation`=2.99977 WHERE `entry`=19052; -- Alchemy Trainer
UPDATE `guild_house_spawns` SET `posX`=16237.1, `posY`=16291.9, `posZ`=22.9301, `orientation`=1.44666 WHERE `entry`=9858; -- Neutral Auctioneer
UPDATE `guild_house_spawns` SET `posX`=16243.3, `posY`=16291.4, `posZ`=22.9304, `orientation`=1.47415 WHERE `entry`=9856; -- Horde Auctioneer
UPDATE `guild_house_spawns` SET `posX`=16240.2, `posY`=16291.9, `posZ`=22.93, `orientation`=1.40346 WHERE `entry`=30605; -- Banker
UPDATE `guild_house_spawns` SET `posX`=16223.8, `posY`=16293.5, `posZ`=20.8515, `orientation`=6.15465 WHERE `entry`=19187; -- Leatherworking Trainer
UPDATE `guild_house_spawns` SET `posX`=16233.2, `posY`=16315.8, `posZ`=20.8449, `orientation`=4.63565 WHERE `entry`=29636; -- Reagent Vendor
UPDATE `guild_house_spawns` SET `posX`=16251.7, `posY`=16300.4, `posZ`=13.1759, `orientation`=3.78169 WHERE `entry`=2836; -- Blacksmithing Trainer
UPDATE `guild_house_spawns` SET `posX`=16250.6, `posY`=16293.1, `posZ`=13.1759, `orientation`=1.84567 WHERE `entry`=8736; -- Engineering Trainer
UPDATE `guild_house_spawns` SET `posX`=16223.4, `posY`=16295.7, `posZ`=20.8506, `orientation`=6.1429 WHERE `entry`=2627; -- Tailoring Trainer
UPDATE `guild_house_spawns` SET `posX`=16229.4, `posY`=16280.1, `posZ`=13.1752, `orientation`=2.8128 WHERE `entry`=19180; -- Skinning Trainer
UPDATE `guild_house_spawns` SET `posX`=16241, `posY`=16291.8, `posZ`=13.1759, `orientation`=1.92027 WHERE `entry`=8128; -- Mining Trainer
UPDATE `guild_house_spawns` SET `posX`=16233.7, `posY`=16311.4, `posZ`=29.2615, `orientation`=2.9817 WHERE `entry`=18751; -- Jewelcrafting Trainer (Horde)
UPDATE `guild_house_spawns` SET `posX`=16233, `posY`=16303.8, `posZ`=29.2612, `orientation`=2.88591 WHERE `entry`=18753; -- Enchanting Trainer (Horde)
UPDATE `guild_house_spawns` SET `posX`=16233.2, `posY`=16306.2, `posZ`=29.2612, `orientation`=3.07048 WHERE `entry`=30722; -- Inscription Trainer (Horde)
UPDATE `guild_house_spawns` SET `posX`=16255.6, `posY`=16307.5, `posZ`=20.8448, `orientation`=3.31 WHERE `entry`=19184; -- First Aid Trainer
UPDATE `guild_house_spawns` SET `posX`=16207, `posY`=16212.7, `posZ`=1.0194, `orientation`=1.27107 WHERE `entry`=2834; -- Fishing Trainer
UPDATE `guild_house_spawns` SET `posX`=16248.7, `posY`=16304.8, `posZ`=20.8959, `orientation`=2.66431 WHERE `entry`=19185; -- Cooking Trainer
UPDATE `guild_house_spawns` SET `posX`=16227.3, `posY`=16314.4, `posZ`=29.2616, `orientation`=3.02881 WHERE `entry`=500004; -- Portal: Orgrimmar
UPDATE `guild_house_spawns` SET `posX`=16226.6, `posY`=16309.3, `posZ`=29.2616, `orientation`=3.02881 WHERE `entry`=500007; -- Portal: Undercity
UPDATE `guild_house_spawns` SET `posX`=16226.1, `posY`=16304.8, `posZ`=29.2616, `orientation`=3.02881 WHERE `entry`=500005; -- Portal: Silvermoon
UPDATE `guild_house_spawns` SET `posX`=16225.6, `posY`=16299.8, `posZ`=29.2616, `orientation`=3.02881 WHERE `entry`=500006; -- Portal: Thunder Bluff
UPDATE `guild_house_spawns` SET `posX`=16230, `posY`=16287.1, `posZ`=31.4317, `orientation`=5.6724 WHERE `entry`=500008; -- Portal: Shattrath
UPDATE `guild_house_spawns` SET `posX`=16225.4, `posY`=16288.1, `posZ`=31.476, `orientation`=5.4996 WHERE `entry`=500009; -- Portal: Dalaran

-- Alliance items share the spot of their Horde counterpart
UPDATE `guild_house_spawns` SET `posX`=16243.3, `posY`=16291.4, `posZ`=22.9304, `orientation`=1.47415 WHERE `entry`=8719; -- Alliance Auctioneer
UPDATE `guild_house_spawns` SET `posX`=16233.7, `posY`=16311.4, `posZ`=29.2615, `orientation`=2.9817 WHERE `entry`=18774; -- Jewelcrafting Trainer (Alliance)
UPDATE `guild_house_spawns` SET `posX`=16233, `posY`=16303.8, `posZ`=29.2612, `orientation`=2.88591 WHERE `entry`=18773; -- Enchanting Trainer (Alliance)
UPDATE `guild_house_spawns` SET `posX`=16233.2, `posY`=16306.2, `posZ`=29.2612, `orientation`=3.07048 WHERE `entry`=30721; -- Inscription Trainer (Alliance)
UPDATE `guild_house_spawns` SET `posX`=16227.3, `posY`=16314.4, `posZ`=29.2616, `orientation`=3.02881 WHERE `entry`=500000; -- Portal: Stormwind
UPDATE `guild_house_spawns` SET `posX`=16226.6, `posY`=16309.3, `posZ`=29.2616, `orientation`=3.02881 WHERE `entry`=500003; -- Portal: Ironforge
UPDATE `guild_house_spawns` SET `posX`=16226.1, `posY`=16304.8, `posZ`=29.2616, `orientation`=3.02881 WHERE `entry`=500002; -- Portal: Exodar
UPDATE `guild_house_spawns` SET `posX`=16225.6, `posY`=16299.8, `posZ`=29.2616, `orientation`=3.02881 WHERE `entry`=500001; -- Portal: Darnassus
