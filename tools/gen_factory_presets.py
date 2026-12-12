#!/usr/bin/env python3
"""Ubah file presets/*.jnpreset menjadi tabel preset pabrik (Source/FactoryPresetsDI.inc).

Jalankan setelah Tests/MakePresets membuat ulang file preset:
    python3 tools/gen_factory_presets.py
"""
import os
import xml.etree.ElementTree as ET

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# Urutan & kategori di menu preset (nama file tanpa .jnpreset)
ORDER = [
    ("Artis & Lagu", ["Metallica Lead", "Metallica Chug", "Metallica Clean",
                      "Scorpion Lead", "Scorpion Chug", "Scorpion Clean", "Acoustic Sim"]),
    ("Melayu & Indonesia", ["Lead Dangdut", "Slow Rock Melayu Lead", "Rock Kapak Rhythm",
                            "Balada Melayu Clean", "Pop Yeh-Yeh Twang",
                            "Ari Lasso Clean", "Ari Lasso Crunch", "Ari Lasso Lead",
                            "Suling Lead"]),
]

def fmt(v):
    v = float(v)
    s = ("%.4f" % v).rstrip("0")
    s = s + "0" if s.endswith(".") else s
    return ("0.0" if s == "-0.0" else s) + "f"

out = ["// File ini DIBUAT OTOMATIS oleh tools/gen_factory_presets.py dari presets/*.jnpreset.",
       "// Jangan diedit manual: ubah Tests/MakePresets.cpp lalu jalankan ulang generatornya.", ""]
for category, names in ORDER:
    for name in names:
        root = ET.parse(os.path.join(ROOT, "presets", name + ".jnpreset")).getroot()
        vals = [(p.get("id"), p.get("value")) for p in root.findall("PARAM") if p.get("id") != "bypass"]
        body = ", ".join('{ "%s", %s }' % (i, fmt(v)) for i, v in vals)
        out.append('{ "%s", "%s", { %s } },' % (name, category, body))

with open(os.path.join(ROOT, "Source", "FactoryPresetsDI.inc"), "w") as f:
    f.write("\n".join(out) + "\n")
print("OK:", sum(len(n) for _, n in ORDER), "preset")
