# Guild House 1.0.16

<div align="center">

![AzerothCore](https://img.shields.io/badge/AzerothCore-WotLK%203.3.5a-orange)
[![Version](https://img.shields.io/badge/Version-1.0.16-green)](https://github.com/EvilTactician/mod-guildhouse)
[![License](https://img.shields.io/badge/License-MIT-yellow)](LICENSE)
</div>

> **This is a personalised fork** of [AzerothCore's mod-guildhouse](https://github.com/azerothcore/mod-guildhouse),
> made to work with [mod-individual-progression](https://github.com/Grimfeather/mod-individual-progression)
> and as the base for a guild garden. **If you don't need these changes, use the
> [upstream version](https://github.com/azerothcore/mod-guildhouse).**

## What this fork changes

- **The Butler hides what you've already bought,** so its menus only list what's left to buy.
  Submenus with nothing left are hidden too, and once everything is bought he tells you so.
- **The Shattrath and Dalaran portals** only show once the buyer has reached the matching
  progression stage in mod-individual-progression (Outland and Northrend). Without that module,
  both portals show as before.
- **Selling the house or disbanding the guild removes every spawn,** even when nobody is on GM
  Island at the time. Before, spawns on an unloaded part of the island stayed in the database.
- **The Butler bought with the house survives a server restart.** He was saved to the
  database in the buyer's phase instead of the guild's, so after a restart he loaded outside
  the guild house.
- **Objects face the way they were placed.** They were saved without a rotation, so they all
  faced the same way and some, like the guild vault, showed their back.
- **The Butler only sells inside the guild house,** where purchases are placed.
- **Grand Master profession trainers.** The Butler sells the Dalaran trainers, who teach up to
  Grand Master; the old ones stopped at Expert, Artisan or Master (upstream issue #42). With
  mod-individual-progression they only teach Master from the TBC stage and Grand Master from
  the Wrath stage, as players would normally reach those trainers.
- **Food & Drink and Ammo vendors for every level.** The old ones only sold for levels 45-65 and
  55-80. The Ammo vendor still repairs.
- **Every NPC in a guild house is friendly to everyone,** instead of showing yellow or being
  unusable for one faction. Elsewhere in the world they keep their own faction.
- **Turning GM mode off inside the guild house** keeps you in your guild's phase instead of
  dropping you into the normal world phase.
- **The Cooking Trainer stays in the guild house.** She tried to walk her kitchen route in Dalaran
  and flew off into the sky; now she only walks it in Northrend.
- **The Seller and Butler models** can be set with `GuildHouseSellerModel` and
  `GuildHouseButlerModel` in the config.
- **Altbots can be parked in the guild house** at fixed spots, with
  [mod-playerbots](https://github.com/mod-playerbots/mod-playerbots) installed. See
  [Parking altbots](#parking-altbots). Without it, the commands aren't there.
- **A reworked guild house layout:** new positions for most trainers, vendors and portals.
- **Small fixes:** the faction auctioneer now charges its own price, and purchases check that you
  have enough gold.

# Guild House Module

> [!IMPORTANT]
> You have to use at least AzerothCore commit [77f1363](https://github.com/azerothcore/azerothcore-wotlk/commit/77f13636b75f9b25fc1290e297cd002e7df3c89b).

## Description

This is a phased guild house system for AzerothCore, it allows players from the same guild to visit their guild house.

All guilds will get their own phasing system and then the guild master can purchase NPC creatures and other stuff to complete the Guild House.

### Purchasables

- Class Trainers (all available in Wrath)
- Primary Profession Trainers (all available in Wrath)
- Secondary Profession Trainers (all available in Wrath)
- Vendors: Reagents Vendor, Food & Drink, Trade Goods, Ammo & Repair Vendor, and Poisons Vendor
- Portals to Neutral, Horde and Alliance cities
- Spirit Healer
- Guild Bank and Personal Bank access
- Auctioneer/Neutral Auctioneer
- Stable Master

## How to use ingame

1) After installation, as GM you will need to: `.npc add 500030` -> somewhere public and accessible by other players.
2) Players can purchase a guild house from the added NPC, then either teleport to the guildhouse via the NPC or chat: `.guildhouse tele` or `.gh tele`
3) Each new Guild House starts with a portal to either Orgrimmar or Stormwind, based on Team (ALLIANCE / HORDE), and the Guild House Assistant.
4) Speak with the Guild House Assistant to begin purchasing additions to your Guild House!
5) Players in guild with proper rank will be able to spawn the Assistant with chat commands `.guildhouse butler` or `.gh butler`

### Parking altbots

Only with [mod-playerbots](https://github.com/mod-playerbots/mod-playerbots) installed.

- `.gh spots` lists the spots.
- `.gh park <altbot>=<spot>` sends an altbot to a spot, where it stays until you invite it again.
  Name as many as you like in one go, with the spot's number or its name without spaces:
  `.gh park Anna=Forge Bert=WeaponRack Cara=11`

Altbots in your group leave it first. Offline ones are logged in one at a time; Playerbots puts each
in your group for a moment, so they're skipped while your group is full, you're in combat, or you're in
a dungeon, raid or battleground. Altbots that are dead, in combat or not in your guild are skipped too.

Bots normally mount whenever their owner does, wherever they are. Altbots sent to a spot are dismounted and
don't mount while they're parked there; once they're back in a group, they mount as usual again.

An altbot that turned to somebody, to talk for example, turns back to its spot's facing 10 to 20 seconds later.
This is only checked while a player is on the island.

The spots are in the world database table `guild_house_altbot_spots`. After changing them, use
`.reload config` or restart the server.

## Installation

```
1) Place the module under the `modules` directory of your AzerothCore source.
2) Re-run cmake and launch a clean build of AzerothCore.
```

## Edit module configuration (optional)

If you need to change the module configuration, go to your server configuration folder (where your `worldserver` or `worldserver.exe` is), copy `mod_guildhouse.conf.dist` to `mod_guildhouse.conf` and edit that new file.

## Credits

- [Talamortis](https://github.com/talamortis) (Original author of the module)
- [Rochet2](https://github.com/Rochet2/): Thanks for the help with the phasing situation & General support
- [rbedfordpro](https://github.com/rbedfordpro) & [WiZZy](https://github.com/wizzymore)
- [Nelnamara - Porkserver](https://github.com/Porkserver) & [SoulSeekkor](https://github.com/SoulSeekkor) 2022 rework, crash fixes and new additions
- [Bogir](https://github.com/Bogir) For being amazing and forever helpful
- [EvilTactician](https://github.com/EvilTactician): this fork

AzerothCore: [repository](https://github.com/azerothcore) - [website](http://azerothcore.org/) - [discord chat community](https://discord.gg/64FH6Y8)
