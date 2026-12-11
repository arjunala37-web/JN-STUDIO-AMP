// Uji offline: render UI ke PNG dan proses audio melalui semua preset.
#include <juce_audio_utils/juce_audio_utils.h>
#include "../Source/PluginProcessor.h"
#include "../Source/PluginEditor.h"

static float runTone (JNStudioAmpProcessor& proc, double hz, int blocks, float* peakOut = nullptr)
{
    juce::AudioBuffer<float> buf (2, 256);
    juce::MidiBuffer midi;
    double phase = 0.0;
    float peak = 0.0f;
    for (int b = 0; b < blocks; ++b)
    {
        for (int i = 0; i < 256; ++i)
        {
            const float s = 0.2f * (float) (std::sin (phase) + 0.6 * std::sin (2.0 * phase) + 0.4 * std::sin (3.0 * phase) + 0.2 * std::sin (4.0 * phase));
            phase += juce::MathConstants<double>::twoPi * hz / 48000.0;
            buf.setSample (0, i, s); buf.setSample (1, i, s);
        }
        proc.processBlock (buf, midi);
        if (b > blocks / 4) peak = std::max (peak, buf.getMagnitude (0, 256));
    }
    if (peakOut) *peakOut = peak;
    return peak;
}

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI init;
    const juce::File outDir (argc > 1 ? argv[1] : ".");

    JNStudioAmpProcessor proc;
    proc.setPlayConfigDetails (2, 2, 48000.0, 256);
    proc.prepareToPlay (48000.0, 256);

    // ---- Audio test ----
    juce::AudioBuffer<float> buf (2, 256);
    juce::MidiBuffer midi;
    int failures = 0;
    for (int preset = 0; preset < proc.getNumPrograms(); ++preset)
    {
        proc.setCurrentProgram (preset);
        float peak = 0.0f, earlyPeak = 0.0f; bool bad = false;
        double phase = 0.0;
        for (int block = 0; block < 400; ++block)
        {
            for (int i = 0; i < 256; ++i)
            {
                // "senar" 110 Hz yang meluruh + harmonik, ~ -12 dBFS
                const float env = std::exp (-(float) ((block * 256 + i) % 48000) / 20000.0f);
                const float s = 0.25f * env * (float) (std::sin (phase) + 0.5 * std::sin (2.0 * phase) + 0.25 * std::sin (3.0 * phase));
                phase += juce::MathConstants<double>::twoPi * 110.0 / 48000.0;
                buf.setSample (0, i, s); buf.setSample (1, i, s);
            }
            proc.processBlock (buf, midi);
            for (int ch = 0; ch < 2; ++ch)
                for (int i = 0; i < 256; ++i)
                {
                    const float v = buf.getSample (ch, i);
                    if (! std::isfinite (v)) bad = true;
                    if (block >= 40) peak = std::max (peak, std::abs (v));
                    else earlyPeak = std::max (earlyPeak, std::abs (v));
                }
        }
        const bool fail = bad || peak > 4.0f || peak < 0.01f;
        failures += fail ? 1 : 0;
        std::printf ("%-22s early %6.2f  peak %6.2f dBFS %s\n", proc.getProgramName (preset).toRawUTF8(), juce::Decibels::gainToDecibels (earlyPeak),
                     juce::Decibels::gainToDecibels (peak), bad ? "NaN!" : (fail ? "LEVEL?" : "ok"));
    }

    // ---- Tuner ----
    {
        proc.setCurrentProgram (0);
        proc.setTunerActive (true);
        jnamp::PitchDetector det;
        std::vector<float> s (2048);
        const double notes[] { 61.74, 73.42, 82.41, 110.0, 146.83, 196.0, 246.94, 329.63, 440.0, 659.26, 987.77 };
        for (double hz : notes)
        {
            for (double detune : { 0.0, 7.0 })
            {
                const double f = hz * std::pow (2.0, detune / 1200.0);
                float outPeak = 0.0f;
                runTone (proc, f, 30, &outPeak);
                const double rate = proc.getTunerSamples (s.data(), (int) s.size());
                const auto r = det.detect (s.data(), (int) s.size(), rate);
                const auto n = jnamp::frequencyToNote (r.frequency);
                const auto ref = jnamp::frequencyToNote ((float) f);
                const bool ok = n.midi == ref.midi && std::abs (n.cents - ref.cents) < 2.0f && outPeak == 0.0f;
                failures += ok ? 0 : 1;
                std::printf ("tuner %8.2f Hz -> %8.2f Hz  midi %d (exp %d)  cents %+5.1f (exp %+5.1f)  clarity %.2f mute %s %s\n",
                             f, r.frequency, n.midi, ref.midi, n.cents, ref.cents, r.clarity, outPeak == 0.0f ? "ok" : "NO", ok ? "ok" : "FAIL");
            }
        }
        proc.setTunerActive (false);
    }

    // ---- MIDI program change / CC ----
    {
        juce::AudioBuffer<float> b (2, 256);
        juce::MidiBuffer m;
        m.addEvent (juce::MidiMessage::programChange (1, 12), 0);
        proc.processBlock (b, m);
        proc.processPendingMidiRequests();
        const bool ok1 = proc.getCurrentPresetIndex() == 12;
        m.clear();
        m.addEvent (juce::MidiMessage::controllerEvent (1, JNStudioAmpProcessor::ccNextPreset, 127), 0);
        proc.processBlock (b, m);
        proc.processPendingMidiRequests();
        const bool ok2 = proc.getCurrentPresetIndex() == 13;
        m.clear();
        m.addEvent (juce::MidiMessage::controllerEvent (1, JNStudioAmpProcessor::ccPrevPreset, 127), 0);
        m.addEvent (juce::MidiMessage::controllerEvent (1, JNStudioAmpProcessor::ccPrevPreset, 0), 10);   // lepas: diabaikan
        proc.processBlock (b, m);
        proc.processPendingMidiRequests();
        const bool ok3 = proc.getCurrentPresetIndex() == 12;
        std::printf ("MIDI PC12 -> %s (%s), CC next %s, CC prev %s\n", proc.getCurrentPresetName().toRawUTF8(),
                     ok1 ? "ok" : "FAIL", ok2 ? "ok" : "FAIL", ok3 ? "ok" : "FAIL");
        failures += (ok1 && ok2 && ok3) ? 0 : 1;
    }

    // ---- A/B ----
    {
        proc.setCurrentProgram (0);
        const float gainA = proc.apvts.getRawParameterValue ("gain")->load();
        proc.switchToSlot (1);                         // B = salinan A
        proc.setCurrentProgram (5);                    // ubah B
        const float gainB = proc.apvts.getRawParameterValue ("gain")->load();
        proc.switchToSlot (0);
        const bool okA = proc.getCurrentPresetIndex() == 0 && proc.apvts.getRawParameterValue ("gain")->load() == gainA;
        proc.switchToSlot (1);
        const bool okB = proc.getCurrentPresetIndex() == 5 && proc.apvts.getRawParameterValue ("gain")->load() == gainB;
        // CC A/B
        juce::AudioBuffer<float> b (2, 256);
        juce::MidiBuffer m;
        m.addEvent (juce::MidiMessage::controllerEvent (1, JNStudioAmpProcessor::ccToggleAB, 127), 0);
        proc.processBlock (b, m);
        proc.processPendingMidiRequests();
        const bool okCC = proc.getActiveSlot() == 0 && proc.getCurrentPresetIndex() == 0;
        std::printf ("A/B: A %s, B %s, CC %s\n", okA ? "ok" : "FAIL", okB ? "ok" : "FAIL", okCC ? "ok" : "FAIL");
        failures += (okA && okB && okCC) ? 0 : 1;
    }

    // ---- Kualitas Eco vs High ----
    {
        proc.setCurrentProgram (4); // Metal Chug
        for (int mode : { JNStudioAmpProcessor::qualityEco, JNStudioAmpProcessor::qualityHigh })
        {
            proc.setQualityMode (mode);
            proc.setCurrentProgram (4);
            const auto t0 = juce::Time::getMillisecondCounterHiRes();
            float pk = 0.0f;
            runTone (proc, 110.0, 1500, &pk);
            const auto ms = juce::Time::getMillisecondCounterHiRes() - t0;
            std::printf ("quality %s: latency %d smp, peak %.2f dBFS, %.0f ms untuk 8 detik audio\n",
                         mode == 0 ? "Eco " : "High", proc.getLatencySamples(), juce::Decibels::gainToDecibels (pk), ms);
            if (! (pk > 0.01f && pk < 4.0f)) ++failures;
        }
    }

    // ---- Render UI ----
    std::unique_ptr<juce::AudioProcessorEditor> ed (proc.createEditor());
    ed->setSize (MainView::baseWidth, MainView::baseHeight);
    for (auto* child : ed->getChildren())
        if (auto* mv = dynamic_cast<MainView*> (child))
        {
            for (int page = 0; page < 10; ++page)
            {
                // klik tombol sidebar ke-page
                int idx = 0;
                for (auto* c : mv->getChildren())
                    if (auto* sb = dynamic_cast<jnui::SidebarButton*> (c))
                        if (idx++ == page) sb->onClick();
                auto img = mv->createComponentSnapshot (mv->getLocalBounds(), true, 1.5f);
                juce::PNGImageFormat png;
                auto f = outDir.getChildFile ("ui_page" + juce::String (page) + ".png");
                f.deleteFile();
                juce::FileOutputStream os (f);
                png.writeImageToStream (img, os);
            }
        }
    ed.reset();
    std::printf ("failures: %d\n", failures);
    return failures;
}
