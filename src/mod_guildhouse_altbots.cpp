// Parking altbots at fixed spots in the guild house (.gh spots and .gh park).
// Needs mod-playerbots; without it this file only holds an empty loader.

#include "ScriptMgr.h"

#ifdef MOD_PLAYERBOTS

#include "CharacterCache.h"
#include "Chat.h"
#include "DatabaseEnv.h"
#include "Group.h"
#include "Log.h"
#include "Map.h"
#include "MapMgr.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerbotRepository.h"
#include "Playerbots.h"
#include "PositionValue.h"
#include "StringConvert.h"
#include "StringFormat.h"
#include "Tokenize.h"
#include "WorldSession.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace
{
    constexpr uint32 GUILD_HOUSE_MAP = 1;
    constexpr uint32 GUILD_HOUSE_ZONE = 876;     // GM Island

    constexpr uint32 UPDATE_INTERVAL = 250;      // ms
    constexpr uint32 LOGIN_TIMEOUT = 30000;      // ms until a login is given up
    constexpr uint32 GROUP_WAIT = 3000;          // ms Playerbots gets to add a new bot to the group
    constexpr uint32 MOVE_TIMEOUT = 20000;       // ms until a teleport is given up
    constexpr uint32 SETTLE_TIME = 2500;         // ms before Stay is set again and saved
    constexpr uint32 PARTY_SIZE = 5;
    constexpr uint32 FACING_INTERVAL = 10000;    // ms between the facing checks while a player is on the island

    // Kept with the bot's saved positions while its mount strategy is switched off by us
    constexpr char const* NO_MOUNT_MARKER = "no mount";

    struct Spot
    {
        std::string name;
        Position position;
    };

    struct House
    {
        uint32 phase = 0;
        Position arrival;
    };

    enum class Step
    {
        Offline,    // still has to log in
        LoggingIn,
        Ready,      // online, can be sent
        Moving,
        Settling,
        Done
    };

    struct Job
    {
        ObjectGuid guid;
        std::string name;
        uint32 spotId = 0;
        Spot spot;
        Position target;
        Step step = Step::Ready;
        uint32 timer = 0;       // ms in the current step
        uint32 inWorld = 0;     // ms in the world since the login
        bool loggedIn = false;  // logged in by us, so Playerbots put it in the group
        bool atArrival = false; // the spot was taken
        bool skipped = false;
    };

    struct Run
    {
        uint32 guildId = 0;
        House house;
        std::vector<Job> jobs;
        std::vector<std::string> skipped; // "Name (reason)"
    };

    // A bot at its spot, turned back when something (a chat, an emote, a trade) has turned it
    struct ParkedBot
    {
        Position position;
        bool turned = false; // faced the wrong way at the last check
    };

    std::map<uint32, Spot> _spots;
    std::unordered_map<ObjectGuid, Run> _runs; // by player
    std::unordered_map<ObjectGuid, ParkedBot> _parked;

    // Players on the island. Zone changes come from the map threads, the rest runs on the world thread.
    std::mutex _visitorLock;
    std::unordered_set<ObjectGuid> _visitors;
    bool _firstVisitor = false; // somebody arrived while nobody was there

    void LoadSpots()
    {
        _spots.clear();

        QueryResult result = WorldDatabase.Query("SELECT `id`, `name`, `positionX`, `positionY`, `positionZ`, `orientation` FROM `guild_house_altbot_spots`");
        if (!result)
        {
            LOG_WARN("modules", "GUILDHOUSE: `guild_house_altbot_spots` is empty or missing; altbots can't be parked in the guild house.");
            return;
        }

        do
        {
            Field* fields = result->Fetch();
            Spot& spot = _spots[fields[0].Get<uint32>()];
            spot.name = fields[1].Get<std::string>();
            spot.position.Relocate(fields[2].Get<float>(), fields[3].Get<float>(), fields[4].Get<float>(), fields[5].Get<float>());
        } while (result->NextRow());

        LOG_INFO("modules", "GUILDHOUSE: Loaded {} altbot spots.", _spots.size());
    }

    std::optional<House> GetHouse(uint32 guildId)
    {
        if (!guildId)
            return {};

        QueryResult result = CharacterDatabase.Query("SELECT `phase`, `positionX`, `positionY`, `positionZ`, `orientation` FROM `guild_house` WHERE `guild` = {}", guildId);
        if (!result)
            return {};

        Field* fields = result->Fetch();
        House house;
        house.phase = fields[0].Get<uint32>();
        house.arrival.Relocate(fields[1].Get<float>(), fields[2].Get<float>(), fields[3].Get<float>(), fields[4].Get<float>());
        return house;
    }

    // "Weapon Rack", "weaponrack" and "WeaponRack" are the same spot
    std::string SpotKey(std::string_view name)
    {
        std::string key;
        for (char c : name)
            if (c != ' ')
                key.push_back(char(std::tolower(static_cast<unsigned char>(c))));
        return key;
    }

    // By number or name; 0 if there is no such spot
    uint32 FindSpot(std::string_view text)
    {
        if (Optional<uint32> id = Acore::StringTo<uint32>(text))
            return _spots.count(*id) ? *id : 0;

        std::string const key = SpotKey(text);
        for (auto const& [id, spot] : _spots)
            if (SpotKey(spot.name) == key)
                return id;
        return 0;
    }

    void Skip(Run& run, Job& job, std::string_view reason)
    {
        run.skipped.push_back(Acore::StringFormat("{} ({})", job.name, reason));
        job.skipped = true;
        job.step = Step::Done;
    }

    void SkipOffline(Run& run, std::string_view reason)
    {
        for (Job& job : run.jobs)
            if (job.step == Step::Offline)
                Skip(run, job, reason);
    }

    // Playerbots adds every bot that logs in to its owner's group, and turns a full party into a raid for it.
    char const* WhyNoLogins(Player* player, PlayerbotMgr* mgr)
    {
        if (player->InBattleground() || player->GetMap()->IsDungeon())
            return "offline, and you're in a dungeon, raid or battleground";
        if (player->IsInCombat())
            return "offline, and you're in combat";
        if (Group* group = player->GetGroup())
        {
            if (group->isLFGGroup() || group->isBGGroup() || group->isBFGroup())
                return "offline, and you're in a Dungeon Finder or battleground group";
            if (group->GetMembersCount() >= PARTY_SIZE)
                return "offline, and your group is full";
        }
        if (mgr->GetPlayerbotsCount() >= uint32(sPlayerbotAIConfig.MaxAddedBots))
            return "offline, and you have the maximum number of bots online";
        return nullptr;
    }

    // The same rules as PlayerbotHolder::AddPlayerBot; the bot is known to be in the player's guild.
    bool MayLogin(Player* player, PlayerbotMgr* mgr, ObjectGuid guid)
    {
        uint32 const owner = player->GetSession()->GetAccountId();
        uint32 const account = sCharacterCache->GetCharacterAccountIdByGuid(guid);
        return account && (sPlayerbotAIConfig.AllowGuildBots ||
            (sPlayerbotAIConfig.AllowAccountBots && account == owner) ||
            (sPlayerbotAIConfig.AllowTrustedAccountBots && mgr->IsAccountLinked(account, owner)));
    }

    void LeaveGroup(Player* bot)
    {
        if (bot->GetGroup())
            bot->RemoveFromGroup();
    }

    // Bots mount whenever their owner does, wherever they are. Without its mount strategy a bot doesn't try.
    void DisableMount(Player* bot, PlayerbotAI* botAI, PositionMap& positions)
    {
        if (botAI->HasStrategy("mount", BOT_STATE_NON_COMBAT))
        {
            botAI->ChangeStrategy("-mount", BOT_STATE_NON_COMBAT);
            positions[NO_MOUNT_MARKER].Set(0.0f, 0.0f, 0.0f, GUILD_HOUSE_MAP);
        }

        if (bot->IsMounted())
        {
            bot->Dismount();
            bot->RemoveAurasByType(SPELL_AURA_MOUNTED);
        }

        ShapeshiftForm const form = bot->GetShapeshiftForm();
        if (form == FORM_TRAVEL || form == FORM_FLIGHT || form == FORM_FLIGHT_EPIC)
            botAI->RemoveShapeshift();
    }

    // Only if we switched it off
    void RestoreMount(Player* bot)
    {
        PlayerbotAI* botAI = GET_PLAYERBOT_AI(bot);
        if (!botAI)
            return;

        PositionMap& positions = botAI->GetAiObjectContext()->GetValue<PositionMap&>("position")->Get();
        auto itr = positions.find(NO_MOUNT_MARKER);
        if (itr == positions.end() || !itr->second.isSet())
            return;

        positions.erase(itr);
        botAI->ChangeStrategy("+mount", BOT_STATE_NON_COMBAT);
    }

    void SetStay(Player* bot, Position const& position)
    {
        PlayerbotAI* botAI = GET_PLAYERBOT_AI(bot);
        if (!botAI)
            return;

        botAI->ChangeStrategy("+stay,-follow,-passive,-move from group", BOT_STATE_NON_COMBAT);
        botAI->ChangeStrategy("+stay,-follow,-passive,-move from group", BOT_STATE_COMBAT);

        PositionMap& positions = botAI->GetAiObjectContext()->GetValue<PositionMap&>("position")->Get();
        positions["stay"].Set(position.GetPositionX(), position.GetPositionY(), position.GetPositionZ(), GUILD_HOUSE_MAP);
        DisableMount(bot, botAI, positions);
    }

    // The unfinished job of a bot, if any
    Job const* FindJob(ObjectGuid guid)
    {
        for (auto const& [playerGuid, run] : _runs)
            for (Job const& job : run.jobs)
                if (job.guid == guid && job.step != Step::Done)
                    return &job;
        return nullptr;
    }

    bool IsSpotTaken(Run const& run, Job const& job)
    {
        // On its way there, sent by another player
        for (auto const& [playerGuid, other] : _runs)
            if (other.guildId == run.guildId)
                for (Job const& otherJob : other.jobs)
                    if (otherJob.guid != job.guid && otherJob.spotId == job.spotId && !otherJob.atArrival &&
                        (otherJob.step == Step::Moving || otherJob.step == Step::Settling))
                        return true;

        Map* map = sMapMgr->FindMap(GUILD_HOUSE_MAP, 0);
        if (!map)
            return false;

        Position const& position = job.spot.position;
        for (auto const& ref : map->GetPlayers())
        {
            Player* other = ref.GetSource();
            if (!other || other->GetGUID() == job.guid || other->GetPhaseMask() != run.house.phase || !GET_PLAYERBOT_AI(other))
                continue;
            if (other->GetExactDist2d(position.GetPositionX(), position.GetPositionY()) > 1.5f ||
                std::fabs(other->GetPositionZ() - position.GetPositionZ()) > 3.0f)
                continue;
            // About to leave for another spot
            Job const* otherJob = FindJob(other->GetGUID());
            if (otherJob && otherJob->spotId != job.spotId)
                continue;
            return true;
        }
        return false;
    }

    void SetStep(Job& job, Step step)
    {
        job.step = step;
        job.timer = 0;
    }

    void Send(Run& run, Job& job, Player* bot)
    {
        char const* reason = nullptr;
        if (bot->InBattleground())
            reason = "in a battleground";
        else if (!bot->IsAlive())
            reason = "dead";
        else if (bot->IsInCombat())
            reason = "in combat";

        if (reason)
        {
            // It's only in the group because we logged it in
            if (job.loggedIn && !bot->InBattleground())
                LeaveGroup(bot);
            Skip(run, job, reason);
            return;
        }

        LeaveGroup(bot);

        job.atArrival = IsSpotTaken(run, job);
        job.target = job.atArrival ? run.house.arrival : job.spot.position;
        _parked.erase(job.guid);

        SetStay(bot, job.target);
        if (!bot->TeleportTo(GUILD_HOUSE_MAP, job.target.GetPositionX(), job.target.GetPositionY(), job.target.GetPositionZ(), job.target.GetOrientation()))
        {
            RestoreMount(bot);
            Skip(run, job, "couldn't be teleported");
            return;
        }
        SetStep(job, Step::Moving);
    }

    void UpdateJob(Run& run, Job& job, PlayerbotMgr* mgr, uint32 diff)
    {
        if (job.step == Step::Offline || job.step == Step::Done)
            return;

        job.timer += diff;
        Player* bot = mgr->GetPlayerBot(job.guid);

        if (job.step == Step::LoggingIn)
        {
            if (job.timer >= LOGIN_TIMEOUT)
            {
                // It could still turn up and fill the group, so nobody else is logged in after it
                Skip(run, job, "took too long to log in");
                SkipOffline(run, "offline, not logged in because the bot before it took too long");
                return;
            }
            if (!bot || !bot->IsInWorld())
                return;
            job.inWorld += diff;
            // Playerbots puts it in the group and may summon it first
            if ((!bot->GetGroup() && job.inWorld < GROUP_WAIT) || bot->IsBeingTeleported())
                return;
            SetStep(job, Step::Ready);
        }

        if (!bot)
        {
            Skip(run, job, "logged out");
            return;
        }

        if (!bot->IsInWorld() || bot->IsBeingTeleported())
        {
            if (job.timer >= MOVE_TIMEOUT)
                Skip(run, job, "teleport took too long");
            return;
        }

        switch (job.step)
        {
            case Step::Ready:
                Send(run, job, bot);
                break;
            case Step::Moving:
                if (bot->GetMapId() != GUILD_HOUSE_MAP || bot->GetExactDist2d(job.target.GetPositionX(), job.target.GetPositionY()) > 10.0f)
                {
                    if (job.timer >= MOVE_TIMEOUT)
                    {
                        RestoreMount(bot);
                        Skip(run, job, "couldn't get there");
                    }
                    break;
                }
                if (bot->GetZoneId() == GUILD_HOUSE_ZONE && bot->GetPhaseMask() != run.house.phase)
                    bot->SetPhaseMask(run.house.phase, true);
                SetStay(bot, job.target);
                SetStep(job, Step::Settling);
                break;
            case Step::Settling:
                // A bot that's left without a group can go back to its default strategies, so Stay is set again
                if (job.timer < SETTLE_TIME)
                    break;
                SetStay(bot, job.target);
                bot->SetFacingTo(job.target.GetOrientation());
                if (PlayerbotAI* botAI = GET_PLAYERBOT_AI(bot))
                    PlayerbotRepository::instance().Save(botAI);
                _parked[job.guid] = { job.target };
                job.step = Step::Done;
                break;
            default:
                break;
        }
    }

    // Logs in the next offline altbot, one at a time
    void UpdateLogins(Run& run, Player* player, PlayerbotMgr* mgr)
    {
        for (Job const& job : run.jobs)
            if (job.step == Step::LoggingIn || job.step == Step::Ready || job.step == Step::Moving)
                return;

        auto itr = std::find_if(run.jobs.begin(), run.jobs.end(), [](Job const& job) { return job.step == Step::Offline; });
        if (itr == run.jobs.end())
            return;

        if (char const* reason = WhyNoLogins(player, mgr))
        {
            SkipOffline(run, reason);
            return;
        }

        if (ObjectAccessor::FindConnectedPlayer(itr->guid))
        {
            // Logged in by the player in the meantime, or by somebody else
            if (mgr->GetPlayerBot(itr->guid))
                SetStep(*itr, Step::Ready);
            else
                Skip(run, *itr, "not one of your altbots");
            return;
        }

        itr->loggedIn = true;
        SetStep(*itr, Step::LoggingIn);
        mgr->AddPlayerBot(itr->guid, player->GetSession()->GetAccountId());
    }

    std::string Join(std::vector<std::string> const& parts)
    {
        std::string text;
        for (std::string const& part : parts)
            text += (text.empty() ? "" : ", ") + part;
        return text;
    }

    void Report(Player* player, Run const& run)
    {
        uint32 parked = 0;
        std::vector<std::string> waiting;
        for (Job const& job : run.jobs)
        {
            if (job.skipped)
                continue;
            if (job.atArrival)
                waiting.push_back(Acore::StringFormat("{} ({})", job.name, job.spot.name));
            else
                ++parked;
        }

        ChatHandler handler(player->GetSession());
        if (parked)
            handler.SendSysMessage(parked == 1 ? "Guild house: 1 altbot is at its spot." : Acore::StringFormat("Guild house: {} altbots are at their spots.", parked));
        if (!waiting.empty())
            handler.SendSysMessage(Acore::StringFormat("Guild house: another bot is on their spot, so these wait where you arrive: {}.", Join(waiting)));
        if (!run.skipped.empty())
            handler.SendSysMessage(Acore::StringFormat("Guild house: skipped {}.", Join(run.skipped)));
    }

    void UpdateRuns(uint32 diff)
    {
        for (auto itr = _runs.begin(); itr != _runs.end();)
        {
            Run& run = itr->second;
            Player* player = ObjectAccessor::FindConnectedPlayer(itr->first);
            PlayerbotMgr* mgr = player ? GET_PLAYERBOT_MGR(player) : nullptr;
            if (!mgr || player->GetGuildId() != run.guildId)
            {
                itr = _runs.erase(itr);
                continue;
            }

            for (Job& job : run.jobs)
                UpdateJob(run, job, mgr, diff);

            // Not while the player is on a loading screen
            if (player->IsInWorld() && !player->IsBeingTeleported())
                UpdateLogins(run, player, mgr);

            if (std::all_of(run.jobs.begin(), run.jobs.end(), [](Job const& job) { return job.step == Step::Done; }))
            {
                Report(player, run);
                itr = _runs.erase(itr);
                continue;
            }
            ++itr;
        }
    }
    void AddVisitor(Player* player)
    {
        if (GET_PLAYERBOT_AI(player) && !IsSelfBot(player))
            return;

        std::lock_guard<std::mutex> guard(_visitorLock);
        if (_visitors.empty())
            _firstVisitor = true;
        _visitors.insert(player->GetGUID());
    }

    // Drops everyone who has left. A bot logging in isn't known as one yet when its zone is set, so those go too.
    bool HasVisitors(bool& first)
    {
        std::lock_guard<std::mutex> guard(_visitorLock);
        for (auto itr = _visitors.begin(); itr != _visitors.end();)
        {
            Player* player = ObjectAccessor::FindConnectedPlayer(*itr);
            if (player && player->GetZoneId() == GUILD_HOUSE_ZONE && (!GET_PLAYERBOT_AI(player) || IsSelfBot(player)))
                ++itr;
            else
                itr = _visitors.erase(itr);
        }
        first = _firstVisitor;
        _firstVisitor = false;
        return !_visitors.empty();
    }

    // Turns parked bots back to their spot's facing. A bot that has only just turned is left until the next check,
    // unless the first player has just arrived.
    void UpdateFacings(bool now)
    {
        for (auto itr = _parked.begin(); itr != _parked.end();)
        {
            Player* bot = ObjectAccessor::FindConnectedPlayer(itr->first);
            ParkedBot& parked = itr->second;
            float const distance = bot ? bot->GetExactDist2d(parked.position.GetPositionX(), parked.position.GetPositionY()) : 0.0f;
            if (!bot || bot->GetGroup() || bot->GetMapId() != GUILD_HOUSE_MAP || distance > 100.0f)
            {
                itr = _parked.erase(itr);
                continue;
            }
            ++itr;

            if (!bot->IsInWorld() || bot->IsBeingTeleported() || !bot->IsAlive() || bot->IsInCombat() || bot->isMoving() ||
                distance > 5.0f || bot->GetTradeData() || bot->IsNonMeleeSpellCast(false))
            {
                parked.turned = false;
                continue;
            }

            // The shortest way round, so 6.2 and 0.1 are close together
            float const difference = std::fabs(std::remainder(bot->GetOrientation() - parked.position.GetOrientation(), 2.0f * float(M_PI)));
            bool const turned = difference > 0.1f;
            if (turned && (parked.turned || now))
            {
                bot->SetFacingTo(parked.position.GetOrientation());
                parked.turned = false;
            }
            else
                parked.turned = turned;
        }
    }
} // namespace

using namespace Acore::ChatCommands;

class GuildHouseAltbotCommand : public CommandScript
{
public:
    GuildHouseAltbotCommand() : CommandScript("GuildHouseAltbotCommand") {}

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable altbotTable =
        {
            {"spots", HandleSpotsCommand, SEC_PLAYER, Console::No},
            {"park", HandleParkCommand, SEC_PLAYER, Console::No},
        };

        // Added to the commands in mod_guildhouse.cpp
        static ChatCommandTable baseTable =
        {
            {"guildhouse", altbotTable},
            {"gh", altbotTable}
        };

        return baseTable;
    }

    static bool Fail(ChatHandler* handler, std::string_view text)
    {
        handler->SendSysMessage(text);
        handler->SetSentErrorMessage(true);
        return false;
    }

    // The PlayerbotControl addon reads these lines, so keep their format
    static bool HandleSpotsCommand(ChatHandler* handler)
    {
        if (!GetHouse(handler->GetSession()->GetPlayer()->GetGuildId()))
            return Fail(handler, "Your guild does not own a Guild House.");

        for (auto const& [id, spot] : _spots)
            handler->SendSysMessage(Acore::StringFormat("Guild house spot {}: {}", id, spot.name));
        handler->SendSysMessage(Acore::StringFormat("Guild house spots: {}", _spots.size()));
        return true;
    }

    // .gh park <altbot>=<spot> [<altbot>=<spot> ...]
    static bool HandleParkCommand(ChatHandler* handler, Tail args)
    {
        Player* player = handler->GetSession()->GetPlayer();

        std::vector<std::string_view> const tokens = Acore::Tokenize(args, ' ', false);
        if (tokens.empty())
            return Fail(handler, "Usage: .gh park <altbot>=<spot> [<altbot>=<spot> ...]. A spot is its number or its name without spaces; .gh spots lists them.");

        std::optional<House> const house = GetHouse(player->GetGuildId());
        if (!house)
            return Fail(handler, "Your guild does not own a Guild House.");

        PlayerbotMgr* mgr = GET_PLAYERBOT_MGR(player);
        if (!mgr || !sPlayerbotAIConfig.Enabled)
            return Fail(handler, "Guild house: Playerbots is turned off.");

        // A second command while bots are still on their way adds to the first
        Run& run = _runs[player->GetGUID()];
        run.guildId = player->GetGuildId();
        run.house = *house;

        for (std::string_view token : tokens)
            AddJob(player, mgr, run, token);

        return true;
    }

private:
    static void AddJob(Player* player, PlayerbotMgr* mgr, Run& run, std::string_view token)
    {
        std::size_t const split = token.find('=');
        std::string name(token.substr(0, split));
        std::string_view const spotText = split == std::string_view::npos ? std::string_view() : token.substr(split + 1);

        auto skip = [&run, &name](std::string_view reason) { run.skipped.push_back(Acore::StringFormat("{} ({})", name, reason)); };

        ObjectGuid const guid = normalizePlayerName(name) ? sCharacterCache->GetCharacterGuidByName(name) : ObjectGuid::Empty;
        if (!guid)
            return skip("no such character");

        uint32 const spotId = FindSpot(spotText);
        if (!spotId)
            return skip("no such spot");

        for (Job const& job : run.jobs)
        {
            if (job.guid == guid)
                return skip("listed twice, or still on its way");
            if (job.spotId == spotId)
                return skip("its spot is given to " + job.name);
        }

        Job job;
        job.guid = guid;
        job.name = name;
        job.spotId = spotId;
        job.spot = _spots[spotId];

        if (Player* bot = ObjectAccessor::FindConnectedPlayer(guid))
        {
            if (mgr->GetPlayerBot(guid) != bot)
                return skip("not one of your altbots");
            if (bot->GetGuildId() != player->GetGuildId())
                return skip("not in your guild");
        }
        else
        {
            if (sCharacterCache->GetCharacterGuildIdByGuid(guid) != player->GetGuildId())
                return skip("not in your guild");
            if (!MayLogin(player, mgr, guid))
                return skip("not one of your altbots");
            job.step = Step::Offline;
        }

        run.jobs.push_back(std::move(job));
    }
};

class GuildHouseAltbotGroup : public GroupScript
{
public:
    GuildHouseAltbotGroup() : GroupScript("GuildHouseAltbotGroup", { GROUPHOOK_ON_ADD_MEMBER }) {}

    // Playerbots resets a bot that accepts an invite, but not one that is added to the group when it logs in
    void OnAddMember(Group* /*group*/, ObjectGuid guid) override
    {
        if (Player* bot = ObjectAccessor::FindConnectedPlayer(guid))
            RestoreMount(bot);
    }
};

class GuildHouseAltbotPlayer : public PlayerScript
{
public:
    GuildHouseAltbotPlayer() : PlayerScript("GuildHouseAltbotPlayer", { PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_UPDATE_ZONE }) {}

    void OnPlayerLogin(Player* player) override
    {
        if (player->GetZoneId() == GUILD_HOUSE_ZONE)
            AddVisitor(player);
    }

    void OnPlayerUpdateZone(Player* player, uint32 newZone, uint32 /*newArea*/) override
    {
        if (newZone == GUILD_HOUSE_ZONE)
            AddVisitor(player);
    }
};

class GuildHouseAltbotWorld : public WorldScript
{
public:
    GuildHouseAltbotWorld() : WorldScript("GuildHouseAltbotWorld") {}

    void OnStartup() override
    {
        LoadSpots();
    }

    // .reload config picks up changed spots
    void OnAfterConfigLoad(bool reload) override
    {
        if (reload)
            LoadSpots();
    }

    void OnUpdate(uint32 diff) override
    {
        _elapsed += diff;
        if (_elapsed < UPDATE_INTERVAL)
            return;

        if (!_runs.empty())
            UpdateRuns(_elapsed);
        if (!_parked.empty())
            CheckFacings(_elapsed);
        _elapsed = 0;
    }

private:
    // Only while a player is on the island
    void CheckFacings(uint32 diff)
    {
        _facingTimer += diff;
        bool first = false;
        if (!HasVisitors(first))
            return;

        if (!first && _facingTimer < FACING_INTERVAL)
            return;

        _facingTimer = 0;
        UpdateFacings(first);
    }

    uint32 _elapsed = 0;
    uint32 _facingTimer = 0;
};

void AddGuildHouseAltbotScripts()
{
    new GuildHouseAltbotCommand();
    new GuildHouseAltbotGroup();
    new GuildHouseAltbotPlayer();
    new GuildHouseAltbotWorld();
}

#else

void AddGuildHouseAltbotScripts() {}

#endif
