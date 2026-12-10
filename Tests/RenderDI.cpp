// Proses file DI melalui preset: RenderDI <in.wav> <out.wav> <nama preset> <mulai detik> <akhir detik>
#include <juce_audio_utils/juce_audio_utils.h>
#include "../Source/PluginProcessor.h"

int main (int argc, char** argv)
{
    if (argc < 6) { std::printf ("usage: RenderDI in.wav out.wav preset start end\n"); return 1; }
    juce::ScopedJuceInitialiser_GUI init;
    juce::AudioFormatManager fm; fm.registerBasicFormats();
    std::unique_ptr<juce::AudioFormatReader> reader (fm.createReaderFor (juce::File (argv[1])));
    if (! reader) { std::printf ("cannot read\n"); return 1; }

    const double sr = reader->sampleRate;
    const auto start = (juce::int64) (std::atof (argv[4]) * sr), end = (juce::int64) (std::atof (argv[5]) * sr);
    const int len = (int) (end - start), tail = (int) (sr * 2.5);
    juce::AudioBuffer<float> in (1, len);
    reader->read (&in, 0, len, start, true, false);

    JNStudioAmpProcessor proc;
    int index = -1;
    for (int i = 0; i < proc.getNumPrograms(); ++i)
        if (proc.getProgramName (i) == juce::String (argv[3])) index = i;
    if (index < 0) { std::printf ("preset not found\n"); return 1; }
    proc.setCurrentProgram (index);
    proc.setPlayConfigDetails (2, 2, sr, 512);
    proc.prepareToPlay (sr, 512);

    juce::AudioBuffer<float> out (2, len + tail);
    out.clear();
    juce::MidiBuffer midi;
    juce::AudioBuffer<float> block (2, 512);
    float peak = 0; double sumSq = 0;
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
    for (int i = 0; i < out.getNumSamples(); ++i)
    {
        const float v = out.getSample (0, i);
        peak = std::max (peak, std::abs (v)); sumSq += (double) v * v;
    }
    std::printf ("%s: peak %.1f dBFS, rms %.1f dBFS\n", argv[3], juce::Decibels::gainToDecibels (peak),
                 juce::Decibels::gainToDecibels ((float) std::sqrt (sumSq / out.getNumSamples())));

    juce::File outFile (argv[2]); outFile.deleteFile();
    juce::WavAudioFormat wav;
    std::unique_ptr<juce::AudioFormatWriter> w (wav.createWriterFor (new juce::FileOutputStream (outFile), sr, 2, 24, {}, 0));
    w->writeFromAudioSampleBuffer (out, 0, out.getNumSamples());
    return 0;
}
