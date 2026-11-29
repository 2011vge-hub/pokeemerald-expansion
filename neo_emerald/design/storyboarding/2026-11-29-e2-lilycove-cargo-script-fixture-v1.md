# E2 — Lilycove: Cargo Before Credentials
Future campaign only; not a Build 26 gate. Draft, not compiled. Sources read from preview: data/maps/LilycoveCity/map.json blob cf53360fb26508098213aeed7f5977f6f74e446a; scripts.inc e7198660536dc2a5bf71400e71c958455abbd57c; data/maps/LilycoveCity_Harbor/scripts.inc 6127c624a79668cca8799a70c0a01f4158973e1d. E1 immutable commit 8d2f626a, encounter expansion blob 51250b9f, override 97c6b216, asset library 179f6158. Branch head not established; reconcile before applying.

## Bindings and access
City harbor warp (12,32) targets MAP_LILYCOVE_CITY_HARBOR warp 0; harbor escape warp city (12,33). Preserve indices. City west connection MAP_ROUTE121 offset 10; east MAP_ROUTE124 offset -10. Audit land access from Slateport/Mauville and Route121 toward Fortree; do not require Surf, Badge7 or game clear for E2. Existing ferry attendant checks FLAG_SYS_GAME_CLEAR: do not clear/bypass that globally; use separate authorized transport only if land route unavailable and verify reciprocal destinations. Harbor sign currently says under construction before game clear; update mission-aware text without enabling postgame tickets. Sailor2 at (32,20), elevation 3, existing LilycoveCity_EventScript_Sailor2 is a candidate contact; Woman2 (35,27) relief contact candidate. Keep original fallback dialogue and FLAG_NEO_MAY_REVEALED behavior. Existing transition hides vanilla rival/Aqua grunts; preserve; new encounter objects must use distinct audited flags. Do not reactivate legacy rival battles or Wailmer blockade. Harbor crew/cargo coordinates and collision unresolved.

## State and script draft
All FLAG_NEO_E2_* below are proposed symbolic allocations, not existing constants. E1 report symbol from previous draft likewise requires binding. Keep existing rank system; no rank award unless eligible, no rank downgrade, no duplicate reward. Assessment certification separate from actual rank promotion; report remains available if already promoted. No item needed for evidence. Rescue two crew independently before faction encounters; recover manifest only after both wins; no forced warp. Hale is assessment contact, Vex absent. Proposed faction: Neo Aqua cargo opportunists, not assumed embedded agents. Parties proposed: scout Pelipper 57, Crawdaunt 58, Lanturn 58; officer Dhelmise 59, Sharpedo 60, Kingdra 61. Use audited legal moves and smart AI; no mandatory Mega. Trainer IDs unresolved; use native trainerbattle_no_intro pattern only after allocation; win continuation sets corresponding win flag, loss does not. Keep battle objects away from exits.

~~~asm
NeoE2_Contact::
    lock
    faceplayer
    goto_if_unset FLAG_BADGE06_GET, NeoE2_NotReady
    goto_if_unset FLAG_NEO_E1_REPORTED, NeoE2_NotReady
    goto_if_set FLAG_NEO_E2_REPORTED, NeoE2_Done
    goto_if_set FLAG_NEO_E2_MANIFEST, NeoE2_Report
    setflag FLAG_NEO_E2_ACCEPTED
    msgbox NeoE2_TextBrief, MSGBOX_DEFAULT
    release
    end
NeoE2_NotReady:
    msgbox NeoE2_TextNotReady, MSGBOX_DEFAULT
    release
    end
NeoE2_Report:
    setflag FLAG_NEO_E2_REPORTED
    msgbox NeoE2_TextReport, MSGBOX_DEFAULT
    release
    end
NeoE2_Done:
    msgbox NeoE2_TextReport, MSGBOX_DEFAULT
    release
    end
NeoE2_CrewA::
    lock
    faceplayer
    goto_if_unset FLAG_NEO_E2_ACCEPTED, NeoE2_NotReady
    goto_if_set FLAG_NEO_E2_CREW_A, NeoE2_CrewDone
    setflag FLAG_NEO_E2_CREW_A
    msgbox NeoE2_TextRescue, MSGBOX_DEFAULT
    release
    end
NeoE2_CrewB::
    lock
    faceplayer
    goto_if_unset FLAG_NEO_E2_ACCEPTED, NeoE2_NotReady
    goto_if_set FLAG_NEO_E2_CREW_B, NeoE2_CrewDone
    setflag FLAG_NEO_E2_CREW_B
    msgbox NeoE2_TextRescue, MSGBOX_DEFAULT
    release
    end
NeoE2_CrewDone:
    msgbox NeoE2_TextSafe, MSGBOX_DEFAULT
    release
    end
NeoE2_Manifest::
    lock
    goto_if_unset FLAG_NEO_E2_CREW_A, NeoE2_Wait
    goto_if_unset FLAG_NEO_E2_CREW_B, NeoE2_Wait
    goto_if_unset FLAG_NEO_E2_SCOUT_WIN, NeoE2_Wait
    goto_if_unset FLAG_NEO_E2_OFFICER_WIN, NeoE2_Wait
    setflag FLAG_NEO_E2_MANIFEST
    msgbox NeoE2_TextManifest, MSGBOX_DEFAULT
    release
    end
NeoE2_Wait:
    msgbox NeoE2_TextWait, MSGBOX_DEFAULT
    release
    end
NeoE2_TextBrief:
    .string "Two crew members are stranded.\p"
    .string "Forget the cargo for now.\n"
    .string "Get those people to safety.$"
NeoE2_TextNotReady:
    .string "The harbor is busy today.$"
NeoE2_TextRescue:
    .string "Thank goodness! I can make it\n"
    .string "back to the shelter now.$"
NeoE2_TextSafe:
    .string "I'm safe now. Thank you!$"
NeoE2_TextWait:
    .string "The area isn't secure yet.$"
NeoE2_TextManifest:
    .string "The manifest lists equipment\n"
    .string "bound for FORTREE.$"
NeoE2_TextReport:
    .string "Take these findings to WINONA.\n"
    .string "She knows the forest routes.$"
~~~
Contact draft is a dispatcher; bind report to Hale and preserve sailor fallback. Crew flags set only after reachable rescue interaction; art must provide safe paths to both, no cutscene movement required. Scout requires accepted + both crew flags; officer additionally scout win. Manifest remains repeatable. Rank eligibility check and native promotion call are unresolved, separate from report; do not allocate rank flags blindly. Field Log priority: E1 report -> Lilycove contact -> missing crew count -> defeat cargo guards -> read manifest -> report to Hale -> meet Winona in Fortree. Never expose May, ritual, brothers, or embedded identities. Optional Mt Pyre remains optional.

## Acceptance fixtures
~~~json
[
 {"id":"E2-01","given":"five badges","expect":"no mission or promotion"},
 {"id":"E2-02","given":"six badges without E1 report","expect":"no E2 acceptance"},
 {"id":"E2-03","given":"E1 complete, no Surf","expect":"legitimate reachable route and return"},
 {"id":"E2-04","given":"crew B first, save reload","expect":"B remains rescued; A still available"},
 {"id":"E2-05","given":"one crew rescued","expect":"no mandatory faction battle"},
 {"id":"E2-06","given":"lose scout","expect":"both crew retained; scout retry"},
 {"id":"E2-07","given":"lose officer","expect":"scout victory retained; officer retry"},
 {"id":"E2-08","given":"both wins, full bag","expect":"manifest readable without item"},
 {"id":"E2-09","given":"report twice","expect":"one certification, no duplicate promotion"},
 {"id":"E2-10","given":"already higher rank","expect":"no downgrade; Fortree objective"},
 {"id":"E2-11","given":"pre-game-clear harbor","expect":"postgame ticket menu remains locked"},
 {"id":"E2-12","given":"imported post-Cayton save","expect":"no E2 flags or premature reveal"}
]
~~~
Assets: approved Hale and Ranger kit, native sailor/crew sprites, Neo Aqua sprites, storm debris, cargo crates, manifest interaction, safe shelter. Verify actual native indexed assets and object capacity. Next E3 Winona approach and B1 entrance; keep development focused on A–D.
