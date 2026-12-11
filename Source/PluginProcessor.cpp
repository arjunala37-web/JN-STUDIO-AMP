#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
struct Preset
{
    const char* name;
    const char* category;
    std::vector<std::pair<const char*, float>> values; // parameter lain = default
};

const std::vector<Preset>& factoryPresets()
{
    static const std::vector<Preset> presets {
        { "Clean Shimmer", "JN Studio",       { { "ampType", 0 }, { "gain", 3.0f }, { "bass", 5.0f }, { "mid", 5.0f }, { "treble", 6.5f },
                                   { "presence", 6.0f }, { "master", 7.0f }, { "compOn", 1 }, { "compSustain", 4.0f },
                                   { "chorusOn", 1 }, { "chorusRate", 0.6f }, { "chorusDepth", 0.35f }, { "chorusMix", 0.4f },
                                   { "reverbOn", 1 }, { "reverbSize", 0.7f }, { "reverbMix", 0.3f },
                                   { "cabType", 2 }, { "mic1", 3 }, { "mic2", 1 }, { "micMix", 30 }, { "room", 25 } } },
        { "Classic Rock Crunch", "JN Studio", { { "ampType", 1 }, { "gain", 5.5f }, { "master", 6.0f }, { "bass", 5.5f }, { "mid", 6.0f }, { "treble", 6.0f },
                                   { "presence", 5.0f }, { "gate", -75 }, { "reverbOn", 1 }, { "reverbSize", 0.35f },
                                   { "reverbMix", 0.12f }, { "cabType", 1 }, { "room", 15 } } },
        { "Pop Punk Rhythm", "JN Studio",     { { "ampType", 2 }, { "gain", 7.0f }, { "odOn", 1 }, { "odDrive", 0.15f }, { "odTone", 0.55f },
                                   { "odLevel", 3.0f }, { "gate", -62 }, { "bass", 6.0f }, { "mid", 6.5f }, { "treble", 6.0f },
                                   { "presence", 6.0f } } },
        { "Pop Punk Lead", "JN Studio",       { { "ampType", 2 }, { "gain", 8.0f }, { "master", 5.5f }, { "odOn", 1 }, { "odDrive", 0.3f }, { "odTone", 0.6f },
                                   { "odLevel", 4.0f }, { "gate", -68 }, { "mid", 7.0f }, { "treble", 6.0f }, { "presence", 6.0f },
                                   { "delayOn", 1 }, { "delayTime", 380 }, { "delayFeedback", 0.3f }, { "delayMix", 0.2f },
                                   { "reverbOn", 1 }, { "reverbSize", 0.5f }, { "reverbMix", 0.15f } } },
        { "Metal Chug", "JN Studio",          { { "ampType", 3 }, { "gain", 7.5f }, { "odOn", 1 }, { "odDrive", 0.0f }, { "odTone", 0.6f },
                                   { "odLevel", 6.0f }, { "gate", -50 }, { "bass", 6.0f }, { "mid", 4.0f }, { "treble", 6.5f },
                                   { "presence", 6.5f }, { "mic2", 2 }, { "micMix", 40 } } },
        { "Metal Lead", "JN Studio",          { { "ampType", 3 }, { "gain", 8.5f }, { "master", 5.5f }, { "odOn", 1 }, { "odDrive", 0.1f }, { "odTone", 0.6f },
                                   { "odLevel", 5.0f }, { "gate", -58 }, { "mid", 6.5f }, { "treble", 6.0f }, { "presence", 6.0f },
                                   { "delayOn", 1 }, { "delayTime", 450 }, { "delayFeedback", 0.35f }, { "delayMix", 0.22f },
                                   { "reverbOn", 1 }, { "reverbSize", 0.6f }, { "reverbMix", 0.18f } } },
        { "Dirty Pedal Rock", "JN Studio",    { { "ampType", 1 }, { "gain", 4.0f }, { "distOn", 1 }, { "distDrive", 0.45f },
                                   { "distTone", 0.55f }, { "gate", -65 }, { "mid", 6.0f } } },
        { "Seize the Day Lead", "Artis & Lagu",  { { "ampType", 3 }, { "gain", 7.0f }, { "bass", 5.0f }, { "mid", 7.0f }, { "treble", 5.5f },
                                   { "presence", 5.5f }, { "master", 3.5f }, { "gate", -50 },
                                   { "odOn", 1 }, { "odDrive", 0.25f }, { "odTone", 0.45f }, { "odLevel", 6.0f },
                                   { "eqOn", 1 }, { "eq100", 0.0f }, { "eq400", 2.0f }, { "eq800", 2.5f }, { "eq2k", 0.5f }, { "eq5k", -2.5f },
                                   { "cabType", 0 }, { "mic1", 0 }, { "mic2", 1 }, { "micMix", 35 }, { "room", 15 },
                                   { "delayOn", 1 }, { "delayTime", 400 }, { "delayFeedback", 0.35f }, { "delayMix", 0.22f },
                                   { "reverbOn", 1 }, { "reverbSize", 0.6f }, { "reverbMix", 0.18f } } },
        { "So Far Away Clean", "Artis & Lagu",   { { "ampType", 0 }, { "gain", 3.0f }, { "bass", 4.5f }, { "mid", 5.0f }, { "treble", 6.5f },
                                   { "presence", 6.0f }, { "master", 7.0f }, { "gate", -56 },
                                   { "compOn", 1 }, { "compSustain", 4.0f }, { "compLevel", 0.0f },
                                   { "eqOn", 1 }, { "eq100", -2.0f }, { "eq400", -1.0f }, { "eq800", 0.0f }, { "eq2k", 1.5f }, { "eq5k", 2.0f },
                                   { "cabType", 2 }, { "mic1", 3 }, { "mic2", 1 }, { "micMix", 30 }, { "room", 25 },
                                   { "chorusOn", 1 }, { "chorusRate", 0.7f }, { "chorusDepth", 0.35f }, { "chorusMix", 0.35f },
                                   { "delayOn", 1 }, { "delayTime", 380 }, { "delayFeedback", 0.25f }, { "delayMix", 0.15f },
                                   { "reverbOn", 1 }, { "reverbSize", 0.7f }, { "reverbMix", 0.28f } } },
        // Disetel dari rekaman DI Squier 60s (dibuat oleh Tests/MakePresets + tools/gen_factory_presets.py)
#include "FactoryPresetsDI.inc"
    };
    return presets;
}

const juce::String presetExtension = ".jnpreset";
} // namespace

//==============================================================================
JNStudioAmpProcessor::JNStudioAmpProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput ("Input", juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, &undoManager, "JNStudioAmp", createParameterLayout())
{
    setCurrentProgram (0);
    undoManager.clearUndoHistory();
    startTimerHz (20);   // memproses permintaan MIDI (ganti preset) di message thread
}

juce::AudioProcessorValueTreeState::ParameterLayout JNStudioAmpProcessor::createParameterLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> ps;

    auto knob = [&] (const char* id, const char* name, float min, float max, float def, const char* unit = "", float step = 0.01f)
    {
        ps.push_back (std::make_unique<AudioParameterFloat> (ParameterID { id, 1 }, name,
                                                             NormalisableRange<float> (min, max, step), def,
                                                             AudioParameterFloatAttributes().withLabel (unit)));
    };
    auto toggle = [&] (const char* id, const char* name, bool def)
    {
        ps.push_back (std::make_unique<AudioParameterBool> (ParameterID { id, 1 }, name, def));
    };
    auto choice = [&] (const char* id, const char* name, const StringArray& items, int def)
    {
        ps.push_back (std::make_unique<AudioParameterChoice> (ParameterID { id, 1 }, name, items, def));
    };

    toggle ("bypass", "Bypass", false);
    knob ("gate", "Noise Gate", -90.0f, -20.0f, -90.0f, "dB");

    toggle ("compOn", "Comp On", false);
    knob ("compSustain", "Comp Sustain", 0.0f, 10.0f, 5.0f);
    knob ("compLevel", "Comp Level", -12.0f, 12.0f, 0.0f, "dB");

    toggle ("odOn", "OD On", false);
    knob ("odDrive", "OD Drive", 0.0f, 1.0f, 0.3f);
    knob ("odTone", "OD Tone", 0.0f, 1.0f, 0.5f);
    knob ("odLevel", "OD Level", -12.0f, 12.0f, 3.0f, "dB");

    toggle ("distOn", "Dist On", false);
    knob ("distDrive", "Dist Drive", 0.0f, 1.0f, 0.5f);
    knob ("distTone", "Dist Tone", 0.0f, 1.0f, 0.5f);
    knob ("distLevel", "Dist Level", -12.0f, 12.0f, 0.0f, "dB");

    toggle ("ampOn", "Amp On", true);
    choice ("ampType", "Amp Type", jnamp::AmpChain::ampTypeNames, 1);
    knob ("gain", "Gain", 0.0f, 10.0f, 6.0f);
    knob ("bass", "Bass", 0.0f, 10.0f, 5.0f);
    knob ("mid", "Middle", 0.0f, 10.0f, 5.0f);
    knob ("treble", "Treble", 0.0f, 10.0f, 5.0f);
    knob ("presence", "Presence", 0.0f, 10.0f, 5.0f);
    knob ("master", "Master", 0.0f, 10.0f, 7.0f);

    toggle ("eqOn", "EQ On", false);
    const char* eqIds[]   { "eq100", "eq400", "eq800", "eq2k", "eq5k" };
    const char* eqNames[] { "EQ 100 Hz", "EQ 400 Hz", "EQ 800 Hz", "EQ 2 kHz", "EQ 5 kHz" };
    for (int i = 0; i < 5; ++i)
        knob (eqIds[i], eqNames[i], -12.0f, 12.0f, 0.0f, "dB", 0.1f);

    toggle ("cabOn", "Cabinet On", true);
    choice ("cabType", "Cabinet", jnamp::AmpChain::cabTypeNames, 0);
    choice ("mic1", "Mic 1", jnamp::AmpChain::micNames, 0);
    choice ("mic2", "Mic 2", jnamp::AmpChain::micNames, 1);
    knob ("micMix", "Mic Mix", 0.0f, 100.0f, 30.0f, "%", 1.0f);
    knob ("room", "Room", 0.0f, 100.0f, 20.0f, "%", 1.0f);

    toggle ("chorusOn", "Chorus On", false);
    knob ("chorusRate", "Chorus Rate", 0.1f, 5.0f, 0.8f, "Hz");
    knob ("chorusDepth", "Chorus Depth", 0.0f, 1.0f, 0.4f);
    knob ("chorusMix", "Chorus Mix", 0.0f, 1.0f, 0.4f);

    toggle ("delayOn", "Delay On", false);
    {
        NormalisableRange<float> r (20.0f, 1500.0f, 1.0f);
        r.setSkewForCentre (350.0f);
        ps.push_back (std::make_unique<AudioParameterFloat> (ParameterID { "delayTime", 1 }, "Delay Time", r, 380.0f,
                                                             AudioParameterFloatAttributes().withLabel ("ms")));
    }
    knob ("delayFeedback", "Delay Feedback", 0.0f, 0.9f, 0.3f);
    knob ("delayMix", "Delay Mix", 0.0f, 1.0f, 0.2f);

    toggle ("reverbOn", "Reverb On", false);
    knob ("reverbSize", "Reverb Size", 0.0f, 1.0f, 0.4f);
    knob ("reverbMix", "Reverb Mix", 0.0f, 1.0f, 0.15f);

    knob ("output", "Output", -24.0f, 12.0f, -3.0f, "dB", 0.1f);

    return { ps.begin(), ps.end() };
}

bool JNStudioAmpProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto in = layouts.getMainInputChannelSet();
    const auto out = layouts.getMainOutputChannelSet();
    auto ok = [] (const juce::AudioChannelSet& s) { return s == juce::AudioChannelSet::mono() || s == juce::AudioChannelSet::stereo(); };
    return ok (in) && ok (out);
}

void JNStudioAmpProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    lastBlockSize = samplesPerBlock;

    // Eco = 2x, High = 4x, Auto = Eco saat main/rekam, High saat export offline
    const bool high = qualityMode == qualityHigh || (qualityMode == qualityAuto && isNonRealtime());
    amp.setOversamplingLog2 (high ? 2 : 1);
    amp.prepare (sampleRate, samplesPerBlock);

    tunerDecim = juce::jmax (1, juce::roundToInt (sampleRate / 24000.0));
    tunerDecimCount = 0;
    tunerAccum = 0.0f;
    setLatencySamples (amp.getLatencyInSamples());

    monoBuffer.setSize (1, samplesPerBlock, false, true, true);

    juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) samplesPerBlock, 2 };
    delayLine.prepare (spec);
    delayLine.setMaximumDelayInSamples ((int) (sampleRate * 2.0) + 4);
    delayLine.reset();
    delayLp[0] = delayLp[1] = 0.0f;
    delayLpCoef = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * 4500.0f / (float) sampleRate);

    delaySamples.reset (sampleRate, 0.3);
    delaySamples.setCurrentAndTargetValue (p ("delayTime") * 0.001f * (float) sampleRate);
    delayMix.reset (sampleRate, 0.05);
    outputGain.reset (sampleRate, 0.05);
    outputGain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (p ("output")));

    chorus.prepare (spec);
    chorus.setCentreDelay (7.0f);
    chorus.setFeedback (0.0f);
    chorus.reset();

    roomVerb.prepare (spec);
    roomVerb.reset();
    reverb.prepare (spec);
    reverb.reset();
}

void JNStudioAmpProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;

    const int numIn = getTotalNumInputChannels();
    const int numOut = getTotalNumOutputChannels();
    const int n = buffer.getNumSamples();

    handleMidi (midi);
    midi.clear();

    const bool tunerOn = tunerActive.load();
    if (tunerOn && numIn > 0)
        captureTuner (buffer.getReadPointer (0), n);
    const bool muteForTuner = tunerOn && tunerMute.load();

    if (on ("bypass") || muteForTuner)
    {
        if (muteForTuner)
            for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
                buffer.clear (ch, 0, n);
        else if (numIn == 1 && numOut > 1)
            buffer.copyFrom (1, 0, buffer, 0, 0, n);
        outputPeak = 0.0f;
        return;
    }

    if (monoBuffer.getNumSamples() < n)
        monoBuffer.setSize (1, n, false, true, true);

    // Gitar mono: gabungkan input menjadi satu channel
    float* mono = monoBuffer.getWritePointer (0);
    if (numIn <= 0)
        juce::FloatVectorOperations::clear (mono, n);
    else
    {
        juce::FloatVectorOperations::copy (mono, buffer.getReadPointer (0), n);
        for (int ch = 1; ch < numIn; ++ch)
            juce::FloatVectorOperations::add (mono, buffer.getReadPointer (ch), n);
        if (numIn > 1)
            juce::FloatVectorOperations::multiply (mono, 1.0f / (float) numIn, n);
    }

    jnamp::AmpSettings s;
    s.gateThreshDb = p ("gate");
    s.compOn = on ("compOn");   s.compSustain = p ("compSustain"); s.compLevelDb = p ("compLevel");
    s.odOn = on ("odOn");       s.odDrive = p ("odDrive");   s.odTone = p ("odTone");   s.odLevelDb = p ("odLevel");
    s.distOn = on ("distOn");   s.distDrive = p ("distDrive"); s.distTone = p ("distTone"); s.distLevelDb = p ("distLevel");
    s.ampOn = on ("ampOn");     s.ampType = (int) p ("ampType");
    s.gain = p ("gain"); s.bass = p ("bass"); s.mid = p ("mid"); s.treble = p ("treble");
    s.presence = p ("presence"); s.master = p ("master");
    s.eqOn = on ("eqOn");
    s.eq[0] = p ("eq100"); s.eq[1] = p ("eq400"); s.eq[2] = p ("eq800"); s.eq[3] = p ("eq2k"); s.eq[4] = p ("eq5k");
    s.cabOn = on ("cabOn");     s.cabType = (int) p ("cabType");
    s.mic1 = (int) p ("mic1");  s.mic2 = (int) p ("mic2");   s.micMix = p ("micMix");
    amp.setSettings (s);
    amp.process (mono, n);

    for (int ch = 0; ch < numOut; ++ch)
        buffer.copyFrom (ch, 0, mono, n);
    for (int ch = numOut; ch < buffer.getNumChannels(); ++ch)
        buffer.clear (ch, 0, n);

    const int fxCh = juce::jmin (2, numOut);
    juce::dsp::AudioBlock<float> fxBlock (buffer.getArrayOfWritePointers(), (size_t) fxCh, (size_t) n);
    juce::dsp::ProcessContextReplacing<float> fxCtx (fxBlock);

    // Room (ambience mic kabinet)
    const float room = p ("room") / 100.0f;
    const bool roomOn = s.cabOn && room > 0.001f;
    if (roomOn)
    {
        if (! roomWasOn) roomVerb.reset();
        juce::dsp::Reverb::Parameters rp;
        rp.roomSize = 0.12f; rp.damping = 0.6f; rp.width = 0.7f;
        rp.wetLevel = room * 0.35f; rp.dryLevel = 1.0f;
        roomVerb.setParameters (rp);
        roomVerb.process (fxCtx);
    }
    roomWasOn = roomOn;

    // Chorus
    if (on ("chorusOn"))
    {
        chorus.setRate (p ("chorusRate"));
        chorus.setDepth (p ("chorusDepth"));
        chorus.setMix (p ("chorusMix") * 0.5f);
        chorus.process (fxCtx);
    }

    // Delay (ping-pong ringan)
    if (on ("delayOn"))
    {
        delaySamples.setTargetValue (juce::jlimit (1.0f, (float) currentSampleRate * 2.0f,
                                                   p ("delayTime") * 0.001f * (float) currentSampleRate));
        delayMix.setTargetValue (p ("delayMix"));
        const float fb = p ("delayFeedback");

        for (int i = 0; i < n; ++i)
        {
            const float d = delaySamples.getNextValue();
            const float mix = delayMix.getNextValue();
            float wet[2] {};
            for (int ch = 0; ch < 2; ++ch)
            {
                wet[ch] = delayLine.popSample (ch, d);
                delayLp[ch] += delayLpCoef * (wet[ch] - delayLp[ch]);
            }
            const float inL = buffer.getSample (0, i);
            const float inR = fxCh == 2 ? buffer.getSample (1, i) : inL;
            delayLine.pushSample (0, 0.5f * (inL + inR) + fb * delayLp[1]);
            delayLine.pushSample (1, fb * delayLp[0]);

            if (fxCh == 2)
            {
                buffer.setSample (0, i, inL + mix * wet[0]);
                buffer.setSample (1, i, inR + mix * wet[1]);
            }
            else
                buffer.setSample (0, i, inL + mix * 0.5f * (wet[0] + wet[1]));
        }
    }
    else
    {
        delaySamples.setCurrentAndTargetValue (p ("delayTime") * 0.001f * (float) currentSampleRate);
        delayMix.setCurrentAndTargetValue (0.0f);
    }

    // Reverb
    const bool reverbOn = on ("reverbOn");
    if (reverbOn)
    {
        if (! reverbWasOn) reverb.reset();
        juce::dsp::Reverb::Parameters rp;
        rp.roomSize = 0.3f + 0.65f * p ("reverbSize");
        rp.damping = 0.45f;
        rp.width = 1.0f;
        rp.wetLevel = p ("reverbMix") * 0.6f;
        rp.dryLevel = 1.0f - p ("reverbMix") * 0.3f;
        reverb.setParameters (rp);
        reverb.process (fxCtx);
    }
    reverbWasOn = reverbOn;

    // Output + meter
    outputGain.setTargetValue (juce::Decibels::decibelsToGain (p ("output")));
    for (int i = 0; i < n; ++i)
    {
        const float g = outputGain.getNextValue();
        for (int ch = 0; ch < numOut; ++ch)
            buffer.setSample (ch, i, buffer.getSample (ch, i) * g);
    }

    const float peak = buffer.getMagnitude (0, n);
    outputPeak = juce::jmax (peak, outputPeak.load());
}

//==============================================================================
void JNStudioAmpProcessor::handleMidi (const juce::MidiBuffer& midi)
{
    for (const auto meta : midi)
    {
        const auto m = meta.getMessage();
        if (m.isProgramChange())
            pendingProgram = m.getProgramChangeNumber();
        else if (m.isController() && m.getControllerValue() >= 64)
        {
            const int cc = m.getControllerNumber();
            if (cc == ccNextPreset)      pendingStep += 1;
            else if (cc == ccPrevPreset) pendingStep -= 1;
            else if (cc == ccToggleAB)   pendingAB += 1;
        }
    }
}

void JNStudioAmpProcessor::timerCallback()
{
    processPendingMidiRequests();
}

void JNStudioAmpProcessor::processPendingMidiRequests()
{
    if (const int prog = pendingProgram.exchange (-1); prog >= 0)
    {
        if (prog < getAllPresetNames().size())
            loadPreset (prog);
    }
    if (const int step = pendingStep.exchange (0); step != 0)
        stepPreset (step);
    if (const int ab = pendingAB.exchange (0); (ab & 1) != 0)
        switchToSlot (1 - activeSlot);
}

void JNStudioAmpProcessor::captureTuner (const float* x, int n)
{
    int pos = tunerWritePos.load (std::memory_order_relaxed);
    const float scale = 1.0f / (float) tunerDecim;
    for (int i = 0; i < n; ++i)
    {
        tunerAccum += x[i];
        if (++tunerDecimCount >= tunerDecim)
        {
            tunerBuffer[(size_t) pos] = tunerAccum * scale;
            pos = (pos + 1) & (tunerBufferSize - 1);
            tunerAccum = 0.0f;
            tunerDecimCount = 0;
        }
    }
    tunerWritePos.store (pos, std::memory_order_release);
}

double JNStudioAmpProcessor::getTunerSamples (float* dest, int num) const
{
    num = juce::jmin (num, tunerBufferSize);
    const int end = tunerWritePos.load (std::memory_order_acquire);
    for (int i = 0; i < num; ++i)
        dest[i] = tunerBuffer[(size_t) ((end - num + i + tunerBufferSize) & (tunerBufferSize - 1))];
    return currentSampleRate / (double) tunerDecim;
}

//==============================================================================
void JNStudioAmpProcessor::setQualityMode (int mode)
{
    mode = juce::jlimit (0, 2, mode);
    if (mode == qualityMode)
        return;
    qualityMode = mode;

    if (lastBlockSize > 0)
    {
        suspendProcessing (true);
        prepareToPlay (currentSampleRate, lastBlockSize);
        suspendProcessing (false);
    }
}

//==============================================================================
void JNStudioAmpProcessor::captureSlot (int i)
{
    auto& sl = slots[i];
    sl.state = apvts.copyState();
    sl.state.setProperty ("irPath", irFile.getFullPathName(), nullptr);
    sl.name = currentPresetName;
    sl.index = currentPresetIndex;
    sl.snap = snapshot;
    sl.valid = true;
}

void JNStudioAmpProcessor::switchToSlot (int target)
{
    target = juce::jlimit (0, 1, target);
    if (target == activeSlot)
        return;

    captureSlot (activeSlot);
    if (! slots[target].valid)
        slots[target] = slots[activeSlot];   // B kosong: mulai dari salinan A
    else
    {
        const auto& sl = slots[target];
        const bool bypassed = on ("bypass");
        applyState (sl.state);
        if (auto* b = apvts.getParameter ("bypass"))
            b->setValueNotifyingHost (bypassed ? 1.0f : 0.0f);
        currentPresetName = sl.name;
        currentPresetIndex = sl.index;
        currentFactory = juce::jlimit (0, getNumFactoryPresets() - 1, sl.index);
        snapshot = sl.snap;
    }
    activeSlot = target;
}

void JNStudioAmpProcessor::copyActiveSlotToOther()
{
    captureSlot (activeSlot);
    slots[1 - activeSlot] = slots[activeSlot];
}

//==============================================================================
juce::StringArray JNStudioAmpProcessor::getFactoryCategories()
{
    juce::StringArray cats;
    for (const auto& pr : factoryPresets())
        cats.addIfNotAlreadyThere (pr.category);
    return cats;
}

juce::String JNStudioAmpProcessor::getFactoryCategory (int index)
{
    if (juce::isPositiveAndBelow (index, (int) factoryPresets().size()))
        return factoryPresets()[(size_t) index].category;
    return {};
}

int JNStudioAmpProcessor::getNumPrograms() { return (int) factoryPresets().size(); }
int JNStudioAmpProcessor::getNumFactoryPresets() const { return (int) factoryPresets().size(); }

const juce::String JNStudioAmpProcessor::getProgramName (int index)
{
    if (juce::isPositiveAndBelow (index, getNumPrograms()))
        return factoryPresets()[(size_t) index].name;
    return {};
}

void JNStudioAmpProcessor::setCurrentProgram (int index)
{
    if (! juce::isPositiveAndBelow (index, getNumPrograms()))
        return;

    for (auto* param : getParameters())
        if (auto* ranged = dynamic_cast<juce::RangedAudioParameter*> (param))
            if (ranged->getParameterID() != "bypass")
                ranged->setValueNotifyingHost (ranged->getDefaultValue());

    for (const auto& [id, value] : factoryPresets()[(size_t) index].values)
        if (auto* param = apvts.getParameter (id))
            param->setValueNotifyingHost (param->convertTo0to1 (value));

    currentFactory = index;
    currentPresetIndex = index;
    currentPresetName = factoryPresets()[(size_t) index].name;
    takeSnapshot();
}

juce::File JNStudioAmpProcessor::getUserPresetFolder()
{
    return juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)
        .getChildFile ("JN STUDIO AMP").getChildFile ("Presets");
}

juce::Array<juce::File> JNStudioAmpProcessor::getUserPresetFiles() const
{
    auto files = getUserPresetFolder().findChildFiles (juce::File::findFiles, false, "*" + presetExtension);
    files.sort();

    // File lama yang namanya sama dengan preset pabrik tidak ditampilkan dua kali
    juce::StringArray factoryNames;
    for (const auto& pr : factoryPresets())
        factoryNames.add (pr.name);
    files.removeIf ([&] (const juce::File& f) { return factoryNames.contains (f.getFileNameWithoutExtension(), true); });
    return files;
}

juce::StringArray JNStudioAmpProcessor::getAllPresetNames() const
{
    juce::StringArray names;
    for (const auto& pr : factoryPresets())
        names.add (pr.name);
    for (const auto& f : getUserPresetFiles())
        names.add (f.getFileNameWithoutExtension());
    return names;
}

void JNStudioAmpProcessor::takeSnapshot()
{
    snapshot.clear();
    for (auto* param : getParameters())
        snapshot.push_back (param->getValue());
}

bool JNStudioAmpProcessor::isPresetDirty() const
{
    const auto& params = getParameters();
    if (snapshot.size() != (size_t) params.size())
        return false;
    for (int i = 0; i < params.size(); ++i)
    {
        if (auto* r = dynamic_cast<juce::RangedAudioParameter*> (params[i]); r && r->getParameterID() == "bypass")
            continue;
        if (std::abs (params[i]->getValue() - snapshot[(size_t) i]) > 1.0e-4f)
            return true;
    }
    return false;
}

void JNStudioAmpProcessor::loadPreset (int index)
{
    const int nf = getNumFactoryPresets();
    if (index < nf)
    {
        setCurrentProgram (index);
        return;
    }

    const auto files = getUserPresetFiles();
    const int u = index - nf;
    if (! juce::isPositiveAndBelow (u, files.size()))
        return;

    if (auto xml = juce::XmlDocument::parse (files[u]))
    {
        auto state = juce::ValueTree::fromXml (*xml);
        if (state.hasType (apvts.state.getType()))
        {
            const bool bypassed = on ("bypass");
            applyState (state);
            if (auto* b = apvts.getParameter ("bypass"))
                b->setValueNotifyingHost (bypassed ? 1.0f : 0.0f);
            currentPresetIndex = index;
            currentPresetName = files[u].getFileNameWithoutExtension();
            takeSnapshot();
        }
    }
}

void JNStudioAmpProcessor::stepPreset (int delta)
{
    const int total = getAllPresetNames().size();
    if (total == 0) return;
    loadPreset ((currentPresetIndex + delta + total) % total);
}

bool JNStudioAmpProcessor::saveUserPreset (const juce::String& rawName)
{
    auto name = juce::File::createLegalFileName (rawName.trim());
    if (name.isEmpty())
        return false;
    for (const auto& pr : factoryPresets())
        if (name.equalsIgnoreCase (pr.name))
            name << " (user)";

    auto folder = getUserPresetFolder();
    if (! folder.createDirectory())
        return false;

    auto state = apvts.copyState();
    state.setProperty ("irPath", irFile.getFullPathName(), nullptr);
    auto xml = state.createXml();
    auto file = folder.getChildFile (name + presetExtension);
    if (xml == nullptr || ! xml->writeTo (file))
        return false;

    currentPresetName = name;
    currentPresetIndex = getAllPresetNames().indexOf (name, false, getNumFactoryPresets());
    takeSnapshot();
    return true;
}

bool JNStudioAmpProcessor::deleteCurrentUserPreset()
{
    if (! isCurrentPresetUser())
        return false;

    const auto file = getUserPresetFolder().getChildFile (currentPresetName + presetExtension);
    if (! file.deleteFile())
        return false;

    setCurrentProgram (0);
    return true;
}

void JNStudioAmpProcessor::resetToDefault()
{
    for (auto* param : getParameters())
        if (auto* r = dynamic_cast<juce::RangedAudioParameter*> (param))
            r->setValueNotifyingHost (r->getDefaultValue());
    clearImpulseResponse();
    currentPresetName = "Default";
    currentPresetIndex = -1;
    takeSnapshot();
}

//==============================================================================
void JNStudioAmpProcessor::loadImpulseResponse (const juce::File& file)
{
    if (! file.existsAsFile())
        return;
    irFile = file;
    amp.loadImpulseResponse (file);
}

void JNStudioAmpProcessor::clearImpulseResponse()
{
    irFile = juce::File();
    amp.clearImpulseResponse();
}

void JNStudioAmpProcessor::applyState (const juce::ValueTree& state)
{
    const juce::String irPath = state.getProperty ("irPath", "");
    apvts.replaceState (state.createCopy());

    if (irPath.isNotEmpty() && juce::File (irPath).existsAsFile())
        loadImpulseResponse (juce::File (irPath));
    else
        clearImpulseResponse();
}

void JNStudioAmpProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty ("irPath", irFile.getFullPathName(), nullptr);
    state.setProperty ("presetName", currentPresetName, nullptr);
    state.setProperty ("presetIndex", currentPresetIndex, nullptr);
    state.setProperty ("quality", qualityMode, nullptr);
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void JNStudioAmpProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
    {
        auto state = juce::ValueTree::fromXml (*xml);
        if (! state.hasType (apvts.state.getType()))
            return;

        currentPresetName = state.getProperty ("presetName", "Default").toString();
        currentPresetIndex = getAllPresetNames().indexOf (currentPresetName);   // urutan preset bisa berubah antar versi
        setQualityMode (state.getProperty ("quality", (int) qualityHigh));
        applyState (state);
        takeSnapshot();
        undoManager.clearUndoHistory();
    }
}

juce::AudioProcessorEditor* JNStudioAmpProcessor::createEditor()
{
    return new JNStudioAmpEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new JNStudioAmpProcessor();
}
