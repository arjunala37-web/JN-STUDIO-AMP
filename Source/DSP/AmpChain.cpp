#include "AmpChain.h"

namespace jnamp
{

const juce::StringArray AmpChain::ampTypeNames { "JN Clean", "British Drive", "Pop Punk Hi-Gain", "Modern Metal" };
const juce::StringArray AmpChain::cabTypeNames { "JN 4x12 Modern", "JN 4x12 Vintage", "JN 2x12 Open Back", "JN 1x12 Combo" };
const juce::StringArray AmpChain::micNames     { "SM57", "R121", "MD421", "U87" };

const AmpChain::ModeConfig& AmpChain::modeConfig (int type)
{
    //                         preHpf preMidF  midDb midQ  maxDrive stg bias   stageLpf  toneMid trimDb
    static const ModeConfig clean   { 60.0f,  700.0f, 1.5f, 0.7f,   3.0f, 1, 0.05f, 12000.0f, 650.0f,  5.0f };
    static const ModeConfig rock    { 70.0f,  800.0f, 3.0f, 0.7f,  60.0f, 2, 0.15f,  9000.0f, 700.0f, -2.0f };
    static const ModeConfig popPunk { 110.0f, 1000.0f, 6.0f, 0.8f, 220.0f, 3, 0.10f, 8000.0f, 800.0f, -1.5f };
    static const ModeConfig metal   { 190.0f, 1400.0f, 4.0f, 0.9f, 900.0f, 4, 0.05f, 7000.0f, 650.0f, -1.0f };

    switch (type)
    {
        case 0:  return clean;
        case 2:  return popPunk;
        case 3:  return metal;
        default: return rock;
    }
}

const AmpChain::CabConfig& AmpChain::cabConfig (int type)
{
    //                           hpf    resF   resDb dipF   dipDb  presF   presDb lpf1     lpf2
    static const CabConfig modern  { 75.0f, 110.0f, 3.5f, 420.0f, -3.0f, 2300.0f, 3.0f, 5200.0f, 5800.0f };
    static const CabConfig vintage { 80.0f, 100.0f, 2.5f, 500.0f, -2.0f, 1800.0f, 4.0f, 4500.0f, 5000.0f };
    static const CabConfig open    { 65.0f,  90.0f, 1.5f, 400.0f, -1.5f, 2600.0f, 2.5f, 5800.0f, 6500.0f };
    static const CabConfig combo   { 95.0f, 130.0f, 2.0f, 600.0f, -2.0f, 2000.0f, 3.0f, 5000.0f, 6000.0f };

    switch (type)
    {
        case 1:  return vintage;
        case 2:  return open;
        case 3:  return combo;
        default: return modern;
    }
}

const AmpChain::MicConfig& AmpChain::micConfig (int type)
{
    //                       lowF    lowDb  peakF   peakDb peakQ highF     highDb
    static const MicConfig sm57  { 150.0f, -2.5f, 5000.0f,  4.0f, 1.0f,  9000.0f, -2.0f };
    static const MicConfig r121  { 200.0f,  2.0f, 3000.0f, -1.5f, 0.8f,  6000.0f, -6.0f };
    static const MicConfig md421 { 120.0f,  1.0f, 4000.0f,  3.0f, 1.2f, 10000.0f, -1.0f };
    static const MicConfig u87   { 100.0f,  0.0f, 2500.0f,  1.0f, 0.7f,  8000.0f,  2.5f };

    switch (type)
    {
        case 1:  return r121;
        case 2:  return md421;
        case 3:  return u87;
        default: return sm57;
    }
}

void AmpChain::prepare (double sr, int maxBlockSize)
{
    sampleRate = sr;
    oversampler = std::make_unique<juce::dsp::Oversampling<float>> (
        1, osFactorLog2, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true, false);
    oversampler->initProcessing ((size_t) maxBlockSize);
    osRate = sr * (double) (1 << osFactorLog2);

    auto coef = [sr] (float msec) { return 1.0f - std::exp (-1.0f / (float) (sr * msec * 0.001)); };
    gateAtk = coef (0.5f);  gateRel = coef (60.0f);
    gateOpen = coef (1.0f); gateClose = coef (80.0f);
    compAtk = coef (3.0f);  compRel = coef (150.0f);

    for (auto* v : { &stageGain, &odDrive, &odLevel, &distDrive, &distLevel })
        v->reset (osRate, 0.05);
    for (auto* v : { &masterGain, &outTrim, &micMix })
        v->reset (sr, 0.05);

    convolution.prepare ({ sr, (juce::uint32) maxBlockSize, 1 });

    filtersInitialised = false;
    updateFilters (true);
    setSettings (settings);
    for (auto* v : { &stageGain, &odDrive, &odLevel, &distDrive, &distLevel, &masterGain, &outTrim, &micMix })
        v->setCurrentAndTargetValue (v->getTargetValue());
    reset();
}

void AmpChain::reset()
{
    gateEnv = 0.0f; gateGain = 0.0f; gateIsOpen = false; compEnv = 0.0f; // gate mulai tertutup: tanpa dengung saat start
    if (oversampler) oversampler->reset();

    for (auto* f : { &odHpf, &odLpf, &distHpf, &distLpf, &preHpf, &preMid, &toneBass, &toneMid, &toneTreble,
                     &tonePresence, &cabHpf, &cabRes, &cabDip, &cabPres, &cabLpf1, &cabLpf2,
                     &mic1Low, &mic1Peak, &mic1High, &mic2Low, &mic2Peak, &mic2High, &dcBlock })
        f->reset();
    for (int i = 0; i < maxStages; ++i) { stageDc[i].reset(); stageLpf[i].reset(); }
    for (auto& f : eq) f.reset();
    convolution.reset();
}

void AmpChain::setSettings (const AmpSettings& s)
{
    settings = s;
    updateFilters (false);

    const auto& cfg = modeConfig (settings.ampType);
    const float g01 = juce::jlimit (0.0f, 10.0f, settings.gain) / 10.0f;
    const float drive = 1.0f + (cfg.maxDrive - 1.0f) * g01 * g01;
    stageGain.setTargetValue (std::pow (drive, 1.0f / (float) cfg.stages));

    odDrive.setTargetValue (1.0f + settings.odDrive * 30.0f);
    odLevel.setTargetValue (juce::Decibels::decibelsToGain (settings.odLevelDb));
    distDrive.setTargetValue (1.0f + settings.distDrive * 150.0f);
    distLevel.setTargetValue (juce::Decibels::decibelsToGain (settings.distLevelDb));

    // Master 0..10 -> -30 dB .. +6 dB
    masterGain.setTargetValue (juce::Decibels::decibelsToGain (-30.0f + settings.master * 3.6f));
    outTrim.setTargetValue (juce::Decibels::decibelsToGain (cfg.outTrimDb - 10.0f)); // headroom untuk DAW
    micMix.setTargetValue (juce::jlimit (0.0f, 1.0f, settings.micMix / 100.0f));
}

void AmpChain::updateFilters (bool force)
{
    const auto& s = settings;
    const auto& l = lastSettings;
    const auto& cfg = modeConfig (s.ampType);
    const double osr = osRate, sr = sampleRate;
    auto knobDb = [] (float k, float range) { return (k - 5.0f) / 5.0f * range; };
    auto db = [] (float d) { return juce::Decibels::decibelsToGain (d); };

    force = force || ! filtersInitialised;

    if (force || s.ampType != l.ampType)
    {
        *preHpf.coefficients = *Coefs::makeHighPass (osr, cfg.preHpf, 0.6f);
        *preMid.coefficients = *Coefs::makePeakFilter (osr, cfg.preMidFreq, cfg.preMidQ, db (cfg.preMidGainDb));
        for (int i = 0; i < maxStages; ++i)
        {
            *stageDc[i].coefficients  = *Coefs::makeFirstOrderHighPass (osr, 25.0f);
            *stageLpf[i].coefficients = *Coefs::makeFirstOrderLowPass (osr, cfg.stageLpf);
        }
    }

    if (force || s.odTone != l.odTone)
    {
        *odHpf.coefficients = *Coefs::makeHighPass (osr, 450.0f, 0.6f);
        *odLpf.coefficients = *Coefs::makeLowPass (osr, 1500.0f + s.odTone * 5500.0f, 0.707f);
    }
    if (force || s.distTone != l.distTone)
    {
        *distHpf.coefficients = *Coefs::makeHighPass (osr, 120.0f, 0.7f);
        *distLpf.coefficients = *Coefs::makeLowPass (osr, 1200.0f + s.distTone * 7000.0f, 0.707f);
    }

    if (force || s.bass != l.bass)
        *toneBass.coefficients = *Coefs::makeLowShelf (sr, 110.0f, 0.7f, db (knobDb (s.bass, 12.0f)));
    if (force || s.mid != l.mid || s.ampType != l.ampType)
        *toneMid.coefficients = *Coefs::makePeakFilter (sr, cfg.toneMidFreq, 0.7f, db (knobDb (s.mid, 12.0f)));
    if (force || s.treble != l.treble)
        *toneTreble.coefficients = *Coefs::makeHighShelf (sr, 3000.0f, 0.7f, db (knobDb (s.treble, 12.0f)));
    if (force || s.presence != l.presence)
        *tonePresence.coefficients = *Coefs::makePeakFilter (sr, 4500.0f, 0.8f, db (knobDb (s.presence, 9.0f)));

    for (int b = 0; b < 5; ++b)
        if (force || s.eq[b] != l.eq[b])
        {
            if (b == 0)      *eq[b].coefficients = *Coefs::makeLowShelf (sr, eqFreqs[b], 0.7f, db (s.eq[b]));
            else if (b == 4) *eq[b].coefficients = *Coefs::makeHighShelf (sr, eqFreqs[b], 0.7f, db (s.eq[b]));
            else             *eq[b].coefficients = *Coefs::makePeakFilter (sr, eqFreqs[b], 1.0f, db (s.eq[b]));
        }

    if (force || s.cabType != l.cabType)
    {
        const auto& c = cabConfig (s.cabType);
        *cabHpf.coefficients  = *Coefs::makeHighPass (sr, c.hpf, 0.7f);
        *cabRes.coefficients  = *Coefs::makePeakFilter (sr, c.resF, 1.2f, db (c.resDb));
        *cabDip.coefficients  = *Coefs::makePeakFilter (sr, c.dipF, 1.0f, db (c.dipDb));
        *cabPres.coefficients = *Coefs::makePeakFilter (sr, c.presF, 1.0f, db (c.presDb));
        *cabLpf1.coefficients = *Coefs::makeLowPass (sr, c.lpf1, 0.75f);
        *cabLpf2.coefficients = *Coefs::makeLowPass (sr, c.lpf2, 0.6f);
    }

    auto setMic = [&] (int type, Filter& lo, Filter& pk, Filter& hi)
    {
        const auto& m = micConfig (type);
        *lo.coefficients = *Coefs::makeLowShelf (sr, m.lowF, 0.7f, db (m.lowDb));
        *pk.coefficients = *Coefs::makePeakFilter (sr, m.peakF, m.peakQ, db (m.peakDb));
        *hi.coefficients = *Coefs::makeHighShelf (sr, m.highF, 0.7f, db (m.highDb));
    };
    if (force || s.mic1 != l.mic1) setMic (s.mic1, mic1Low, mic1Peak, mic1High);
    if (force || s.mic2 != l.mic2) setMic (s.mic2, mic2Low, mic2Peak, mic2High);

    if (force)
        *dcBlock.coefficients = *Coefs::makeFirstOrderHighPass (sr, 15.0f);

    lastSettings = s;
    filtersInitialised = true;
}

float AmpChain::processGate (float x)
{
    const float level = std::abs (x);
    gateEnv += (level > gateEnv ? gateAtk : gateRel) * (level - gateEnv);

    if (settings.gateThreshDb <= -89.5f)
        gateIsOpen = true;
    else
    {
        const float open  = juce::Decibels::decibelsToGain (settings.gateThreshDb);
        const float close = open * 0.6f; // histeresis
        if (gateIsOpen && gateEnv < close)       gateIsOpen = false;
        else if (! gateIsOpen && gateEnv > open) gateIsOpen = true;
    }

    const float target = gateIsOpen ? 1.0f : 0.0f;
    gateGain += (target > gateGain ? gateOpen : gateClose) * (target - gateGain);
    return x * gateGain;
}

float AmpChain::processComp (float x)
{
    const float level = std::abs (x);
    compEnv += (level > compEnv ? compAtk : compRel) * (level - compEnv);

    constexpr float ratio = 6.0f;
    const float thr = -10.0f - settings.compSustain * 3.5f;
    const float envDb = juce::Decibels::gainToDecibels (compEnv, -120.0f);
    const float over = envDb - thr;
    const float grDb = over > 0.0f ? -over * (1.0f - 1.0f / ratio) : 0.0f;
    const float makeup = -thr * (1.0f - 1.0f / ratio) * 0.6f + settings.compLevelDb;
    return x * juce::Decibels::decibelsToGain (grDb + makeup);
}

void AmpChain::process (float* data, int numSamples)
{
    const auto s = settings;

    // 1) Gate + Compressor
    for (int i = 0; i < numSamples; ++i)
    {
        float x = processGate (data[i]);
        if (s.compOn) x = processComp (x);
        data[i] = x;
    }

    // 2) Overdrive, Distortion, Preamp — oversampled 2x/4x supaya distorsi halus
    float* chans[1] = { data };
    juce::dsp::AudioBlock<float> block (chans, 1, (size_t) numSamples);
    auto up = oversampler->processSamplesUp (block);
    float* os = up.getChannelPointer (0);
    const int osN = (int) up.getNumSamples();

    const auto& cfg = modeConfig (s.ampType);
    const float biasOffset = std::tanh (cfg.bias);

    for (int i = 0; i < osN; ++i)
    {
        float x = os[i];

        const float odD = odDrive.getNextValue(), odL = odLevel.getNextValue();
        if (s.odOn)
        {
            x = odHpf.processSample (x);
            x = std::tanh (odD * x) / std::sqrt (odD);
            x = odLpf.processSample (x) * odL * 1.8f;
        }

        const float dD = distDrive.getNextValue(), dL = distLevel.getNextValue();
        if (s.distOn)
        {
            x = distHpf.processSample (x) * dD;
            x = juce::jlimit (-1.0f, 1.0f, x);
            x = 1.5f * x - 0.5f * x * x * x;   // hard-ish clip (kubik)
            x = distLpf.processSample (x) * dL * 0.5f;
        }

        const float g = stageGain.getNextValue();
        if (s.ampOn)
        {
            x = preHpf.processSample (x);
            x = preMid.processSample (x);
            for (int st = 0; st < cfg.stages; ++st)
            {
                x = std::tanh (g * x + cfg.bias) - biasOffset; // asimetris seperti tabung
                x = stageDc[st].processSample (x);
                x = stageLpf[st].processSample (x);
            }
        }

        os[i] = x;
    }

    oversampler->processSamplesDown (block);

    // 3) Tone stack, EQ, Cabinet
    const bool useIR = s.cabOn && irLoaded.load();
    for (int i = 0; i < numSamples; ++i)
    {
        float x = data[i];
        const float mg = masterGain.getNextValue();
        const float trim = outTrim.getNextValue();
        const float mix = micMix.getNextValue();

        if (s.ampOn)
        {
            x = toneBass.processSample (x);
            x = toneMid.processSample (x);
            x = toneTreble.processSample (x);
            x = tonePresence.processSample (x);
            x *= mg * trim;
        }

        if (s.eqOn)
            for (auto& f : eq)
                x = f.processSample (x);

        if (s.cabOn && ! useIR)
        {
            x = cabHpf.processSample (x);
            x = cabRes.processSample (x);
            x = cabDip.processSample (x);
            x = cabPres.processSample (x);
            x = cabLpf1.processSample (x);
            x = cabLpf2.processSample (x);

            const float a = mic1High.processSample (mic1Peak.processSample (mic1Low.processSample (x)));
            const float b = mic2High.processSample (mic2Peak.processSample (mic2Low.processSample (x)));
            x = a * (1.0f - mix) + b * mix;
        }

        data[i] = dcBlock.processSample (x);
    }

    if (useIR)
    {
        juce::dsp::ProcessContextReplacing<float> ctx (block);
        convolution.process (ctx);
    }
}

int AmpChain::getLatencyInSamples() const
{
    return oversampler ? juce::roundToInt (oversampler->getLatencyInSamples()) : 0;
}

void AmpChain::loadImpulseResponse (const juce::File& file)
{
    if (! file.existsAsFile())
        return;

    convolution.loadImpulseResponse (file, juce::dsp::Convolution::Stereo::no,
                                     juce::dsp::Convolution::Trim::yes, 0,
                                     juce::dsp::Convolution::Normalise::yes);
    irLoaded = true;
}

void AmpChain::clearImpulseResponse()
{
    irLoaded = false;
}

} // namespace jnamp
