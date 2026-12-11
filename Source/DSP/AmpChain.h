#pragma once

#include <juce_dsp/juce_dsp.h>
#include <atomic>

// Rantai mono:
// Noise Gate -> Compressor -> [oversampled: Overdrive -> Distortion -> Preamp]
//            -> Tone Stack + Master -> EQ 5-band -> Cabinet (+ Mic 1/2) atau IR
namespace jnamp
{

struct AmpSettings
{
    float gateThreshDb = -90.0f;   // -90 = gate mati

    bool  compOn = false;
    float compSustain = 5.0f;      // 0..10
    float compLevelDb = 0.0f;

    bool  odOn = false;
    float odDrive = 0.3f, odTone = 0.5f, odLevelDb = 0.0f;

    bool  distOn = false;
    float distDrive = 0.5f, distTone = 0.5f, distLevelDb = 0.0f;

    bool  ampOn = true;
    int   ampType = 1;             // 0 Clean, 1 British Drive, 2 Pop Punk, 3 Metal
    float gain = 6.0f, bass = 5.0f, mid = 5.0f, treble = 5.0f, presence = 5.0f, master = 7.0f;

    bool  eqOn = false;
    float eq[5] { 0, 0, 0, 0, 0 }; // dB

    bool  cabOn = true;
    int   cabType = 0, mic1 = 0, mic2 = 1;
    float micMix = 30.0f;          // 0..100
};

class AmpChain
{
public:
    static const juce::StringArray ampTypeNames, cabTypeNames, micNames;
    static constexpr float eqFreqs[5] { 100.0f, 400.0f, 800.0f, 2000.0f, 5000.0f };

    void prepare (double sampleRate, int maxBlockSize);
    void reset();
    void setSettings (const AmpSettings& s);
    void process (float* data, int numSamples);

    int  getLatencyInSamples() const;

    // 1 = 2x (Eco, CPU ringan), 2 = 4x (High). Berlaku pada prepare() berikutnya.
    void setOversamplingLog2 (int f) { osFactorLog2 = juce::jlimit (1, 2, f); }
    int  getOversamplingLog2() const { return osFactorLog2; }

    void loadImpulseResponse (const juce::File& file);
    void clearImpulseResponse();
    bool hasImpulseResponse() const { return irLoaded.load(); }

private:
    using Filter = juce::dsp::IIR::Filter<float>;
    using Coefs  = juce::dsp::IIR::Coefficients<float>;

    struct ModeConfig { float preHpf, preMidFreq, preMidGainDb, preMidQ, maxDrive; int stages; float bias, stageLpf, toneMidFreq, outTrimDb; };
    struct CabConfig  { float hpf, resF, resDb, dipF, dipDb, presF, presDb, lpf1, lpf2; };
    struct MicConfig  { float lowF, lowDb, peakF, peakDb, peakQ, highF, highDb; };

    static const ModeConfig& modeConfig (int type);
    static const CabConfig&  cabConfig (int type);
    static const MicConfig&  micConfig (int type);

    void updateFilters (bool force);
    float processGate (float x);
    float processComp (float x);

    double sampleRate = 44100.0, osRate = 176400.0;
    int osFactorLog2 = 2;  // 4x oversampling (High)
    std::unique_ptr<juce::dsp::Oversampling<float>> oversampler;

    AmpSettings settings, lastSettings;
    bool filtersInitialised = false;

    // Gate & compressor
    float gateEnv = 0, gateGain = 1, gateAtk = 0, gateRel = 0, gateOpen = 0, gateClose = 0;
    bool  gateIsOpen = true;
    float compEnv = 0, compAtk = 0, compRel = 0;

    // Oversampled-rate filters
    Filter odHpf, odLpf, distHpf, distLpf, preHpf, preMid;
    static constexpr int maxStages = 4;
    Filter stageDc[maxStages], stageLpf[maxStages];
    juce::SmoothedValue<float> stageGain, odDrive, odLevel, distDrive, distLevel;

    // Base-rate filters
    Filter toneBass, toneMid, toneTreble, tonePresence;
    Filter eq[5];
    Filter cabHpf, cabRes, cabDip, cabPres, cabLpf1, cabLpf2;
    Filter mic1Low, mic1Peak, mic1High, mic2Low, mic2Peak, mic2High;
    Filter dcBlock;
    juce::SmoothedValue<float> masterGain, outTrim, micMix;

    juce::dsp::Convolution convolution;
    std::atomic<bool> irLoaded { false };
};

} // namespace jnamp
