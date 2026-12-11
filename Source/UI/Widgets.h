#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "JNLookAndFeel.h"

namespace jnui
{

using APVTS = juce::AudioProcessorValueTreeState;

// Isi ComboBox dari daftar pilihan parameter
void fillComboFromParameter (juce::ComboBox&, APVTS&, const juce::String& paramId);

//==============================================================================
class IconButton : public juce::Button
{
public:
    IconButton (Icon i, const juce::String& tooltip);
    void paintButton (juce::Graphics&, bool over, bool down) override;
    Icon icon;
};

//==============================================================================
// Saklar toggle logam ON/OFF (seperti di amp)
class ToggleSwitch : public juce::ToggleButton
{
public:
    ToggleSwitch() = default;
    void paintButton (juce::Graphics&, bool over, bool down) override;
};

//==============================================================================
class LabeledKnob : public juce::Component
{
public:
    LabeledKnob (APVTS&, const juce::String& paramId, const juce::String& title,
                 const juce::String& minText = "0", const juce::String& maxText = "10");
    void paint (juce::Graphics&) override;
    void resized() override;

    juce::Slider slider;
    bool showTitle = true;

private:
    juce::String title, minText, maxText;
    std::unique_ptr<APVTS::SliderAttachment> attachment;
};

//==============================================================================
class Fader : public juce::Component
{
public:
    Fader (APVTS&, const juce::String& paramId, const juce::String& title);
    void paint (juce::Graphics&) override;
    void resized() override;

    juce::Slider slider;

private:
    juce::String title;
    std::unique_ptr<APVTS::SliderAttachment> attachment;
};

//==============================================================================
class LabeledCombo : public juce::Component
{
public:
    LabeledCombo (APVTS&, const juce::String& paramId, const juce::String& title);
    void paint (juce::Graphics&) override;
    void resized() override;

    juce::ComboBox combo;

private:
    juce::String title;
    std::unique_ptr<APVTS::ComboBoxAttachment> attachment;
};

//==============================================================================
class PresetSelector : public juce::Component
{
public:
    void paint (juce::Graphics&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void setPreset (const juce::String& name, bool dirty);

    std::function<void()> onClick;

private:
    juce::String presetName;
    bool isDirty = false;
};

//==============================================================================
class Pedal : public juce::Component, public juce::SettableTooltipClient
{
public:
    Pedal (APVTS&, const juce::String& name, juce::Colour colour,
           const juce::String& onId, const juce::String& knobA, const juce::String& knobB);
    void paint (juce::Graphics&) override;
    void mouseUp (const juce::MouseEvent&) override;

    bool selected = false;
    std::function<void()> onSelect;

private:
    juce::Rectangle<float> footswitchArea() const;
    float value01 (const juce::String& id) const;

    APVTS& apvts;
    juce::String name, onId, knobA, knobB;
    juce::Colour colour;
};

//==============================================================================
class OutputMeter : public juce::Component
{
public:
    void paint (juce::Graphics&) override;
    void pushPeak (float linearPeak);

private:
    float levelDb = -60.0f;
};

//==============================================================================
// Tombol huruf kecil untuk A/B compare
class LetterButton : public juce::Button
{
public:
    LetterButton (const juce::String& letter, const juce::String& tooltip);
    void paintButton (juce::Graphics&, bool over, bool down) override;
};

//==============================================================================
class SidebarButton : public juce::Button
{
public:
    SidebarButton (Icon i, const juce::String& text);
    void paintButton (juce::Graphics&, bool over, bool down) override;

private:
    Icon icon;
};

} // namespace jnui
