#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "DSP/AmpChain.h"

class JNStudioAmpProcessor : public juce::AudioProcessor,
                             private juce::Timer
{
public:
    JNStudioAmpProcessor();
    ~JNStudioAmpProcessor() override { stopTimer(); }

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorParameter* getBypassParameter() const override { return apvts.getParameter ("bypass"); }

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }   // Program Change & CC untuk ganti preset
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 3.0; }

    // Program host = preset pabrik
    int getNumPrograms() override;
    int getCurrentProgram() override { return juce::jmax (0, currentFactory); }
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // ===== Preset (pabrik + user) — dipanggil dari message thread =====
    juce::StringArray getAllPresetNames() const;
    int  getNumFactoryPresets() const;
    static juce::StringArray getFactoryCategories();
    static juce::String getFactoryCategory (int index);
    int  getCurrentPresetIndex() const   { return currentPresetIndex; }
    juce::String getCurrentPresetName() const { return currentPresetName; }
    bool isCurrentPresetUser() const     { return currentPresetIndex >= getNumFactoryPresets(); }
    bool isPresetDirty() const;
    void loadPreset (int index);
    void stepPreset (int delta);
    bool saveUserPreset (const juce::String& name);
    bool deleteCurrentUserPreset();
    void resetToDefault();
    static juce::File getUserPresetFolder();

    // ===== Impulse Response kabinet =====
    void loadImpulseResponse (const juce::File& file);
    void clearImpulseResponse();
    juce::String getImpulseResponseName() const { return irFile.getFileNameWithoutExtension(); }

    float popOutputPeak() { return outputPeak.exchange (0.0f); }

    // ===== Kualitas oversampling (message thread) =====
    enum QualityMode { qualityEco = 0, qualityHigh = 1, qualityAuto = 2 };
    int  getQualityMode() const { return qualityMode; }
    void setQualityMode (int mode);
    bool isRunningHighQuality() const { return amp.getOversamplingLog2() >= 2; }

    // ===== A/B compare (message thread) =====
    int  getActiveSlot() const { return activeSlot; }
    void switchToSlot (int slot);
    void copyActiveSlotToOther();

    // ===== Tuner =====
    void setTunerActive (bool shouldBeActive) { tunerActive = shouldBeActive; }
    bool isTunerActive() const { return tunerActive.load(); }
    std::atomic<bool> tunerMute { true };
    std::atomic<float> tunerReference { 440.0f };
    // Salin sampel input terbaru (sudah didesimasi) untuk deteksi nada. Mengembalikan sample rate-nya.
    double getTunerSamples (float* dest, int numSamples) const;
    static constexpr int tunerBufferSize = 8192;

    // ===== MIDI =====
    // Program Change n -> preset ke-(n+1). CC80 = preset berikutnya, CC81 = sebelumnya, CC82 = A/B.
    static constexpr int ccNextPreset = 80, ccPrevPreset = 81, ccToggleAB = 82;
    void processPendingMidiRequests();   // dipanggil timer (message thread)

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    juce::UndoManager undoManager;
    juce::AudioProcessorValueTreeState apvts;

private:
    float p (const char* id) const { return apvts.getRawParameterValue (id)->load(); }
    bool  on (const char* id) const { return p (id) > 0.5f; }
    juce::Array<juce::File> getUserPresetFiles() const;
    void timerCallback() override;
    void handleMidi (const juce::MidiBuffer&);
    void captureTuner (const float* mono, int n);
    void takeSnapshot();
    void applyState (const juce::ValueTree& state);

    jnamp::AmpChain amp;
    juce::AudioBuffer<float> monoBuffer;

    juce::dsp::Chorus<float> chorus;
    juce::dsp::Reverb roomVerb, reverb;
    bool reverbWasOn = false, roomWasOn = false;

    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Linear> delayLine { 192000 * 2 };
    juce::SmoothedValue<float> delaySamples, delayMix, outputGain;
    float delayLp[2] { 0.0f, 0.0f };
    float delayLpCoef = 0.5f;

    std::atomic<float> outputPeak { 0.0f };

    // Kualitas
    int qualityMode = qualityHigh;
    int lastBlockSize = 0;

    // A/B
    struct Slot { juce::ValueTree state; juce::String name; int index = -1; std::vector<float> snap; bool valid = false; };
    Slot slots[2];
    int activeSlot = 0;
    void captureSlot (int slot);

    // Tuner (ring buffer hasil desimasi, ditulis audio thread)
    std::atomic<bool> tunerActive { false };
    std::vector<float> tunerBuffer = std::vector<float> ((size_t) tunerBufferSize, 0.0f);
    std::atomic<int> tunerWritePos { 0 };
    int tunerDecim = 2, tunerDecimCount = 0;
    float tunerAccum = 0.0f;

    // Permintaan MIDI dari audio thread -> diproses di message thread
    std::atomic<int> pendingProgram { -1 }, pendingStep { 0 }, pendingAB { 0 };

    juce::File irFile;
    int currentFactory = 0;
    int currentPresetIndex = 0;
    juce::String currentPresetName;
    std::vector<float> snapshot;
    double currentSampleRate = 44100.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (JNStudioAmpProcessor)
};
