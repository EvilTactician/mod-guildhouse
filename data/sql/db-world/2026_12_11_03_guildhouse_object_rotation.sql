-- Guild house objects were saved without a rotation, so they faced east whatever their
-- orientation (e.g. the guild vault showed its back and its front looked invisible).
-- Give existing ones a rotation that matches their orientation. New ones are saved with it.
UPDATE `gameobject`
SET `rotation0` = 0, `rotation1` = 0, `rotation2` = SIN(`orientation` / 2), `rotation3` = COS(`orientation` / 2)
WHERE `map` = 1 AND `phaseMask` > 1 AND `position_x` > 16000 AND `position_y` > 16000
  AND `rotation0` = 0 AND `rotation1` = 0 AND `rotation2` = 0 AND `rotation3` IN (0, 1);
