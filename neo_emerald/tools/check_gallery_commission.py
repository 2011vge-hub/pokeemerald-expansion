#!/usr/bin/env python3
"""Source contracts for the existing Lilycove gallery commission, without new IDs."""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]
src = (ROOT / "data/maps/LilycoveCity_LilycoveMuseum_2F/scripts.inc").read_text()

def body(name):
    rx = re.compile(r"^" + re.escape(name) + r":{1,2}\s*$", re.M)
    found = rx.search(src)
    assert found, name
    tail = src[found.end():]
    return re.split(r"^\w+:{1,2}\s*$", tail, maxsplit=1, flags=re.M)[0]

p = "LilycoveCity_LilycoveMuseum_2F_EventScript_"
curator = body(p + "Curator")
assert "goto_if_set FLAG_RECEIVED_GLASS_ORNAMENT, " + p + "ReceivedGlassOrnament" in curator
assert "specialvar VAR_0x8004, CountPlayerMuseumPaintings" in curator
assert "goto_if_eq VAR_0x8004, 5, " + p + "ThankPlayer" in curator
progress = body(p + "AddedPainting")
assert "buffernumberstring STR_VAR_1, VAR_0x8004" in progress
assert "msgbox NeoArtMuseum_GalleryCommission, MSGBOX_DEFAULT" in progress
assert "releaseall" in progress and "end" in progress
assert not re.search(r"\b(?:setflag|giveitem|givedecoration|addvar)\b", progress)
award = body(p + "GiveGlassOrnament")
assert award.index("givedecoration DECOR_GLASS_ORNAMENT") < award.index("goto_if_eq VAR_RESULT, FALSE, " + p + "NoRoomForGlassOrnament") < award.index("setflag FLAG_RECEIVED_GLASS_ORNAMENT")
assert len(re.findall(r"^\s*setflag FLAG_RECEIVED_GLASS_ORNAMENT\s*$", src, re.M)) == 1
for suffix in ("GiveGlassOrnament", "NoRoomForGlassOrnament", "ReceivedGlassOrnament"):
    assert "releaseall" in body(p + suffix)
assert "GALLERY COMMISSION: {STR_VAR_1}/5." in src
print("PASS museum commission counts native paintings, retries full inventory, and pays one existing ornament once")
