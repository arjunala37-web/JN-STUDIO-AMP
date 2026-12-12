// Membuat file .jnpreset + contoh audio dari rekaman DI.
// MakePresets <DI.wav> <folder preset> <folder audio>
#include <juce_audio_utils/juce_audio_utils.h>
#include "../Source/PluginProcessor.h"

namespace
{
struct Def
{
    const char* name;
    double start, end;       // bagian rekaman DI (detik)
    float targetPeakDb;      // level puncak yang dituju
    std::vector<std::pair<const char*, float>> values;
};

// Semua preset disetel untuk Squier 60s single-coil:
// low-mid ditebalkan (EQ 400/800 Hz), 5 kHz ditekan, gate sesuai dengung 50 Hz.
const std::vector<Def> defs {
    { "Metallica Lead", 57.0, 88.5, -6.0f,
      { { "ampType", 3 }, { "gain", 7.5f }, { "bass", 5.5f }, { "mid", 6.5f }, { "treble", 6.0f }, { "presence", 6.0f },
        { "master", 4.0f }, { "gate", -50 },
        { "odOn", 1 }, { "odDrive", 0.1f }, { "odTone", 0.55f }, { "odLevel", 5.0f },
        { "eqOn", 1 }, { "eq100", 0.0f }, { "eq400", 1.5f }, { "eq800", 3.0f }, { "eq2k", 1.5f }, { "eq5k", -2.5f },
        { "cabType", 0 }, { "mic1", 0 }, { "mic2", 1 }, { "micMix", 25 }, { "room", 15 },
        { "delayOn", 1 }, { "delayTime", 420 }, { "delayFeedback", 0.25f }, { "delayMix", 0.15f },
        { "reverbOn", 1 }, { "reverbSize", 0.5f }, { "reverbMix", 0.15f } } },

    { "Metallica Chug", 28.5, 56.0, -6.0f,
      { { "ampType", 3 }, { "gain", 7.5f }, { "bass", 7.0f }, { "mid", 2.5f }, { "treble", 5.5f }, { "presence", 5.5f },
        { "master", 5.0f }, { "gate", -48 },
        { "odOn", 1 }, { "odDrive", 0.0f }, { "odTone", 0.5f }, { "odLevel", 6.0f },
        { "eqOn", 1 }, { "eq100", 2.0f }, { "eq400", 1.0f }, { "eq800", -2.0f }, { "eq2k", -1.5f }, { "eq5k", -3.0f },
        { "cabType", 0 }, { "mic1", 0 }, { "mic2", 2 }, { "micMix", 40 }, { "room", 10 } } },

    { "Metallica Clean", 90.0, 127.5, -6.0f,
      { { "ampType", 0 }, { "gain", 3.0f }, { "bass", 5.0f }, { "mid", 5.0f }, { "treble", 6.0f }, { "presence", 5.5f },
        { "master", 7.0f }, { "gate", -58 },
        { "compOn", 1 }, { "compSustain", 3.5f }, { "compLevel", 0.0f },
        { "eqOn", 1 }, { "eq100", -1.5f }, { "eq400", -0.5f }, { "eq800", 0.0f }, { "eq2k", 1.0f }, { "eq5k", 1.5f },
        { "cabType", 0 }, { "mic1", 3 }, { "mic2", 0 }, { "micMix", 40 }, { "room", 20 },
        { "reverbOn", 1 }, { "reverbSize", 0.55f }, { "reverbMix", 0.22f } } },

    { "Scorpion Lead", 57.0, 88.5, -6.0f,
      { { "ampType", 1 }, { "gain", 8.0f }, { "bass", 5.0f }, { "mid", 7.5f }, { "treble", 6.0f }, { "presence", 6.0f },
        { "master", 5.0f }, { "gate", -55 },
        { "odOn", 1 }, { "odDrive", 0.35f }, { "odTone", 0.5f }, { "odLevel", 4.0f },
        { "eqOn", 1 }, { "eq100", 0.0f }, { "eq400", 2.0f }, { "eq800", 2.0f }, { "eq2k", 1.0f }, { "eq5k", -2.0f },
        { "cabType", 1 }, { "mic1", 0 }, { "mic2", 1 }, { "micMix", 40 }, { "room", 20 },
        { "delayOn", 1 }, { "delayTime", 450 }, { "delayFeedback", 0.35f }, { "delayMix", 0.25f },
        { "reverbOn", 1 }, { "reverbSize", 0.7f }, { "reverbMix", 0.22f } } },

    { "Scorpion Chug", 28.5, 56.0, -6.0f,
      { { "ampType", 1 }, { "gain", 7.5f }, { "bass", 5.5f }, { "mid", 6.5f }, { "treble", 6.5f }, { "presence", 6.0f },
        { "master", 5.0f }, { "gate", -55 },
        { "odOn", 1 }, { "odDrive", 0.15f }, { "odTone", 0.55f }, { "odLevel", 4.0f },
        { "eqOn", 1 }, { "eq100", 0.0f }, { "eq400", 1.5f }, { "eq800", 1.0f }, { "eq2k", 0.0f }, { "eq5k", -1.5f },
        { "cabType", 1 }, { "mic1", 0 }, { "mic2", 2 }, { "micMix", 30 }, { "room", 15 } } },

    { "Scorpion Clean", 90.0, 127.5, -6.0f,
      { { "ampType", 0 }, { "gain", 2.5f }, { "bass", 4.5f }, { "mid", 5.0f }, { "treble", 6.5f }, { "presence", 6.0f },
        { "master", 7.0f }, { "gate", -56 },
        { "compOn", 1 }, { "compSustain", 4.5f }, { "compLevel", 0.0f },
        { "eqOn", 1 }, { "eq100", -2.0f }, { "eq400", -1.0f }, { "eq800", 0.0f }, { "eq2k", 1.5f }, { "eq5k", 2.0f },
        { "cabType", 2 }, { "mic1", 3 }, { "mic2", 1 }, { "micMix", 30 }, { "room", 25 },
        { "chorusOn", 1 }, { "chorusRate", 0.5f }, { "chorusDepth", 0.45f }, { "chorusMix", 0.4f },
        { "delayOn", 1 }, { "delayTime", 350 }, { "delayFeedback", 0.3f }, { "delayMix", 0.18f },
        { "reverbOn", 1 }, { "reverbSize", 0.75f }, { "reverbMix", 0.3f } } },

    // Simulasi akustik: kabinet OFF, amp clean hampir tanpa gain sebagai EQ tambahan
    { "Acoustic Sim", 90.0, 127.5, -6.0f,
      { { "ampOn", 1 }, { "ampType", 0 }, { "gain", 0.5f }, { "bass", 3.0f }, { "mid", 2.0f }, { "treble", 9.0f },
        { "presence", 9.0f }, { "master", 7.0f }, { "cabOn", 0 }, { "gate", -58 },
        { "compOn", 1 }, { "compSustain", 5.0f }, { "compLevel", 0.0f },
        { "eqOn", 1 }, { "eq100", 1.0f }, { "eq400", -5.0f }, { "eq800", -4.0f }, { "eq2k", 4.0f }, { "eq5k", 10.0f },
        { "chorusOn", 1 }, { "chorusRate", 0.3f }, { "chorusDepth", 0.15f }, { "chorusMix", 0.2f },
        { "reverbOn", 1 }, { "reverbSize", 0.35f }, { "reverbMix", 0.2f } } },

    { "Lead Dangdut", 57.0, 88.5, -6.0f,
      { { "ampType", 1 }, { "gain", 6.0f }, { "bass", 4.0f }, { "mid", 7.0f }, { "treble", 7.0f }, { "presence", 6.5f },
        { "master", 5.5f }, { "gate", -55 },
        { "compOn", 1 }, { "compSustain", 3.0f }, { "compLevel", 0.0f },
        { "odOn", 1 }, { "odDrive", 0.5f }, { "odTone", 0.65f }, { "odLevel", 3.0f },
        { "eqOn", 1 }, { "eq100", -2.0f }, { "eq400", 0.0f }, { "eq800", 2.0f }, { "eq2k", 3.0f }, { "eq5k", 0.0f },
        { "cabType", 1 }, { "mic1", 0 }, { "mic2", 3 }, { "micMix", 30 }, { "room", 20 },
        { "delayOn", 1 }, { "delayTime", 300 }, { "delayFeedback", 0.4f }, { "delayMix", 0.3f },
        { "reverbOn", 1 }, { "reverbSize", 0.6f }, { "reverbMix", 0.2f } } },

    // ===== Malaysia / Melayu =====
    { "Slow Rock Melayu Lead", 57.0, 88.5, -6.0f,
      { { "ampType", 1 }, { "gain", 7.5f }, { "bass", 5.0f }, { "mid", 7.5f }, { "treble", 5.5f }, { "presence", 5.5f },
        { "master", 4.0f }, { "gate", -55 },
        { "odOn", 1 }, { "odDrive", 0.3f }, { "odTone", 0.5f }, { "odLevel", 4.0f },
        { "eqOn", 1 }, { "eq100", 0.0f }, { "eq400", 2.0f }, { "eq800", 2.5f }, { "eq2k", 0.5f }, { "eq5k", -3.0f },
        { "cabType", 1 }, { "mic1", 0 }, { "mic2", 1 }, { "micMix", 45 }, { "room", 20 },
        { "delayOn", 1 }, { "delayTime", 480 }, { "delayFeedback", 0.4f }, { "delayMix", 0.28f },
        { "reverbOn", 1 }, { "reverbSize", 0.8f }, { "reverbMix", 0.28f } } },

    { "Rock Kapak Rhythm", 28.5, 56.0, -6.0f,
      { { "ampType", 2 }, { "gain", 6.5f }, { "bass", 6.0f }, { "mid", 6.0f }, { "treble", 6.5f }, { "presence", 6.0f },
        { "master", 5.0f }, { "gate", -52 },
        { "odOn", 1 }, { "odDrive", 0.1f }, { "odTone", 0.55f }, { "odLevel", 5.0f },
        { "eqOn", 1 }, { "eq100", 1.0f }, { "eq400", 1.5f }, { "eq800", 0.5f }, { "eq2k", 0.0f }, { "eq5k", -2.0f },
        { "cabType", 1 }, { "mic1", 0 }, { "mic2", 2 }, { "micMix", 35 }, { "room", 15 },
        { "reverbOn", 1 }, { "reverbSize", 0.3f }, { "reverbMix", 0.08f } } },

    { "Balada Melayu Clean", 90.0, 127.5, -6.0f,
      { { "ampType", 0 }, { "gain", 3.0f }, { "bass", 4.5f }, { "mid", 5.0f }, { "treble", 6.5f }, { "presence", 6.0f },
        { "master", 7.0f }, { "gate", -56 },
        { "compOn", 1 }, { "compSustain", 4.5f }, { "compLevel", 0.0f },
        { "eqOn", 1 }, { "eq100", -2.0f }, { "eq400", -1.0f }, { "eq800", 0.0f }, { "eq2k", 1.5f }, { "eq5k", 2.0f },
        { "cabType", 2 }, { "mic1", 3 }, { "mic2", 1 }, { "micMix", 30 }, { "room", 25 },
        { "chorusOn", 1 }, { "chorusRate", 0.4f }, { "chorusDepth", 0.4f }, { "chorusMix", 0.38f },
        { "delayOn", 1 }, { "delayTime", 420 }, { "delayFeedback", 0.3f }, { "delayMix", 0.2f },
        { "reverbOn", 1 }, { "reverbSize", 0.8f }, { "reverbMix", 0.32f } } },

    { "Pop Yeh-Yeh Twang", 57.0, 88.5, -6.0f,
      { { "ampType", 0 }, { "gain", 2.0f }, { "bass", 4.0f }, { "mid", 4.0f }, { "treble", 7.5f }, { "presence", 7.0f },
        { "master", 7.0f }, { "gate", -58 },
        { "compOn", 1 }, { "compSustain", 3.0f }, { "compLevel", 0.0f },
        { "eqOn", 1 }, { "eq100", -1.0f }, { "eq400", -2.0f }, { "eq800", 0.0f }, { "eq2k", 2.0f }, { "eq5k", 3.0f },
        { "cabType", 3 }, { "mic1", 0 }, { "mic2", 3 }, { "micMix", 30 }, { "room", 15 },
        { "delayOn", 1 }, { "delayTime", 110 }, { "delayFeedback", 0.15f }, { "delayMix", 0.3f },
        { "reverbOn", 1 }, { "reverbSize", 0.5f }, { "reverbMix", 0.25f } } },

    // ===== Ari Lasso =====
    { "Ari Lasso Clean", 90.0, 127.5, -6.0f,
      { { "ampType", 0 }, { "gain", 3.5f }, { "bass", 5.0f }, { "mid", 5.5f }, { "treble", 6.0f }, { "presence", 5.5f },
        { "master", 7.0f }, { "gate", -57 },
        { "compOn", 1 }, { "compSustain", 4.0f }, { "compLevel", 0.0f },
        { "eqOn", 1 }, { "eq100", -1.5f }, { "eq400", -0.5f }, { "eq800", 0.0f }, { "eq2k", 1.0f }, { "eq5k", 1.5f },
        { "cabType", 2 }, { "mic1", 3 }, { "mic2", 0 }, { "micMix", 40 }, { "room", 20 },
        { "chorusOn", 1 }, { "chorusRate", 0.8f }, { "chorusDepth", 0.3f }, { "chorusMix", 0.3f },
        { "delayOn", 1 }, { "delayTime", 400 }, { "delayFeedback", 0.28f }, { "delayMix", 0.18f },
        { "reverbOn", 1 }, { "reverbSize", 0.65f }, { "reverbMix", 0.25f } } },

    { "Ari Lasso Crunch", 28.5, 56.0, -6.0f,
      { { "ampType", 1 }, { "gain", 5.5f }, { "bass", 5.5f }, { "mid", 6.0f }, { "treble", 6.0f }, { "presence", 5.5f },
        { "master", 6.0f }, { "gate", -58 },
        { "odOn", 1 }, { "odDrive", 0.25f }, { "odTone", 0.5f }, { "odLevel", 2.0f },
        { "eqOn", 1 }, { "eq100", 0.0f }, { "eq400", 1.5f }, { "eq800", 1.0f }, { "eq2k", 0.0f }, { "eq5k", -1.5f },
        { "cabType", 1 }, { "mic1", 0 }, { "mic2", 1 }, { "micMix", 35 }, { "room", 15 },
        { "reverbOn", 1 }, { "reverbSize", 0.4f }, { "reverbMix", 0.1f } } },

    { "Ari Lasso Lead", 57.0, 88.5, -6.0f,
      { { "ampType", 1 }, { "gain", 7.0f }, { "bass", 5.0f }, { "mid", 7.0f }, { "treble", 6.0f }, { "presence", 6.0f },
        { "master", 4.5f }, { "gate", -55 },
        { "odOn", 1 }, { "odDrive", 0.2f }, { "odTone", 0.55f }, { "odLevel", 4.0f },
        { "eqOn", 1 }, { "eq100", 0.0f }, { "eq400", 1.5f }, { "eq800", 2.0f }, { "eq2k", 1.0f }, { "eq5k", -2.0f },
        { "cabType", 0 }, { "mic1", 0 }, { "mic2", 1 }, { "micMix", 30 }, { "room", 15 },
        { "delayOn", 1 }, { "delayTime", 380 }, { "delayFeedback", 0.35f }, { "delayMix", 0.22f },
        { "reverbOn", 1 }, { "reverbSize", 0.65f }, { "reverbMix", 0.2f } } },

    // Suara suling dari pickup bridge: amp British gain sedang (tanpa pedal OD) + compressor
    // sustain penuh supaya nada panjang dan rata. Semua harmonik atas dibuang (treble/presence 0,
    // EQ 2k/5k -12 dB, 800 Hz -3 dB, mic pita R121, kabinet 1x12) sehingga tersisa nada dasar
    // yang bulat. Chorus 5 Hz tipis = getaran seperti vibrato tiupan.
    { "Suling Lead", 57.0, 88.5, -6.0f,
      { { "ampType", 1 }, { "gain", 5.0f }, { "bass", 4.0f }, { "mid", 6.0f }, { "treble", 0.0f }, { "presence", 0.0f },
        { "master", 6.0f }, { "gate", -55 },
        { "compOn", 1 }, { "compSustain", 10.0f }, { "compLevel", 0.0f },
        { "eqOn", 1 }, { "eq100", -6.0f }, { "eq400", 3.0f }, { "eq800", -3.0f }, { "eq2k", -12.0f }, { "eq5k", -12.0f },
        { "cabType", 3 }, { "mic1", 1 }, { "mic2", 1 }, { "micMix", 0 }, { "room", 25 },
        { "chorusOn", 1 }, { "chorusRate", 5.0f }, { "chorusDepth", 0.12f }, { "chorusMix", 0.6f },
        { "delayOn", 1 }, { "delayTime", 350 }, { "delayFeedback", 0.25f }, { "delayMix", 0.18f },
        { "reverbOn", 1 }, { "reverbSize", 0.75f }, { "reverbMix", 0.3f } } },
};

bool ampOff (const Def& d);
const char* calibId (const Def& d);

void applyPreset (JNStudioAmpProcessor& p, const Def& d, float master)
{
    for (auto* param : p.getParameters())
        if (auto* r = dynamic_cast<juce::RangedAudioParameter*> (param))
            r->setValueNotifyingHost (r->getDefaultValue());
    for (auto& [id, v] : d.values)
        if (auto* param = p.apvts.getParameter (id))
            param->setValueNotifyingHost (param->convertTo0to1 (juce::String (id) == calibId (d) ? master : v));
}

bool ampOff (const Def& d)
{
    for (auto& [id, v] : d.values)
        if (juce::String (id) == "ampOn") return v < 0.5f;
    return false;
}
const char* calibId (const Def& d) { return ampOff (d) ? "output" : "master"; }

float masterOf (const Def& d)
{
    for (auto& [id, v] : d.values)
        if (juce::String (id) == calibId (d)) return v;
    return ampOff (d) ? -3.0f : 7.0f;
}

// Proses bagian DI; kembalikan puncak (dBFS) setelah 0,5 detik pertama
float render (const Def& d, float master, const juce::AudioBuffer<float>& in, double sr, juce::AudioBuffer<float>& out)
{
    JNStudioAmpProcessor proc;
    applyPreset (proc, d, master);
    proc.setPlayConfigDetails (2, 2, sr, 512);
    proc.prepareToPlay (sr, 512);

    const int len = in.getNumSamples(), tail = (int) (sr * 2.5);
    out.setSize (2, len + tail);
    out.clear();
    juce::AudioBuffer<float> block (2, 512);
    juce::MidiBuffer midi;
    for (int pos = 0; pos < len + tail; pos += 512)
    {
        const int n = juce::jmin (512, len + tail - pos);
        block.setSize (2, n, false, false, true);
        block.clear();
        if (pos < len)
            for (int ch = 0; ch < 2; ++ch)
                block.copyFrom (ch, 0, in, 0, pos, juce::jmin (n, len - pos));
        proc.processBlock (block, midi);
        for (int ch = 0; ch < 2; ++ch) out.copyFrom (ch, pos, block, ch, 0, n);
    }
    const int skip = (int) (sr * 0.5);
    return juce::Decibels::gainToDecibels (out.getMagnitude (skip, out.getNumSamples() - skip));
}
} // namespace

int main (int argc, char** argv)
{
    if (argc < 4) { std::printf ("usage: MakePresets DI.wav presetDir audioDir\n"); return 1; }
    juce::ScopedJuceInitialiser_GUI init;
    juce::AudioFormatManager fm; fm.registerBasicFormats();
    std::unique_ptr<juce::AudioFormatReader> reader (fm.createReaderFor (juce::File (argv[1])));
    if (! reader) return 1;
    const double sr = reader->sampleRate;
    const juce::File presetDir (argv[2]), audioDir (argv[3]);
    presetDir.createDirectory(); audioDir.createDirectory();

    for (const auto& d : defs)
    {
        const auto start = (juce::int64) (d.start * sr);
        const int len = (int) ((d.end - d.start) * sr);
        juce::AudioBuffer<float> in (1, len), out;
        reader->read (&in, 0, len, start, true, false);

        // Kalibrasi level: atur master supaya puncak = target
        float master = masterOf (d);
        float peak = render (d, master, in, sr, out);
        for (int it = 0; it < 3 && std::abs (peak - d.targetPeakDb) > 0.5f; ++it)
        {
            master = ampOff (d) ? juce::jlimit (-24.0f, 12.0f, master + (d.targetPeakDb - peak))
                                : juce::jlimit (0.0f, 10.0f, master + (d.targetPeakDb - peak) / 3.6f);
            master = std::round (master * 10.0f) / 10.0f;
            peak = render (d, master, in, sr, out);
        }

        // Simpan file preset (format sama dengan tombol simpan di plugin)
        JNStudioAmpProcessor proc;
        applyPreset (proc, d, master);
        auto state = proc.apvts.copyState();
        state.setProperty ("irPath", "", nullptr);
        const auto presetFile = presetDir.getChildFile (juce::String (d.name) + ".jnpreset");
        presetFile.deleteFile();
        state.createXml()->writeTo (presetFile);

        const auto wavFile = audioDir.getChildFile (juce::String (d.name) + ".wav");
        wavFile.deleteFile();
        juce::WavAudioFormat wav;
        std::unique_ptr<juce::AudioFormatWriter> w (wav.createWriterFor (new juce::FileOutputStream (wavFile), sr, 2, 24, {}, 0));
        w->writeFromAudioSampleBuffer (out, 0, out.getNumSamples());

        std::printf ("%-16s %s %.1f  peak %5.1f dBFS\n", d.name, calibId (d), master, peak);
    }
    return 0;
}
