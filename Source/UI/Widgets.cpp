#include "Widgets.h"

namespace jnui
{

using namespace juce;

void fillComboFromParameter (ComboBox& box, APVTS& apvts, const String& id)
{
    if (auto* choice = dynamic_cast<AudioParameterChoice*> (apvts.getParameter (id)))
        box.addItemList (choice->choices, 1);
}

//==============================================================================
IconButton::IconButton (Icon i, const String& tooltip) : Button (tooltip), icon (i)
{
    setTooltip (tooltip);
    setMouseCursor (MouseCursor::PointingHandCursor);
}

void IconButton::paintButton (Graphics& g, bool over, bool down)
{
    Colour c = ! isEnabled() ? Colours::textFaint
             : down          ? Colours::orange
             : over          ? Colours::white
                             : Colours::textDim;

    if (icon == Icon::power)
        c = getToggleState() ? (over ? Colours::orange.brighter (0.3f) : Colours::orange) : Colours::textFaint;

    auto area = getLocalBounds().toFloat().reduced ((float) getHeight() * 0.22f);
    if (icon == Icon::power && getToggleState())
    {
        g.setColour (Colours::orange.withAlpha (0.12f));
        g.fillEllipse (getLocalBounds().toFloat().reduced (2.0f));
    }
    drawIcon (g, icon, area, c);
}

//==============================================================================
LetterButton::LetterButton (const String& letter, const String& tooltip) : Button (letter)
{
    setTooltip (tooltip);
    setMouseCursor (MouseCursor::PointingHandCursor);
}

void LetterButton::paintButton (Graphics& g, bool over, bool down)
{
    auto b = getLocalBounds().toFloat().reduced (1.5f);
    const bool sel = getToggleState();
    if (sel)
    {
        g.setGradientFill (ColourGradient (Colours::orange, 0, b.getY(), Colours::orangeDk, 0, b.getBottom(), false));
        g.fillRoundedRectangle (b, 6.0f);
    }
    else
    {
        g.setColour (over ? Colour (0xff2a2a2e) : Colour (0xff202023));
        g.fillRoundedRectangle (b, 6.0f);
        g.setColour (Colour (0xff35353a));
        g.drawRoundedRectangle (b, 6.0f, 1.0f);
    }
    g.setColour (sel ? Colours::black : (over || down ? Colours::white : Colours::textDim));
    g.setFont (font (16.0f, true));
    g.drawText (getButtonText(), b, Justification::centred);
}

//==============================================================================
void ToggleSwitch::paintButton (Graphics& g, bool over, bool)
{
    auto b = getLocalBounds().toFloat();
    const bool on = getToggleState();

    g.setFont (font (12.0f, true));
    g.setColour (on ? Colours::text : Colours::textDim);
    g.drawText ("ON", b.removeFromTop (16.0f), Justification::centred);
    g.setColour (on ? Colours::textDim : Colours::text);
    g.drawText ("OFF", b.removeFromBottom (16.0f), Justification::centred);

    const auto c = b.getCentre();
    const float r = jmin (b.getWidth(), b.getHeight()) * 0.28f;

    // Mur heksagonal
    Path hex;
    hex.addPolygon (c, 6, r * 1.25f, 0.0f);
    g.setGradientFill (ColourGradient (Colour (0xff8c8c8c), c.x, c.y - r, Colour (0xff2b2b2b), c.x, c.y + r, false));
    g.fillPath (hex);
    g.setColour (Colour (0xff111111));
    g.fillEllipse (Rectangle<float> (r * 1.3f, r * 1.3f).withCentre (c));

    // Tuas
    const float dir = on ? -1.0f : 1.0f;
    const auto tip = c.translated (0, dir * r * 1.6f);
    Path lever;
    lever.startNewSubPath (c);
    lever.lineTo (tip);
    g.setColour (Colours::black.withAlpha (0.5f));
    g.strokePath (lever, PathStrokeType (r * 0.7f, PathStrokeType::curved, PathStrokeType::rounded), AffineTransform::translation (1.5f, 1.5f));
    g.setGradientFill (ColourGradient (Colour (0xffe6e6e6), c.x - r * 0.4f, 0, Colour (0xff6a6a6a), c.x + r * 0.4f, 0, false));
    g.strokePath (lever, PathStrokeType (r * 0.6f, PathStrokeType::curved, PathStrokeType::rounded));
    g.fillEllipse (Rectangle<float> (r * 0.9f, r * 0.9f).withCentre (tip));

    if (over)
    {
        g.setColour (Colours::orange.withAlpha (0.3f));
        g.drawEllipse (Rectangle<float> (r * 2.8f, r * 2.8f).withCentre (c), 1.0f);
    }
}

//==============================================================================
LabeledKnob::LabeledKnob (APVTS& apvts, const String& id, const String& t, const String& mn, const String& mx)
    : title (t), minText (mn), maxText (mx)
{
    slider.setSliderStyle (Slider::RotaryHorizontalVerticalDrag);
    slider.setRotaryParameters (MathConstants<float>::pi * 1.25f, MathConstants<float>::pi * 2.75f, true);
    slider.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
    slider.setPopupDisplayEnabled (true, true, nullptr);
    slider.setMouseCursor (MouseCursor::PointingHandCursor);
    addAndMakeVisible (slider);
    attachment = std::make_unique<APVTS::SliderAttachment> (apvts, id, slider);

    if (auto* param = apvts.getParameter (id))
        slider.setDoubleClickReturnValue (true, param->convertFrom0to1 (param->getDefaultValue()));
}

void LabeledKnob::paint (Graphics& g)
{
    auto b = getLocalBounds().toFloat();
    if (showTitle)
    {
        g.setColour (Colours::text);
        g.setFont (font (13.0f, true));
        g.drawText (title, b.removeFromTop (18.0f), Justification::centred);
    }
    auto bottom = b.removeFromBottom (14.0f);
    const auto knob = slider.getBounds().toFloat();
    const float off = knob.getWidth() * 0.36f;
    g.setColour (Colours::text.withAlpha (0.8f));
    g.setFont (font (11.0f));
    g.drawText (minText, Rectangle<float> (knob.getCentreX() - off - 15.0f, bottom.getY(), 30.0f, 14.0f), Justification::centred);
    g.drawText (maxText, Rectangle<float> (knob.getCentreX() + off - 15.0f, bottom.getY(), 30.0f, 14.0f), Justification::centred);
}

void LabeledKnob::resized()
{
    auto b = getLocalBounds();
    if (showTitle) b.removeFromTop (20);
    b.removeFromBottom (8);
    const int size = jmin (b.getWidth(), b.getHeight());
    slider.setBounds (b.withSizeKeepingCentre (size, size));
}

//==============================================================================
Fader::Fader (APVTS& apvts, const String& id, const String& t) : title (t)
{
    slider.setSliderStyle (Slider::LinearVertical);
    slider.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
    slider.setPopupDisplayEnabled (true, true, nullptr);
    addAndMakeVisible (slider);
    attachment = std::make_unique<APVTS::SliderAttachment> (apvts, id, slider);
    if (auto* param = apvts.getParameter (id))
        slider.setDoubleClickReturnValue (true, param->convertFrom0to1 (param->getDefaultValue()));
    slider.onValueChange = [this] { repaint(); };
}

void Fader::paint (Graphics& g)
{
    auto b = getLocalBounds().toFloat();
    g.setFont (font (11.0f, true));
    g.setColour (Colours::orange);
    g.drawText (String (slider.getValue(), 1) + " dB", b.removeFromTop (14.0f), Justification::centred);
    g.setColour (Colours::text);
    g.drawText (title, b.removeFromBottom (14.0f), Justification::centred);
}

void Fader::resized()
{
    slider.setBounds (getLocalBounds().reduced (0, 16));
}

//==============================================================================
LabeledCombo::LabeledCombo (APVTS& apvts, const String& id, const String& t) : title (t)
{
    fillComboFromParameter (combo, apvts, id);
    addAndMakeVisible (combo);
    attachment = std::make_unique<APVTS::ComboBoxAttachment> (apvts, id, combo);
}

void LabeledCombo::paint (Graphics& g)
{
    g.setColour (Colours::text);
    g.setFont (font (13.0f, true));
    g.drawText (title, getLocalBounds().removeFromTop (20), Justification::centredLeft);
}

void LabeledCombo::resized()
{
    auto b = getLocalBounds();
    b.removeFromTop (24);
    combo.setBounds (b.removeFromTop (34));
}

//==============================================================================
void PresetSelector::setPreset (const String& name, bool dirty)
{
    if (name != presetName || dirty != isDirty)
    {
        presetName = name;
        isDirty = dirty;
        repaint();
    }
}

void PresetSelector::paint (Graphics& g)
{
    auto b = getLocalBounds().toFloat();
    g.setFont (font (15.0f));
    g.setColour (Colours::textDim);
    g.drawText ("Preset :", b.removeFromLeft (76.0f), Justification::centredLeft);

    auto arrow = b.removeFromRight (30.0f);
    g.setColour (Colours::text);
    g.drawText (presetName + (isDirty ? " *" : ""), b, Justification::centredLeft, true);

    Path chevron;
    const auto c = arrow.getCentre();
    chevron.startNewSubPath (c.x - 6, c.y - 3);
    chevron.lineTo (c.x, c.y + 3);
    chevron.lineTo (c.x + 6, c.y - 3);
    g.strokePath (chevron, PathStrokeType (1.8f, PathStrokeType::curved, PathStrokeType::rounded));
}

void PresetSelector::mouseUp (const MouseEvent& e)
{
    if (e.mouseWasClicked() && onClick)
        onClick();
}

//==============================================================================
Pedal::Pedal (APVTS& s, const String& n, Colour c, const String& on, const String& a, const String& b)
    : apvts (s), name (n), onId (on), knobA (a), knobB (b), colour (c)
{
    setMouseCursor (MouseCursor::PointingHandCursor);
    setTooltip ("Klik pedal untuk membuka pengaturan, klik footswitch untuk ON/OFF");
}

float Pedal::value01 (const String& id) const
{
    if (auto* p = apvts.getParameter (id))
        return p->getValue();
    return 0.0f;
}

Rectangle<float> Pedal::footswitchArea() const
{
    auto b = getLocalBounds().toFloat().reduced (4.0f);
    const float r = b.getWidth() * 0.2f;
    return Rectangle<float> (r * 2, r * 2).withCentre ({ b.getCentreX(), b.getBottom() - b.getHeight() * 0.2f });
}

void Pedal::paint (Graphics& g)
{
    auto b = getLocalBounds().toFloat().reduced (4.0f);
    const bool on = value01 (onId) > 0.5f;

    if (selected)
    {
        g.setColour (Colours::orange.withAlpha (0.35f));
        g.drawRoundedRectangle (b.expanded (2.5f), 8.0f, 3.0f);
    }

    // Bayangan + badan pedal
    g.setColour (Colours::black.withAlpha (0.6f));
    g.fillRoundedRectangle (b.translated (0, 3.0f), 6.0f);
    g.setGradientFill (ColourGradient (colour.brighter (0.25f), b.getX(), b.getY(),
                                       colour.darker (0.45f), b.getX(), b.getBottom(), false));
    g.fillRoundedRectangle (b, 6.0f);
    g.setColour (colour.darker (0.8f));
    g.drawRoundedRectangle (b, 6.0f, 1.2f);
    g.setColour (Colours::white.withAlpha (0.18f));
    g.drawLine (b.getX() + 6, b.getY() + 1.2f, b.getRight() - 6, b.getY() + 1.2f, 1.0f);

    // Dua kenop kecil
    const float kr = b.getWidth() * 0.15f;
    drawSmallKnob (g, { b.getX() + b.getWidth() * 0.3f, b.getY() + kr + 4.0f }, kr, value01 (knobA));
    drawSmallKnob (g, { b.getX() + b.getWidth() * 0.7f, b.getY() + kr + 4.0f }, kr, value01 (knobB));

    // LED
    const Point<float> led (b.getCentreX(), b.getY() + kr * 2.0f + 9.0f);
    if (on)
    {
        g.setColour (Colour (0xffff3b2f).withAlpha (0.35f));
        g.fillEllipse (Rectangle<float> (10.0f, 10.0f).withCentre (led));
    }
    g.setColour (on ? Colour (0xffff4a3a) : Colour (0xff3a1210));
    g.fillEllipse (Rectangle<float> (5.0f, 5.0f).withCentre (led));

    // Nama pedal
    g.setFont (font (jmin (17.0f, b.getWidth() * 0.25f), true));
    const auto textArea = Rectangle<float> (b.getX(), b.getY() + b.getHeight() * 0.44f, b.getWidth(), 22.0f);
    g.setColour (Colours::black.withAlpha (0.5f));
    g.drawText (name, textArea.translated (1, 1.5f), Justification::centred);
    g.setColour (Colours::white);
    g.drawText (name, textArea, Justification::centred);

    // Footswitch
    const auto fs = footswitchArea();
    g.setGradientFill (ColourGradient (Colour (0xffe0e0e0), fs.getX(), fs.getY(), Colour (0xff5a5a5a), fs.getRight(), fs.getBottom(), false));
    g.fillEllipse (fs);
    g.setGradientFill (ColourGradient (Colour (0xff9a9a9a), fs.getX(), fs.getY(), Colour (0xffd8d8d8), fs.getRight(), fs.getBottom(), false));
    g.fillEllipse (fs.reduced (fs.getWidth() * 0.18f));

    if (! on)
    {
        g.setColour (Colours::black.withAlpha (0.38f));
        g.fillRoundedRectangle (b, 6.0f);
    }
}

void Pedal::mouseUp (const MouseEvent& e)
{
    if (! e.mouseWasClicked())
        return;

    if (footswitchArea().expanded (4.0f).contains (e.position))
    {
        if (auto* p = apvts.getParameter (onId))
        {
            p->beginChangeGesture();
            p->setValueNotifyingHost (p->getValue() > 0.5f ? 0.0f : 1.0f);
            p->endChangeGesture();
        }
        repaint();
    }
    else if (onSelect)
        onSelect();
}

//==============================================================================
void OutputMeter::pushPeak (float peak)
{
    const float db = Decibels::gainToDecibels (peak, -60.0f);
    const float newLevel = db > levelDb ? db : jmax (db, levelDb - 1.5f);
    if (std::abs (newLevel - levelDb) > 0.05f)
    {
        levelDb = newLevel;
        repaint();
    }
}

void OutputMeter::paint (Graphics& g)
{
    auto b = getLocalBounds().toFloat();
    g.setColour (Colour (0xff0b0b0c));
    g.fillRoundedRectangle (b, 3.0f);

    constexpr int segments = 30;
    const float gap = 2.0f;
    auto inner = b.reduced (3.0f);
    const float segW = (inner.getWidth() - gap * (segments - 1)) / (float) segments;
    const int lit = roundToInt (jmap (levelDb, -60.0f, 0.0f, 0.0f, (float) segments));

    for (int i = 0; i < segments; ++i)
    {
        const auto r = Rectangle<float> (inner.getX() + (float) i * (segW + gap), inner.getY(), segW, inner.getHeight());
        Colour c = i >= segments - 2 ? Colour (0xffff3b2f) : i >= segments - 6 ? Colour (0xffffb21c) : Colours::orange;
        g.setColour (i < lit ? c : Colour (0xff2a2a2d));
        g.fillRect (r);
    }
}

//==============================================================================
SidebarButton::SidebarButton (Icon i, const String& label) : Button (label), icon (i)
{
    setClickingTogglesState (false);
    setMouseCursor (MouseCursor::PointingHandCursor);
}

void SidebarButton::paintButton (Graphics& g, bool over, bool)
{
    auto b = getLocalBounds().toFloat();
    const bool sel = getToggleState();

    if (sel)
    {
        g.setGradientFill (ColourGradient (Colours::orange.withAlpha (0.38f), b.getX(), 0,
                                           Colours::orange.withAlpha (0.0f), b.getRight(), 0, false));
        g.fillRect (b);
        g.setColour (Colours::orange);
        g.fillRect (b.removeFromLeft (3.0f));
    }
    else if (over)
    {
        g.setColour (Colours::white.withAlpha (0.04f));
        g.fillRect (b);
    }

    auto iconArea = Rectangle<float> (24.0f, b.getCentreY() - 13.0f, 26.0f, 26.0f);
    drawIcon (g, icon, iconArea, sel ? Colours::orange : Colours::textDim);

    g.setColour (sel || over ? Colours::white : Colours::text.withAlpha (0.85f));
    g.setFont (font (15.0f, sel));
    g.drawText (getButtonText(), Rectangle<float> (68.0f, b.getY(), b.getWidth() - 70.0f, b.getHeight()), Justification::centredLeft);
}

} // namespace jnui
