#!/usr/bin/env python3
"""Source checks for the Fortree chapter pass; not a gameplay playthrough."""
import itertools
import json
import re
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def read(path):
    return (ROOT / path).read_text(encoding="utf-8")


def require(condition, message):
    if not condition:
        raise SystemExit(message)


def map_script(name):
    return read(f"data/maps/{name}/scripts.inc")


def commands(src, begin, end):
    body = src.split(begin + ":\n", 1)[1].split("\n" + end + ":", 1)[0]
    return [line for line in body.splitlines() if line.strip() and not line.startswith("@")]


def check_log():
    src = read("data/scripts/neo_littleroot.inc")
    lines = commands(src, "NeoArchive_NullDebriefLog", "NeoArchive_SkyAssignmentText")
    labels = {line[:-1]: i for i, line in enumerate(lines) if line.endswith(":") and line[0] != "\t"}
    labels["NeoArchive_NullDebriefLog"] = -1

    def run(active):
        i, msg, steps = 0, None, 0
        while steps < 30:
            steps += 1
            line = lines[i].strip()
            i += 1
            if line.endswith(":"):
                continue
            rule = re.fullmatch(r"goto_if_set (FLAG_\w+), (\w+)", line)
            info = re.fullmatch(r"msgbox (NeoArchive_\w+Text), MSGBOX_DEFAULT", line)
            if rule:
                flag, label = rule.groups()
                if flag in active:
                    i = labels[label] + 1
            elif info:
                require(msg is None, "The field log must display exactly one objective")
                msg = info[1]
            elif line == "goto NeoLog_Close":
                return msg
            else:
                raise SystemExit(f"Unexpected or mutating field-log operation: {line}")
        raise SystemExit("Field-log dispatch did not terminate")

    names = ("FLAG_NEO_PYRE_INVESTIGATION_COMPLETE", "FLAG_NEO_SKY_BELL_TAKEN",
             "FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED", "FLAG_BADGE07_GET", "FLAG_NEO_DEEPWATER_CERTIFIED",
             "FLAG_BADGE08_GET", "FLAG_NEO_BRINEY_FINAL_GEAR", "FLAG_SYS_GAME_CLEAR")
    for states in itertools.product((False, True), repeat=len(names)):
        pyre, sky, auth, seventh, dive, eighth, briney, league = states
        active = {flag for flag, on in zip(names, states) if on}
        if not auth:
            expected = "ReturnPyre" if sky else "SkyAssignment" if pyre else "NullDebrief"
        elif not seventh:
            expected = "BrawlyAssignment"
        elif eighth:
            expected = ("LeagueComplete" if league else "LeagueAssignment") if briney else "BrineyAssignment"
        else:
            expected = "CoralAssignment" if dive else "DeepwaterAssignment"
        require(run(active) == f"NeoArchive_{expected}Text", f"Wrong field order for {sorted(active)}")


def check_plaque():
    name = "SkyPillar_3F"
    m = json.loads(read(f"data/maps/{name}/map.json"))
    layouts = json.loads(read("data/layouts/layouts.json"))["layouts"]
    l = next(l for l in layouts if l["id"] == m["layout"])
    w, h = l["width"], l["height"]
    raw = (ROOT / l["blockdata_filepath"]).read_bytes()
    require(len(raw) == w * h * 2, "Sky Pillar map length mismatch")
    walk = {(x, y) for y in range(h) for x in range(w)
            if struct.unpack_from("<H", raw, 2*(y*w+x))[0] & 0xFC00 == 0x3000}
    anchors = {(e["x"], e["y"]) for e in m["warp_events"]}
    require(anchors == {(3, 1), (7, 1), (11, 1)}, "Sky Pillar stair anchors changed")
    plaque, = [e for e in m["object_events"] if e["script"] == "SkyPillar_3F_NeoSurveyPlaque"]
    place = (plaque["x"], plaque["y"])
    require(place in walk and place not in anchors and plaque["flag"] == "0", "Invalid plaque cell")

    def neighbors(x, y):
        return {(x-1,y), (x+1,y), (x,y-1), (x,y+1)}

    walk -= {(e["x"], e["y"]) for e in m["object_events"]}
    seen, pending = set(), {(3, 2)}
    while pending:
        xy = pending.pop()
        if xy not in walk or xy in seen:
            continue
        seen.add(xy)
        pending.update(neighbors(*xy) - seen)
    require(anchors <= seen and len(neighbors(*place) & seen) >= 2,
            "Survey marker blocks travel or is not readable from the stairs")
    actor = commands(map_script(name), "SkyPillar_3F_NeoSurveyPlaque:", "SkyPillar_3F_NeoSurveyPlaqueText")
    require(actor == ["\tmsgbox SkyPillar_3F_NeoSurveyPlaqueText, MSGBOX_SIGN", "\tend"],
            "Survey marker must never alter campaign progress")


def check_text():
    fonts = read("src/fonts.c")
    widths = tuple(map(int, re.findall(r"\d+", fonts.split("gFontNormalLatinGlyphWidths[] = {", 1)[1].split("};", 1)[0])))
    cmap = {}
    for line in read("charmap.txt").splitlines():
        glyph = re.match(r"^'(.+?)'\s*=\s*([A-Fa-f0-9]{2})(?:\s|$)", line)
        if glyph:
            char = glyph[1].replace("\\'", "'")
            cmap[char] = int(glyph[2], 16)
    messages = [
        ("FortreeNullBase_B3F", "FortreeNullBase_B3F_", ("BirchText", "HaleReply")),
        ("MossdeepCity_RangerBase_2F", "MossdeepCity_RangerBase_2F_", ("NullOpening", "NullRival", "NullOrders")),
        ("MtPyre_Summit", "MtPyre_Summit_", ("NeoPhoebeInvestigationText", "NeoPhoebeSkyText", "NeoPhoebeReturnText", "NeoC17VestaIntro",
            "NeoC17CaspianIntro", "NeoC17Challenge", "NeoC17NeedTwo", "NeoC17VestaDefeat",
            "NeoC17CaspianDefeat", "NeoC17VestaClue", "NeoC17CaspianClue", "NeoC17PhoebeSafe",
            "NeoC17HaleReply", "NeoPhoebeAfterC17Text")),
        ("SkyPillar_Outside", "SkyPillar_", ("NeoGuideReadyText",)),
        ("SkyPillar_3F", "SkyPillar_3F_", ("NeoSurveyPlaqueText",)),
        ("SkyPillar_Top", "SkyPillar_Neo", ("GuardIntro", "GuardDefeat", "GuardNeedTwo", "StandOffText", "MaySurvey", "MayDeparture", "NavReturn")),
        ("DewfordTown_Gym", "DewfordTown_Gym_Text_", ("TakaoIntro",)),
        (None, "NeoArchive_", tuple(stem+"Text" for stem in ("NullDebrief", "SkyAssignment", "ReturnPyre", "BrawlyAssignment",
            "DeepwaterAssignment", "CoralAssignment", "BrineyAssignment", "LeagueAssignment", "LeagueComplete"))),
    ]
    for map_name, prefix, labels in messages:
        src = map_script(map_name) if map_name else read("data/scripts/neo_littleroot.inc")
        for label in labels:
            parts = re.match(r'((?:\t\.string "[^"\n]*"\n)+)', src.split(prefix+label+":\n",1)[1])[1]
            lines = re.split(r"\\[npl]", "".join(re.findall(r'\.string "(.*?)"',parts)).removesuffix("$"))
            for line in lines:
                require(all(c in cmap for c in line), f"Missing glyph in {label}: {line}")
                px = sum(widths[cmap[c]] for c in line)
                require(px <= 212, f"{label} has wide dialogue ({px}px): {line}")


def check_state_contract():
    hq = map_script("MossdeepCity_RangerBase_2F")
    scene = commands(hq, "MossdeepCity_RangerBase_2F_NullDebrief",
                     "MossdeepCity_RangerBase_2F_NullOpening")
    done = "\tsetflag FLAG_NEO_NULL_DEBRIEF_DONE"
    require(scene.count(done) == scene.count("\tcall NeoOffice_MissionCredit") == 1,
            "The Mossdeep scene must issue one completion and one credit")
    order = [next(i for i, line in enumerate(scene) if marker in line) for marker in (
        "goto_if_unset FLAG_NEO_NULL_BIRCH_RESCUED", "goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE",
        "msgbox MossdeepCity_RangerBase_2F_NullLeagueAttack",
        "msgbox MossdeepCity_RangerBase_2F_NullOrders", done, "call NeoOffice_MissionCredit")]
    require(order == sorted(order), "The briefing's gates, attack call, orders or credit changed order")
    pyre = map_script("MtPyre_Summit")
    prelim = commands(pyre, "MtPyre_Summit_NeoPhoebeInvestigation", "MtPyre_Summit_NeoPhoebeAfterInvestigation")
    require(prelim.count("\tsetflag FLAG_NEO_PYRE_INVESTIGATION_COMPLETE") == 1,
            "Phoebe's original investigation state changed")
    require(not any("setflag FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED" in line for line in prelim),
            "Preliminary investigation must not award final Mt. Pyre authorization")


def check_summit():
    src = map_script("SkyPillar_Top")
    guard = commands(src, "SkyPillar_NeoGuard:", "SkyPillar_NeoGuardTooFew")
    require(any("TRAINER_NEO_NULL_B2F_WAVE2" in line and line.endswith(", TRUE") for line in guard),
            "Sky Pillar encounter must use the same squad leader without skipping the battle on prior defeat")
    require(not any("cleartrainerflag" in line for line in guard), "The rematch must preserve the Fortree defeat bit")
    win = commands(src, "SkyPillar_NeoSummitVictory", "SkyPillar_NeoGuardEnd")
    get = next(i for i, line in enumerate(win) if "GetBattleOutcome" in line)
    won = next(i for i, line in enumerate(win) if "B_OUTCOME_WON" in line)
    mark = win.index("\tsetflag FLAG_NEO_SKY_BELL_TAKEN")
    require(get < won < mark and src.count("\tsetflag FLAG_NEO_SKY_BELL_TAKEN") == 1,
            "Sky Pillar progress must follow a fresh real win")
    intro = commands(map_script("MtPyre_Summit"), "MtPyre_Summit_NeoPhoebeReturn",
                     "MtPyre_Summit_NeoPhoebeAfterInvestigation")
    require(not any("setflag" in line for line in intro) and intro.count("\tend") == 2,
            "The Mt. Pyre return briefing must not unlock the Gym")

    m = json.loads(read("data/maps/SkyPillar_Top/map.json"))
    cast = [o for o in m["object_events"] if o.get("local_id", "").startswith("LOCALID_NEO_SKY_")]
    blocked = {(o["x"], o["y"]) for o in cast}
    for l in (x for x in json.loads(read("data/layouts/layouts.json"))["layouts"]
              if x["id"] in (m["layout"], "LAYOUT_SKY_PILLAR_TOP_CLEAN")):
        w, h = l["width"], l["height"]
        raw = (ROOT / l["blockdata_filepath"]).read_bytes()
        walk = {(x, y) for y in range(h) for x in range(w)
                if struct.unpack_from("<H", raw, 2*(y*w+x))[0] & 0xFC00 == 0x3000}
        require(len(blocked) == 5 and blocked <= walk, f"Sky Pillar cast on invalid tile in {l['id']}")
        stairs = {(e["x"], e["y"]) for e in m["warp_events"]}
        require(stairs == {(16, 14)} and not blocked & stairs, "Summit return stair changed")
        pending = set(stairs)
        seen = set()
        while pending:
            x, y = pending.pop()
            if (x,y) not in walk or (x,y) in blocked or (x,y) in seen:
                continue
            seen.add((x,y))
            pending.update({(x+1,y),(x-1,y),(x,y+1),(x,y-1)}-seen)
        guard = next(o for o in cast if o.get("local_id") == "LOCALID_NEO_SKY_GUARD")
        x, y = guard["x"], guard["y"]
        require(bool(seen & {(x-1,y),(x+1,y),(x,y-1),(x,y+1)}), f"Summit patrol inaccessible in {l['id']}")


def check_c17():
    pyre = map_script("MtPyre_Summit")
    entry = commands(pyre, "MtPyre_Summit_NeoC17Encounter:", "MtPyre_Summit_NeoC17TooFew")
    battle = next(i for i, c in enumerate(entry) if c.strip().startswith("trainerbattle "))
    cmd = entry[battle]
    for trainer in ("TRAINER_NEO_VESTA_MT_PYRE,", "TRAINER_NEO_CASPIAN_MT_PYRE,"):
        require(trainer in cmd, f"Missing distinct Mt. Pyre trainer: {trainer}")
    for condition in ("FLAG_NEO_NULL_DEBRIEF_DONE", "FLAG_NEO_PYRE_INVESTIGATION_COMPLETE",
                      "FLAG_NEO_SKY_BELL_TAKEN", "FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED",
                      "PLAYER_HAS_TWO_USABLE_MONS", "VAR_RESULT, YES"):
        require(any(condition in line for line in entry[:battle]), f"Missing C17 gate: {condition}")
    victory = commands(pyre, "MtPyre_Summit_NeoC17Victory", "MtPyre_Summit_NeoC17End")
    award = "\tsetflag FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED"
    checks = ("\tspecialvar VAR_RESULT, GetBattleOutcome",
              "\tgoto_if_ne VAR_RESULT, B_OUTCOME_WON, MtPyre_Summit_NeoC17End",
              "\tmsgbox MtPyre_Summit_NeoC17HaleReply, MSGBOX_DEFAULT", award)
    order = [victory.index(line) for line in checks]
    require(order == sorted(order) and pyre.count(award) == 1,
            "Brawly clearance must follow a fresh C17 win, never dialogue/loss")
    m = json.loads(read("data/maps/MtPyre_Summit/map.json"))
    caster = [o for o in m["object_events"] if o.get("script") == "MtPyre_Summit_NeoC17Encounter"]
    layout = next(x for x in json.loads(read("data/layouts/layouts.json"))["layouts"] if x["id"] == m["layout"])
    w, h = layout["width"], layout["height"]
    raw = (ROOT / layout["blockdata_filepath"]).read_bytes()
    walkable = {(x, y) for y in range(h) for x in range(w)
                if struct.unpack_from("<H", raw, 2*(y*w+x))[0] & 0xFC00 == 0x3000}
    spots = {(o["x"], o["y"]) for o in caster}
    require(len(spots) == 2 and spots <= walkable, "Mt. Pyre leaders must stand on two reachable floor spots")
    stairs = {(e["x"],e["y"]) for e in m["warp_events"]}
    pending, seen = {(23,30)}, set()
    while pending:
        x,y = pending.pop()
        if (x,y) not in walkable or (x,y) in spots or (x,y) in seen:
            continue
        seen.add((x,y))
        pending.update({(x-1,y),(x+1,y),(x,y-1),(x,y+1)}-seen)
    require(stairs <= seen and all(seen & {(x-1,y),(x+1,y),(x,y-1),(x,y+1)} for x,y in spots),
            "Mt. Pyre C17 blocks an exit or an interaction")


check_log()
check_plaque()
check_text()
check_state_contract()
check_summit()
check_c17()
party = read("src/data/trainers.party").split("=== TRAINER_TAKAO ===\n", 1)[1].split("\n=== ", 1)[0]
require(party.count("Fightinium Z") == 1 and "Machamp @ Fightinium Z\nLevel: 50" in party
        and "- Cross Chop" in party, "Takao must have one compatible Z-Move user")
require("TRAINER_TAKAO" in map_script("DewfordTown_Gym"), "Takao's native trainer is no longer connected")
print("PASS: 256 mission-log states, dialogue widths, stair access, and genuine-win handoff source checks")
