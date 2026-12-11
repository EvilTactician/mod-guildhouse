-- Remove Guild House Butlers that were saved in the normal world phase instead of a guild
-- house phase (they loaded outside the guild house after a restart). Butlers bought from now
-- on are saved in the guild's phase.
DELETE FROM `creature` WHERE `id` = 500031 AND `map` = 1 AND `phaseMask` = 1;
