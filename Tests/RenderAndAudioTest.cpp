// Uji offline: render UI ke PNG dan proses audio melalui semua preset.
#include <juce_audio_utils/juce_audio_utils.h>
#include "../Source/PluginProcessor.h"
#include "../Source/PluginEditor.h"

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

    // ---- Render UI ----
    std::unique_ptr<juce::AudioProcessorEditor> ed (proc.createEditor());
    ed->setSize (MainView::baseWidth, MainView::baseHeight);
    for (auto* child : ed->getChildren())
        if (auto* mv = dynamic_cast<MainView*> (child))
        {
            for (int page = 0; page < 9; ++page)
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
