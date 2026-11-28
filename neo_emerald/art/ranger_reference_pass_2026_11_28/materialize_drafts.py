#!/usr/bin/env python3
"""Materialize indexed reference-extraction drafts. No runtime installation.
Original source: user-supplied Commander Hale and Ranger Corps sheet, 2026-11-28.
The two player boards are 3 poses, not animation strips. The female board still
requires ponytail/silhouette redraw. Hale's walking draft needs pixel cleanup.
Do not overwrite approved production artwork. Run with Pillow installed.
"""
import base64
from pathlib import Path
from io import BytesIO
from PIL import Image

DRAFTS = {
    "hale_walk_draft.png": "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",
    "player_cadet_poses_draft.png": "iVBORw0KGgoAAAANSUhEUgAAADAAAAAgBAMAAACm+uYvAAAAMFBMVEUWGyAZFh04MkFZUmOGeon41KfipG+dYUUlKj1DT3Buf5nukkGwUiO3rrDv6OBvTTvnlfsmAAAAAXRSTlMAQObYZgAAAglJREFUeNrV0s9L02EcwPH357uZW+R8HgUXlc41A/vBXBFiQVomdTStoEPECk8eRMLaQWrzJoSKHTp0iPoDMpS82CGlX9IhtAj7gTpbakH5fTZLZza//QGdOvY+vs5v+E/SXVqD9beXzJ+dU7hBFNiAKByDbKqCDsFCEqmoUuBRSylREEZhosqFuD64Q689bH7W83jnVFZC+WmPxz1pSfimcRbbWGuJz1iZakVEK/QyFv4+ppSBhNo6pSrxJ+a0plQsNVhYMORDVPvM8NverPyWXA6uRCxJDIy99+UlfbpuevpgQTS3N7V+rbs2KYHTg0Nd375nNt4cL9feh6+CATGk23tE54f342zplaLgwJGnVbZVOyrKnt/jWst78YTOcxhyH/e9HHN4vjThmekct6g+Gs/Wp+B6jS95tQ270numoeOuEVmO3ru0dLjf+OsK04Xb+o32JckEjKBbksgjG/056l0bsSkOT7Djx6yFjGh2KzD19sJtB+RO24IqB0rPZwI/mxTFi066QSG7qmKx0CRuKd+eeJcoA9eNvLoHpcD4qLu7GWRFZx0dV5RcDK76FeiKE7FjGpGyVm96+OssWpesN/Ya5MBGc+AClvPJfTK/1QbbmPY+A5zi1goAFTVFcQX4L8cMIKvBokaFBU2HCr4A/LpvRwASth0BAQ04BtA4BkQ5aeWYf9/uD4xGvCtjR/e7AAAAAElFTkSuQmCC",
    "player_support_poses_draft.png": "iVBORw0KGgoAAAANSUhEUgAAADAAAAAgBAMAAACm+uYvAAAAMFBMVEUWGyAZFh04MkFZUmOGeon41KfipG+dYUUlKj1DT3Buf5nukkGwUiO3rrDv6OBvTTvnlfsmAAAAAXRSTlMAQObYZgAAAhBJREFUeNrFkj9IlGEAxn/v61VqFu/7KV0Zen/snyTeh3dRCeFydFhUQ0QQRDeclhB4NmRDoB6BORlN5SChEQiBY9bk4JDC4ZEOueRBCkl435uC56Hn15QEBY39lmf48TzTA/8RARpw/hAetDwb7//d6G4Kg6ZElM94uRD5uLm7cTQXPXhq0qOaCZM+XLpbsN6T3hdQUhZv5pP1ogyE1hpENWkQeFgfu3+53AaROslT16CKAEnpFu++ri5Og74Fj/roXc1AwSC58yV24pqB/bwCTUnHwKCzwYiobJhIKh43LtZMFjMFp0cq1c4QjtBtxkGXjTiVM7fdeOHNgvCWs3fFkYyJYFCl0EuHCsCKmWq94bQetz175kIlNbFG+2Intm8ABzzL4etLW3gTnx4mIrEf3vbEWsjtViKUd113TYu+0fCO8KVnIVvxIF8xbHRtBoKO7F+txV2c7XTM8r3l/nGD+Qp1xshCw4dgcPjcM/AZ+SQPNKWsbbsXHWmyAta8Bl+0K6DAmquLRuaUFOG1qqt2MAvr3ydSSaAt7u7EkS65rVQLNsjY9FASZP1UpKUaIfwd463vFnYMVk1m43QWSx3zb0/mJMbfVVrVCZiyM80GnM0rbz+7BsSlF5VRBQhrVAMcOW+9VICYD1htBiAU9QP4unReI+F55kDRD/BNA5DH9GQRCAW4BtC/wqi/HO2f/ARqI75mNMQLyAAAAABJRU5ErkJggg==",
    "hale_battle_draft.png": "iVBORw0KGgoAAAANSUhEUgAAAEAAAABABAMAAABYR2ztAAAAMFBMVEUWGyAZFh04MkFZUmOGeon41KfipG+dYUUlKj1DT3Buf5nukkGwUiO3rrDv6OBvTTvnlfsmAAAAAXRSTlMAQObYZgAAAy5JREFUeNqNVF1Ik1EYfs5c+7TMneOsbFRzW8SKStOooCKjPyL6sR/6gXAYFXRRk6iuoqSggmJLKMgIrLuiCyWCQqEVRRcFJv0RpJuwUtO5s6Z+bq2dLgyy9n7VuTo/D8/7vs/znhf4x8r5/Zh7sscaMwbknA51DStHz9g709iD414zRImEIcCrqsdFugYNATk3sSlUqqy/AdiYvUvYI0XcNOeUEYOMvYtbPRlmGGKW1zzE7hfXG4Yol+4FIWef47SRDr3KPgI5sdVQBzalDRCxLca6e8Tg/rc1fzGmpeV56cZ4heE7Uy9a4mJa20IjQN15x8snl9OPbJV0FbnvLrprN/RW5X9PfCarSFbsLPfq23D96+ayX7fmMWxpbm9usNm7t1+zkiGYst8ded33QSWTW4KkUN4rH9ZDKfNkd4D0Ind8SXxmwfSm6oic5qcYvlmkqQBRy1XGJZkkm3qwIywGei1gnASkuQRiUS358PUM2u6ZLW/muponHQhqkR5SavMqIcSF2Wfcqwz6Ic0AbWRCcChqYJbJU3x+Xntn1G/kprsu4Voe6ohOMWg5M2sNS1nj043aXvHgETXYvvRGLgepw6sZizNHn1YBI2FOMhzZelvdWgCg2EeH6Bqvyx1NgH9fNQmYGAeGlyVT/i94QDNMf3+4KH18QJ7TzpI5JG5F2zasZTwFVHLSrIit3vEY/SuuLZn3TFIhgqHVy4BACshPkDnosvAq8pyB3bAw2k2tton5hQWAjwSsgObD5sdoTLFAJQUYh4aANYA8BGKkF+beQ8W8myfghZ82q7tR88XDfw6uXzpk8ifsuRLUIdrL1nzUwkQOHBatdnQ7RFaR523g3wEJLdNHtqTNI+o4wIRwniUZ2P0KUxlgMrlfNtIDhN9Z9BFQYqpO90Nm3bAEYFL63n4SIAY2lgBAQWecZvCKKg4gzcHoMaonbKsBYKVLd1NKsnv1+qQwAKEG5yOczVB4ImEbzaW89ESiLDuHY7j4k2p4V+UpmTXlmBO86iQAFJV+SomB0J8MTpdLXBr9xOpb4Z2SrBDeWKzhZ6y2IbX9VXaVQojR/5LjqeP4//UDbxERN1/OLAwAAAAASUVORK5CYII="
}
SIZES = {"hale_walk_draft.png": (144,32), "hale_battle_draft.png": (64,64),
         "player_cadet_poses_draft.png": (48,32), "player_support_poses_draft.png": (48,32)}

def main():
    out = Path(__file__).resolve().parent / "candidates"
    out.mkdir(exist_ok=True)
    for name, payload in DRAFTS.items():
        raw = base64.b64decode(payload, validate=True)
        with Image.open(BytesIO(raw)) as image:
            image.load()
            assert image.mode == "P" and image.size == SIZES[name], name
            assert image.info.get("transparency") == 0, name
            assert max(image.getdata()) < 16, name
        target = out / name
        if target.exists() and target.read_bytes() != raw:
            raise RuntimeError(f"Refusing to overwrite modified candidate: {target}")
        target.write_bytes(raw)
        print(f"{name}: {SIZES[name]}, indexed 4bpp candidate")
if __name__ == "__main__":
    main()
