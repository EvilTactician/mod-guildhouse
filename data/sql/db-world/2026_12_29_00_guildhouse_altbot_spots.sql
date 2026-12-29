-- Spots in the guild house (GM Island) where players can park their altbots with .gh park (needs mod-playerbots)
CREATE TABLE IF NOT EXISTS `guild_house_altbot_spots` (
  `id` INT UNSIGNED NOT NULL,
  `name` VARCHAR(40) NOT NULL,
  `positionX` FLOAT NOT NULL,
  `positionY` FLOAT NOT NULL,
  `positionZ` FLOAT NOT NULL,
  `orientation` FLOAT NOT NULL,
  PRIMARY KEY (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

DELETE FROM `guild_house_altbot_spots` WHERE `id` BETWEEN 1 AND 13;
INSERT INTO `guild_house_altbot_spots` (`id`, `name`, `positionX`, `positionY`, `positionZ`, `orientation`) VALUES
(1, 'Forge', 16254.131, 16296.991, 13.175729, 3.136941),
(2, 'Barber', 16254.978, 16301.871, 20.844398, 2.869891),
(3, 'Corner', 16254.79, 16313.008, 20.843824, 3.4982035),
(4, 'Stairs', 16241.567, 16311.322, 20.844046, 4.4328218),
(5, 'Weapon Rack', 16249.793, 16297.082, 20.84503, 1.8378651),
(6, 'Table', 16247.651, 16302.19, 20.893951, 2.33266),
(7, 'Bannister', 16228.929, 16306.115, 20.855783, 0.08641902),
(8, 'Battlements 1', 16222.706, 16273.967, 21.639345, 4.366841),
(9, 'Battlements 2', 16237.703, 16281.032, 21.640516, 5.2150736),
(10, 'Front Door', 16215.733, 16271.316, 13.059245, 4.559277),
(11, 'Docks', 16201.559, 16212.35, 1.1374606, 3.1534228),
(12, 'Graveyard', 16318.358, 16251.585, 23.979784, 2.71753),
(13, 'Garden', 16276.465, 16327.699, 13.301741, 4.8341694);
