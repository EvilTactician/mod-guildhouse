-- Katherine Lee (Cooking Trainer) only walks her Dalaran kitchen route in Northrend, so she stays put in the guild house
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 28705 AND `SourceId` = 0 AND `ConditionTypeOrReference` = 22;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 28705, 0, 0, 22, 1, 571, 0, 0, 0, 0, 0, '', 'Katherine Lee - Only start waypoint path if in Northrend');
