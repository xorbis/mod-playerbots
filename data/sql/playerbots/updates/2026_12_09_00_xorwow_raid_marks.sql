-- XorWoW: raid target icons drive bot crowd control by default; bots with saved strategies replace the config defaults on login
UPDATE `playerbots_db_store` SET `value` = CONCAT(`value`, ',+raid marks')
WHERE `key` IN ('co', 'nc') AND `value` NOT LIKE '%raid marks%';
