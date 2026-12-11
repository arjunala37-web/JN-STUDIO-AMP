#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace jnui
{

namespace Colours
{
    const juce::Colour bg        { 0xff0f0f11 };
    const juce::Colour header    { 0xff141416 };
    const juce::Colour sidebar   { 0xff121214 };
    const juce::Colour panel     { 0xff19191c };
    const juce::Colour panelEdge { 0xff2c2c30 };
    const juce::Colour box       { 0xff1c1c1f };
    const juce::Colour orange    { 0xffff8a1c };
    const juce::Colour orangeDk  { 0xffc85a0c };
    const juce::Colour text      { 0xffececec };
    const juce::Colour textDim   { 0xff9a9aa0 };
    const juce::Colour textFaint { 0xff5c5c62 };
    const juce::Colour black     { 0xff000000 };
    const juce::Colour white     { 0xffffffff };
}

enum class Icon
{
    prev, next, save, trash, undo, redo, gear, power,
    amp, cabinet, pedals, irLoader, eq, compressor, reverb, delay, modulation,
    mic, arrowLeft, tuner, copy
};

juce::Font font (float size, bool bold = false, bool italic = false);

void drawIcon (juce::Graphics&, Icon, juce::Rectangle<float> area, juce::Colour colour);
void drawLogo (juce::Graphics&, juce::Rectangle<float> area, bool withStudio, float alpha = 1.0f);
void drawHeaderLogo (juce::Graphics&, juce::Rectangle<float> area);
void drawScrew (juce::Graphics&, juce::Point<float> centre, float radius);
void drawGuitar (juce::Graphics&, juce::Rectangle<float> area);
void drawMiniCab (juce::Graphics&, juce::Rectangle<float> area, bool glow);
void drawTexture (juce::Graphics&, juce::Rectangle<float> area, float spacing, float alpha);
void drawInsetPanel (juce::Graphics&, juce::Rectangle<float> area, float corner = 10.0f);
void drawSmallKnob (juce::Graphics&, juce::Point<float> centre, float radius, float value01);

class LookAndFeel : public juce::LookAndFeel_V4
{
public:
    LookAndFeel();

    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos,
                           float startAngle, float endAngle, juce::Slider&) override;
    void drawLinearSlider (juce::Graphics&, int x, int y, int w, int h, float pos, float minPos, float maxPos,
                           juce::Slider::SliderStyle, juce::Slider&) override;
    void drawComboBox (juce::Graphics&, int w, int h, bool down, int bx, int by, int bw, int bh, juce::ComboBox&) override;
    void positionComboBoxText (juce::ComboBox&, juce::Label&) override;
    juce::Font getComboBoxFont (juce::ComboBox&) override;
    juce::Font getPopupMenuFont() override;
    void drawPopupMenuBackground (juce::Graphics&, int w, int h) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool over, bool down) override;
    juce::Font getTextButtonFont (juce::TextButton&, int) override;
    juce::Label* createSliderTextBox (juce::Slider&) override;
    void drawBubble (juce::Graphics&, juce::BubbleComponent&, const juce::Point<float>& tip, const juce::Rectangle<float>& body) override;
    juce::Font getSliderPopupFont (juce::Slider&) override;
};

} // namespace jnui
