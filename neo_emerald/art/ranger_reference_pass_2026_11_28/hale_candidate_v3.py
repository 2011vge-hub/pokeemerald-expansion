#!/usr/bin/env python3
"""Materialize Hale v3 candidate, hand drawn from approved reference.
Not called by the build. Visual approval required before runtime replacement.
Native order: south, north, west, south steps, north steps, west steps.
East is mirrored by engine. Runtime palette must be replaced together with art.
Rejected v2 remains disabled. Battle and special poses are separate.
"""
from pathlib import Path
from io import BytesIO
import base64, hashlib
from PIL import Image
raw=base64.b64decode("iVBORw0KGgoAAAANSUhEUgAAAJAAAAAgBAMAAAAPouz+AAAAMFBMVEUA/wAhHSs8NURlW26ThZaudFntuIn/2qgkLEU9SWVkdY6lTyvmijj/wXG4sK0WFyK5RP4AAAAAAXRSTlMAQObYZgAAAmdJREFUeJztlT9rU1Echp9zkkhd9Jx2KFKUqtSxpYUOLtLSVaSLQRBLv0Fxc7STYycXcehcqFShkyGxix3aIR9A2kgdGlq8J3UpFfk53HPun1MvODp4IDy87/sk4XIvCfw/f3OUKRP7577KwwIaLNMmjSmVqdlirmLwUmrU3ZEftw05h6enZoq5isFLqRk2U1Kz5JzWblDMVQxeyroad4JAICQGsckg6qs856mlJwKYQGVIAOK+ygvUysihA6eMKMBJ8v0rOAp9aY+9QC3Jt+aDxCGJAnFQbz5yGPK+vMdeoKb20HxeEADBCWoOA4nL+miPvUCt5l/zxM6j5pyCebgBIglZH+2xF6jhJef+CRWAc64sJI68j/bY89TSSZCkg3ySxNFB3jkhgayP99jz1Jx2Dg5bDhL/Om27UwdZH++XPE/Unm0ZQO199GztlPt4j73WDqAZa7/ovgfG2gfdVYD2lyEDhb68x56nVpuNkV9XDWqz8fjZfQM3GajnUOhLe+wFataNk31gnTeyD3B9uT0OrJsz2XXIojnL9l2HLEaep0Yulv09NQAcdXtpvnhapt8Dzwfps3AEPUDLVv2DPXHIlmmqEwfgdA9kq75tHUB9O9sdQPBqXd0DGHQB6vTPlrkD9B2NNYB7szMTkPfRHniiU4/G7MwE1OHn22tAgRt9V8pVDN5G34EGXvmrDQy/6XF/yRs1ua9BoYCcrJhSruDo0Ir/wpW19IMmmQRyTvnbMskSAEvZXso11x/3fnrUsT02Bd5aHVv1ffpvY1XYi1kdm6z3V2CxpkBrwhsIJ+zFrCwq7v+t8xsd5eLZtktUfAAAAABJRU5ErkJggg==",validate=True)
assert hashlib.sha256(raw).hexdigest()=="c367133990c808fa62b5a1bbfee755fe4ba45f9b3b644d33a00ff60a9b7de4fd"
with Image.open(BytesIO(raw)) as im:
    im.load()
    assert im.mode=="P" and im.size==(144,32) and im.info.get("transparency")==0
    assert max(im.getdata())<16
    colors=im.getpalette()[:48]
out=Path(__file__).resolve().parent/"candidates"
out.mkdir(exist_ok=True)
(out/"hale_native_candidate_v3.png").write_bytes(raw)
(out/"hale_native_candidate_v3.pal").write_text("JASC-PAL\n0100\n16\n"+"".join(" ".join(map(str,colors[i:i+3]))+"\n" for i in range(0,48,3)))
print("Hale v3 candidate generated; not installed.")
