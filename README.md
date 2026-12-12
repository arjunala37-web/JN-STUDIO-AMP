# JN STUDIO AMP

Plugin amp & efek gitar (VST3 / AU) untuk **Rock, Pop Punk dan Metal**. Dibuat dengan JUCE (C++), berjalan di macOS (Apple Silicon & Intel) dan bisa dipakai di Cubase.

![Tampilan](docs/screenshot-amp.png)

## Fitur

| Modul | Kontrol |
|---|---|
| **Amp** (4 tipe: JN Clean, British Drive, Pop Punk Hi-Gain, Modern Metal) | Gain, Bass, Middle, Treble, Presence, Master, ON/OFF |
| **Pedal** (rantai sinyal) | COMP, OD, DIST, CHORUS, DELAY, REVERB. Klik footswitch = ON/OFF, klik badan pedal = buka pengaturan |
| **Noise Gate** | Threshold (halaman Pedals) |
| **EQ** | 5-band grafis (100 Hz s/d 5 kHz) |
| **Cabinet** | 4 model kabinet, Mic 1 / Mic 2 (SM57, R121, MD421, U87), Mix, Room |
| **IR Loader** | Muat file IR kabinet `.wav` |
| **Header** | A/B compare (+ salin A ke B), preset pabrik + preset user (simpan/hapus), Undo/Redo, Pengaturan, Power (bypass) |
| **Tuner** | Tuner kromatik (YIN), referensi A4 430 s/d 450 Hz, mute output saat stem |
| **MIDI** | Program Change = pilih preset, CC80 = preset berikutnya, CC81 = sebelumnya, CC82 = A/B |
| **Output** | Volume + meter level |

Distorsi diproses dengan oversampling supaya tidak kasar: **High** (4x), **Eco** (2x, CPU sekitar 40% lebih ringan), atau **Auto** (Eco saat main/rekam, High saat export offline). Pilih di menu Pengaturan (ikon gear). Jendela plugin bisa diubah ukurannya (70% s/d 150%).

### Preset pabrik (25)
- **JN Studio:** Clean Shimmer, Classic Rock Crunch, Pop Punk Rhythm, Pop Punk Lead, Metal Chug, Metal Lead, Dirty Pedal Rock
- **Artis & Lagu:** Seize the Day Lead, So Far Away Clean, Metallica Lead/Chug/Clean, Scorpion Lead/Chug/Clean, Acoustic Sim
- **Melayu & Indonesia:** Lead Dangdut, Slow Rock Melayu Lead, Rock Kapak Rhythm, Balada Melayu Clean, Pop Yeh-Yeh Twang, Ari Lasso Clean/Crunch/Lead, Suling Lead

Preset kategori Artis dan Melayu disetel dari rekaman DI Squier 60s (single-coil): pickup bridge untuk lead/rhythm, pickup neck untuk clean. Contoh suaranya ada di `docs/contoh-suara/`.
Untuk menambah preset baru dari DI: ubah `Tests/MakePresets.cpp`, jalankan, lalu `python3 tools/gen_factory_presets.py`.
Preset user disimpan di `~/Documents/JN STUDIO AMP/Presets`.

## Build untuk Mac lewat GitHub (tanpa install apa pun)

1. Upload/push repo ini ke GitHub.
2. Buka tab **Actions** -> workflow **Build macOS (VST3 + AU)** berjalan otomatis (sekitar 10 menit).
3. Setelah hijau, unduh artifact **JN-STUDIO-AMP-macOS**, ekstrak, lalu ekstrak lagi `JN-STUDIO-AMP-macOS.zip` di dalamnya.
4. Ikuti `INSTALL-MAC.txt`.

Untuk membuat Release yang bisa diunduh langsung: buat tag, misalnya `git tag v1.0.0 && git push --tags`.

## Build manual di Mac

Butuh Xcode Command Line Tools (`xcode-select --install`) dan CMake (`brew install cmake`).

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"
cmake --build build --config Release --target JNStudioAmp_VST3 -j 8
cp -R "build/JNStudioAmp_artefacts/Release/VST3/JN STUDIO AMP.vst3" ~/Library/Audio/Plug-Ins/VST3/
```

## Struktur kode

```
Source/
  DSP/AmpChain.*        Gate, compressor, OD, DIST, preamp, tone stack, EQ, kabinet + mic, IR
  PluginProcessor.*     Parameter, preset, chorus, delay, reverb, room, output, bypass
  PluginEditor.*        Halaman Amp & modul, pedalboard, panel kabinet, header
  UI/JNLookAndFeel.*    Kenop, combo, ikon, logo, gambar vektor
  UI/Widgets.*          Pedal, saklar, meter, sidebar, preset selector
Tests/                  Uji offline (render UI + cek audio), opsional: -DJN_BUILD_TESTS=ON
```

> Catatan lisensi: JUCE dipakai di bawah lisensi AGPLv3 / JUCE Personal. Untuk distribusi komersial, cek ketentuan lisensi JUCE.
