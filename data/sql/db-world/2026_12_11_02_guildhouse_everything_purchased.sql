-- Butler's reply once everything has been bought (other locales fall back to English)
DELETE FROM `mod_guildhouse_locale` WHERE `Id` = 32;
INSERT INTO `mod_guildhouse_locale` (`Id`, `Locale`, `Text`) VALUES
(32, 'enUS', 'Your guild house already has everything I can offer.');
