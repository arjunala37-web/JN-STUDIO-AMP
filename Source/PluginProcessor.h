#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "DSP/AmpChain.h"

class JNStudioAmpProcessor : public juce::AudioProcessor
{
public:
    JNStudioAmpProcessor();
    ~JNStudioAmpProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorParameter* getBypassParameter() const override { return apvts.getParameter ("bypass"); }

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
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

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    juce::UndoManager undoManager;
    juce::AudioProcessorValueTreeState apvts;

private:
    float p (const char* id) const { return apvts.getRawParameterValue (id)->load(); }
    bool  on (const char* id) const { return p (id) > 0.5f; }
    juce::Array<juce::File> getUserPresetFiles() const;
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

    juce::File irFile;
    int currentFactory = 0;
    int currentPresetIndex = 0;
    juce::String currentPresetName;
    std::vector<float> snapshot;
    double currentSampleRate = 44100.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (JNStudioAmpProcessor)
};
