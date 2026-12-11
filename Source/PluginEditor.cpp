#include "PluginEditor.h"

using namespace jnui;
using juce::Rectangle;
using juce::Point;
using juce::Graphics;
using juce::Justification;

namespace
{
void drawDivider (Graphics& g, float x, float y1, float y2)
{
    g.setColour (juce::Colour (0xff2a2a2e));
    g.drawLine (x, y1, x, y2, 1.0f);
    g.setColour (juce::Colour (0xff050505));
    g.drawLine (x + 1.0f, y1, x + 1.0f, y2, 1.0f);
}

void drawLed (Graphics& g, Point<float> c, float r, bool on)
{
    if (on)
    {
        juce::ColourGradient glow (Colours::orange.withAlpha (0.55f), c.x, c.y, Colours::orange.withAlpha (0.0f), c.x + r * 2.4f, c.y, true);
        g.setGradientFill (glow);
        g.fillEllipse (Rectangle<float> (r * 4.8f, r * 4.8f).withCentre (c));
    }
    g.setColour (juce::Colour (0xff2a2a2a));
    g.fillEllipse (Rectangle<float> (r * 2.5f, r * 2.5f).withCentre (c));
    g.setGradientFill (juce::ColourGradient (on ? juce::Colour (0xffffd27a) : juce::Colour (0xff4a2a14), c.x - r * 0.3f, c.y - r * 0.4f,
                                             on ? Colours::orangeDk : juce::Colour (0xff1e1008), c.x + r, c.y + r, true));
    g.fillEllipse (Rectangle<float> (r * 2.0f, r * 2.0f).withCentre (c));
}

void drawMetalCorner (Graphics& g, Point<float> corner, float sx, float sy)
{
    const float len = 52.0f, thick = 20.0f;
    auto h = Rectangle<float> (corner.x, corner.y, len * 0.75f, thick);
    auto v = Rectangle<float> (corner.x, corner.y, thick, len);
    if (sx < 0) { h.setX (corner.x - h.getWidth()); v.setX (corner.x - thick); }
    if (sy < 0) { h.setY (corner.y - thick); v.setY (corner.y - len); }

    for (auto r : { h, v })
    {
        g.setColour (Colours::black.withAlpha (0.6f));
        g.fillRoundedRectangle (r.translated (0, 2), 4.0f);
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xffa9a9ab), r.getX(), r.getY(),
                                                 juce::Colour (0xff3b3b3d), r.getRight(), r.getBottom(), false));
        g.fillRoundedRectangle (r, 4.0f);
        g.setColour (Colours::orange.withAlpha (0.18f));
        g.drawRoundedRectangle (r, 4.0f, 1.0f);
    }
    drawScrew (g, { corner.x + sx * thick * 0.5f, corner.y + sy * thick * 0.5f }, 3.5f);
}
} // namespace

//==============================================================================
ChassisPage::ChassisPage (float gh) : grilleH (gh) {}

Rectangle<int> ChassisPage::getBodyArea() const   { return { (getWidth() - 962) / 2, 28, 962, 288 }; }
Rectangle<int> ChassisPage::getGrilleArea() const
{
    auto b = getBodyArea();
    return { b.getX() + 32, b.getY() + 34, b.getWidth() - 64, (int) grilleH };
}
Rectangle<int> ChassisPage::getPlateArea() const
{
    auto b = getBodyArea();
    auto gr = getGrilleArea();
    const int top = gr.getBottom() + 8;
    return { gr.getX(), top, gr.getWidth(), b.getBottom() - 23 - top };
}

void ChassisPage::paint (Graphics& g)
{
    const auto body = getBodyArea().toFloat();
    const float cx = body.getCentreX();

    // Handle
    {
        auto handle = Rectangle<float> (cx - 150.0f, 4.0f, 300.0f, 40.0f);
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xff3a3a3c), 0, handle.getY(), juce::Colour (0xff0d0d0e), 0, handle.getY() + 14, false));
        g.fillRoundedRectangle (handle, 14.0f);
        g.setColour (Colours::bg);
        g.fillRoundedRectangle (handle.reduced (12.0f, 10.0f).withBottom (handle.getBottom() + 4), 8.0f);
        for (float x : { cx - 162.0f, cx + 140.0f })
        {
            auto cap = Rectangle<float> (x, 18.0f, 22.0f, 12.0f);
            g.setGradientFill (juce::ColourGradient (juce::Colour (0xffb0b0b2), cap.getX(), cap.getY(), juce::Colour (0xff3a3a3c), cap.getRight(), cap.getBottom(), false));
            g.fillRoundedRectangle (cap, 3.0f);
        }
    }

    // Badan tolex
    g.setColour (Colours::black.withAlpha (0.7f));
    g.fillRoundedRectangle (body.translated (0, 5).expanded (3.0f), 16.0f);
    g.setColour (juce::Colour (0xff141415));
    g.fillRoundedRectangle (body, 14.0f);
    {
        Graphics::ScopedSaveState ss (g);
        juce::Path clip;
        clip.addRoundedRectangle (body, 14.0f);
        g.reduceClipRegion (clip);
        drawTexture (g, body, 3.5f, 0.03f);
    }
    g.setColour (juce::Colour (0xff3a3a3c));
    g.drawRoundedRectangle (body, 14.0f, 1.5f);

    // Bingkai faceplate
    auto frame = body.reduced (20.0f, 22.0f);
    g.setColour (juce::Colour (0xff050505));
    g.fillRoundedRectangle (frame, 10.0f);
    g.setColour (juce::Colour (0xff3a3a3c));
    g.drawRoundedRectangle (frame, 10.0f, 2.0f);

    // Sudut logam
    drawMetalCorner (g, body.getTopLeft(), 1, 1);
    drawMetalCorner (g, body.getTopRight(), -1, 1);
    drawMetalCorner (g, body.getBottomLeft(), 1, -1);
    drawMetalCorner (g, body.getBottomRight(), -1, -1);

    // Grille dengan cahaya oranye
    const auto grille = getGrilleArea().toFloat();
    g.setColour (juce::Colour (0xff0b0b0c));
    g.fillRoundedRectangle (grille, 6.0f);
    {
        Graphics::ScopedSaveState ss (g);
        g.reduceClipRegion (grille.toNearestInt());
        drawTexture (g, grille, 4.0f, 0.045f);
        g.addTransform (juce::AffineTransform::verticalFlip (grille.getY() * 2 + grille.getHeight()));
        drawTexture (g, grille, 4.0f, 0.02f);
    }
    g.setGradientFill (juce::ColourGradient (Colours::orange.withAlpha (0.0f), 0, grille.getY() + grille.getHeight() * 0.45f,
                                             Colours::orange.withAlpha (0.33f), 0, grille.getBottom(), false));
    g.fillRoundedRectangle (grille, 6.0f);
    g.setColour (Colours::orange.withAlpha (0.35f));
    g.fillRect (grille.getX() + 6, grille.getBottom() - 6, grille.getWidth() - 12, 5.0f);
    g.setColour (juce::Colour (0xffffb35a));
    g.fillRect (grille.getX() + 6, grille.getBottom() - 4, grille.getWidth() - 12, 1.5f);
    g.setColour (juce::Colour (0xff3a3a3c));
    g.drawRoundedRectangle (grille, 6.0f, 1.5f);
    for (auto p : { grille.getTopLeft().translated (10, 10), grille.getTopRight().translated (-10, 10) })
        drawScrew (g, p, 3.0f);
    paintGrilleContent (g, grille);

    // Plat kontrol
    const auto plate = getPlateArea().toFloat();
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff1f1f21), 0, plate.getY(), juce::Colour (0xff111112), 0, plate.getBottom(), false));
    g.fillRoundedRectangle (plate, 6.0f);
    g.setColour (Colours::white.withAlpha (0.018f));
    for (float y = plate.getY() + 2; y < plate.getBottom(); y += 2.0f)
        g.drawHorizontalLine ((int) y, plate.getX() + 2, plate.getRight() - 2);
    g.setColour (juce::Colour (0xff343436));
    g.drawRoundedRectangle (plate, 6.0f, 1.5f);
    for (auto p : { plate.getTopLeft().translated (9, 9), plate.getTopRight().translated (-9, 9),
                    plate.getBottomLeft().translated (9, -9), plate.getBottomRight().translated (-9, -9) })
        drawScrew (g, p, 3.0f);
    paintPlateContent (g, plate);
}

//==============================================================================
AmpPage::AmpPage (JNStudioAmpProcessor& p) : ChassisPage (109.0f)
{
    fillComboFromParameter (ampType, p.apvts, "ampType");
    addAndMakeVisible (ampType);
    ampTypeAtt = std::make_unique<APVTS::ComboBoxAttachment> (p.apvts, "ampType", ampType);

    const std::pair<const char*, const char*> ks[] { { "gain", "GAIN" }, { "bass", "BASS" }, { "mid", "MIDDLE" },
                                                     { "treble", "TREBLE" }, { "presence", "PRESENCE" }, { "master", "MASTER" } };
    for (auto& [id, name] : ks)
        addAndMakeVisible (knobs.add (new LabeledKnob (p.apvts, id, name)));

    addAndMakeVisible (ampSwitch);
    ampSwitchAtt = std::make_unique<APVTS::ButtonAttachment> (p.apvts, "ampOn", ampSwitch);
    ampSwitch.onStateChange = [this] { repaint (getPlateArea()); };
}

void AmpPage::resized()
{
    const auto plate = getPlateArea();
    ampType.setBounds (plate.getX() + 18, plate.getY() + 48, 152, 36);
    for (int i = 0; i < knobs.size(); ++i)
        knobs[i]->setBounds (plate.getX() + 237 + 93 * i - 45, plate.getY() + 3, 90, 108);
    ampSwitch.setBounds (plate.getX() + 827, plate.getY() + 18, 40, 80);
}

void AmpPage::paintGrilleContent (Graphics& g, Rectangle<float> grille)
{
    drawLogo (g, grille.withSizeKeepingCentre (175.0f, 92.0f).translated (0, -4), true);
}

void AmpPage::paintPlateContent (Graphics& g, Rectangle<float> plate)
{
    g.setColour (Colours::text);
    g.setFont (font (14.0f, true));
    g.drawText ("AMP TYPE", Rectangle<float> (plate.getX() + 18, plate.getY() + 18, 152, 20), Justification::centred);

    drawDivider (g, plate.getX() + 187, plate.getY() + 14, plate.getBottom() - 14);
    drawDivider (g, plate.getX() + 757, plate.getY() + 14, plate.getBottom() - 14);
    drawLed (g, { plate.getX() + 792, plate.getY() + 57 }, 7.0f, ampSwitch.getToggleState());
}

//==============================================================================
ModulePage::ModulePage (JNStudioAmpProcessor& p, const juce::String& t, const juce::String& sub,
                        Icon i, std::vector<Section> defs)
    : ChassisPage (62.0f), processor (p), title (t), subtitle (sub), icon (i)
{
    for (auto& def : defs)
    {
        SectionUI s;
        s.def = def;
        s.width = 24;

        if (def.powerId.isNotEmpty())
        {
            s.power = std::make_unique<ToggleSwitch>();
            addAndMakeVisible (*s.power);
            s.powerAtt = std::make_unique<APVTS::ButtonAttachment> (p.apvts, def.powerId, *s.power);
            s.power->onStateChange = [this] { repaint (getPlateArea()); };
            s.width += 60;
        }

        for (auto& item : def.items)
        {
            juce::Component* c = nullptr;
            switch (item.kind)
            {
                case Item::knob:   c = owned.add (new LabeledKnob (p.apvts, item.id, item.label, item.minText, item.maxText)); s.width += 96; break;
                case Item::fader:  c = owned.add (new Fader (p.apvts, item.id, item.label)); s.width += 64; break;
                case Item::combo:  c = owned.add (new LabeledCombo (p.apvts, item.id, item.label)); s.width += 176; break;
                case Item::custom: c = item.customComponent; s.width += item.customWidth; break;
            }
            if (c != nullptr)
            {
                addAndMakeVisible (c);
                s.comps.push_back (c);
            }
        }
        sections.push_back (std::move (s));
    }
}

void ModulePage::resized()
{
    const auto plate = getPlateArea();
    constexpr int gap = 20;
    int total = 0;
    for (auto& s : sections) total += s.width;
    total += gap * ((int) sections.size() - 1);

    int x = plate.getX() + juce::jmax (0, (plate.getWidth() - total) / 2);
    for (auto& s : sections)
    {
        s.area = Rectangle<int> (x, plate.getY(), s.width, plate.getHeight());
        auto r = s.area.reduced (12, 0);
        r.removeFromTop (30);
        r.removeFromBottom (8);

        if (s.power)
            s.power->setBounds (r.removeFromLeft (60).withSizeKeepingCentre (40, 80));

        for (size_t i = 0; i < s.comps.size(); ++i)
        {
            const auto& item = s.def.items[i];
            auto* c = s.comps[i];
            switch (item.kind)
            {
                case Item::knob:   c->setBounds (r.removeFromLeft (96).withSizeKeepingCentre (92, 112)); break;
                case Item::fader:  c->setBounds (r.removeFromLeft (64).withSizeKeepingCentre (56, r.getHeight())); break;
                case Item::combo:  c->setBounds (r.removeFromLeft (176).withSizeKeepingCentre (164, 62)); break;
                case Item::custom: c->setBounds (r.removeFromLeft (item.customWidth)); break;
            }
        }
        x += s.width + gap;
    }
}

void ModulePage::paintGrilleContent (Graphics& g, Rectangle<float> grille)
{
    auto r = grille.reduced (24.0f, 6.0f);
    drawIcon (g, icon, r.removeFromLeft (38.0f).withSizeKeepingCentre (34.0f, 34.0f), Colours::orange);
    r.removeFromLeft (14.0f);

    auto logo = r.removeFromRight (100.0f);
    drawLogo (g, logo.withSizeKeepingCentre (90.0f, 46.0f), true, 0.9f);

    g.setColour (Colours::white);
    g.setFont (font (25.0f, true, true));
    g.drawText (title, r.removeFromTop (r.getHeight() * 0.6f), Justification::bottomLeft);
    g.setColour (Colours::textDim);
    g.setFont (font (13.0f));
    g.drawText (subtitle, r, Justification::topLeft);
}

void ModulePage::paintPlateContent (Graphics& g, Rectangle<float>)
{
    for (size_t i = 0; i < sections.size(); ++i)
    {
        const auto& s = sections[i];
        const auto a = s.area.toFloat();
        if (i > 0)
            drawDivider (g, a.getX() - 10.0f, a.getY() + 14, a.getBottom() - 14);

        g.setFont (font (13.0f, true));
        g.setColour (Colours::orange);
        const auto titleArea = Rectangle<float> (a.getX() + 14, a.getY() + 8, a.getWidth() - 28, 18);
        g.drawText (s.def.title, titleArea, Justification::centredLeft);

        if (s.power)
        {
            const float tw = juce::GlyphArrangement::getStringWidth (g.getCurrentFont(), s.def.title);
            drawLed (g, { titleArea.getX() + tw + 14.0f, titleArea.getCentreY() }, 4.5f, s.power->getToggleState());
        }
    }
}

//==============================================================================
IRLoaderPanel::IRLoaderPanel (JNStudioAmpProcessor& p) : processor (p)
{
    addAndMakeVisible (loadButton);
    addAndMakeVisible (clearButton);

    loadButton.onClick = [this]
    {
        chooser = std::make_unique<juce::FileChooser> ("Pilih Impulse Response kabinet",
                                                       juce::File::getSpecialLocation (juce::File::userHomeDirectory),
                                                       "*.wav;*.aif;*.aiff");
        chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                              [this] (const juce::FileChooser& fc)
                              {
                                  if (auto f = fc.getResult(); f.existsAsFile())
                                      processor.loadImpulseResponse (f);
                                  repaint();
                              });
    };
    clearButton.onClick = [this] { processor.clearImpulseResponse(); repaint(); };
    startTimerHz (2);
}

void IRLoaderPanel::resized()
{
    auto r = getLocalBounds().reduced (10, 0);
    auto row = r.removeFromTop (36);
    loadButton.setBounds (row.removeFromLeft (170));
    row.removeFromLeft (10);
    clearButton.setBounds (row.removeFromLeft (110));
}

void IRLoaderPanel::paint (Graphics& g)
{
    auto r = getLocalBounds().reduced (10, 0).toFloat();
    r.removeFromTop (46);
    const auto name = processor.getImpulseResponseName();
    clearButton.setEnabled (name.isNotEmpty());

    g.setFont (font (15.0f, true));
    g.setColour (name.isEmpty() ? Colours::textDim : Colours::orange);
    g.drawText (name.isEmpty() ? "Tidak ada IR: memakai kabinet bawaan + Mic 1/Mic 2"
                               : "IR aktif: " + name,
                r.removeFromTop (22), Justification::centredLeft, true);
    g.setFont (font (12.5f));
    g.setColour (Colours::textDim);
    g.drawFittedText ("Muat file IR kabinet (.wav) dari pihak ketiga untuk suara speaker yang lebih realistis.\n"
                      "Saat IR aktif, pilihan Cabinet/Mic diabaikan. Saklar ON/OFF menyalakan kabinet.",
                      r.toNearestInt(), Justification::topLeft, 3);
}

//==============================================================================
namespace
{
const char* const noteNames[] { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
}

TunerPage::TunerPage (JNStudioAmpProcessor& p) : ChassisPage (135.0f), processor (p)
{
    samples.resize (2048);

    addAndMakeVisible (muteSwitch);
    muteSwitch.setToggleState (processor.tunerMute.load(), juce::dontSendNotification);
    muteSwitch.setTooltip ("Matikan suara keluar selama tuner terbuka");
    muteSwitch.onClick = [this] { processor.tunerMute = muteSwitch.getToggleState(); repaint (getPlateArea()); };

    for (auto* b : { &refDown, &refUp })
        addAndMakeVisible (b);
    refDown.onClick = [this] { setReference (processor.tunerReference.load() - 1.0f); };
    refUp.onClick   = [this] { setReference (processor.tunerReference.load() + 1.0f); };
}

TunerPage::~TunerPage()
{
    processor.setTunerActive (false);
}

void TunerPage::setReference (float hz)
{
    processor.tunerReference = juce::jlimit (430.0f, 450.0f, hz);
    repaint();
}

void TunerPage::visibilityChanged()
{
    const bool showing = isVisible();
    processor.setTunerActive (showing);
    if (showing)
        startTimerHz (25);
    else
    {
        stopTimer();
        history.clear();
        hasSignal = false;
        noteMidi = -1;
    }
}

void TunerPage::resized()
{
    const auto plate = getPlateArea();
    muteSwitch.setBounds (plate.getX() + 30, plate.getY() + 8, 36, plate.getHeight() - 16);
    refDown.setBounds (plate.getX() + 300, plate.getY() + 40, 30, 30);
    refUp.setBounds (plate.getX() + 452, plate.getY() + 40, 30, 30);
}

void TunerPage::timerCallback()
{
    const double rate = processor.getTunerSamples (samples.data(), (int) samples.size());
    const auto r = detector.detect (samples.data(), (int) samples.size(), rate);
    const auto now = juce::Time::getMillisecondCounter();

    if (r.frequency > 0.0f && r.clarity > 0.85f)
    {
        history.push_back (r.frequency);
        if (history.size() > 5)
            history.erase (history.begin());
        auto sorted = history;
        std::sort (sorted.begin(), sorted.end());
        const float f = sorted[sorted.size() / 2];

        const auto info = jnamp::frequencyToNote (f, processor.tunerReference.load());
        if (info.midi != noteMidi || ! hasSignal)
            cents = info.cents;
        else
            cents += 0.35f * (info.cents - cents);
        noteMidi = info.midi;
        frequency = f;
        hasSignal = true;
        lastValidMs = now;
    }
    else if (hasSignal && now - lastValidMs > 1500)
    {
        hasSignal = false;
        history.clear();
    }
    repaint (getGrilleArea());
}

void TunerPage::paintGrilleContent (Graphics& g, Rectangle<float> grille)
{
    auto r = grille.reduced (40.0f, 10.0f);
    const bool active = hasSignal && noteMidi >= 0;
    const bool inTune = active && std::abs (cents) < 3.0f;
    const auto green = juce::Colour (0xff3ddc68);

    // Nama nada
    auto top = r.removeFromTop (62.0f);
    g.setFont (font (54.0f, true));
    g.setColour (! active ? Colours::textFaint : inTune ? green : Colours::white);
    const juce::String name = active ? juce::String (noteNames[noteMidi % 12]) : juce::String ("-");
    g.drawText (name, top, Justification::centred);
    if (active)
    {
        g.setFont (font (18.0f, true));
        g.setColour (Colours::textDim);
        const float w = juce::GlyphArrangement::getStringWidth (font (54.0f, true), name);
        g.drawText (juce::String (noteMidi / 12 - 1), Rectangle<float> (top.getCentreX() + w * 0.5f + 4.0f, top.getY() + 30.0f, 30.0f, 24.0f),
                    Justification::centredLeft);
    }

    // Info kiri/kanan
    g.setFont (font (14.0f));
    g.setColour (Colours::textDim);
    g.drawText (active ? juce::String (frequency, 1) + " Hz" : juce::String ("Petik satu senar"),
                Rectangle<float> (top.getX(), top.getY() + 10.0f, 200.0f, 22.0f), Justification::centredLeft);
    g.drawText (active ? (cents >= 0 ? "+" : "") + juce::String (juce::roundToInt (cents)) + " cent" : juce::String(),
                Rectangle<float> (top.getX(), top.getY() + 32.0f, 200.0f, 22.0f), Justification::centredLeft);
    g.drawText ("A4 = " + juce::String (juce::roundToInt (processor.tunerReference.load())) + " Hz",
                Rectangle<float> (top.getRight() - 200.0f, top.getY() + 10.0f, 200.0f, 22.0f), Justification::centredRight);
    g.setColour (processor.tunerMute.load() ? Colours::orange : Colours::textFaint);
    g.drawText (processor.tunerMute.load() ? "OUTPUT MUTE" : "OUTPUT AKTIF",
                Rectangle<float> (top.getRight() - 200.0f, top.getY() + 32.0f, 200.0f, 22.0f), Justification::centredRight);

    // Strip LED cent (-50..+50)
    r.removeFromTop (6.0f);
    auto strip = r.removeFromTop (26.0f).withSizeKeepingCentre (620.0f, 22.0f);
    constexpr int segs = 25;
    const float segW = strip.getWidth() / (float) segs;
    const int lit = active ? juce::jlimit (0, segs - 1, juce::roundToInt ((cents + 50.0f) / 100.0f * (float) (segs - 1))) : -1;
    for (int i = 0; i < segs; ++i)
    {
        auto seg = Rectangle<float> (strip.getX() + segW * (float) i, strip.getY(), segW, strip.getHeight()).reduced (2.0f, 0.0f);
        const bool centre = i == segs / 2;
        juce::Colour c = centre ? green : (std::abs (i - segs / 2) <= 3 ? juce::Colour (0xffe2c21a) : Colours::orange);
        const bool on = active && (i == lit || (centre && inTune));
        g.setColour (on ? c : c.withAlpha (0.13f));
        g.fillRoundedRectangle (seg, 2.5f);
        if (on)
        {
            g.setColour (c.withAlpha (0.35f));
            g.fillRoundedRectangle (seg.expanded (2.0f, 3.0f), 4.0f);
        }
    }
    g.setFont (font (11.0f));
    g.setColour (Colours::textFaint);
    auto labels = r.removeFromTop (14.0f).withSizeKeepingCentre (620.0f, 14.0f);
    g.drawText ("-50", labels, Justification::centredLeft);
    g.drawText ("0", labels, Justification::centred);
    g.drawText ("+50", labels, Justification::centredRight);
}

void TunerPage::paintPlateContent (Graphics& g, Rectangle<float> plate)
{
    g.setColour (Colours::text);
    g.setFont (font (13.0f, true));
    g.drawText ("MUTE", Rectangle<float> (plate.getX() + 76, plate.getY() + 18, 120, 18), Justification::centredLeft);
    g.setFont (font (12.0f));
    g.setColour (Colours::textDim);
    g.drawText ("Senyap saat stem", Rectangle<float> (plate.getX() + 76, plate.getY() + 38, 160, 18), Justification::centredLeft);
    drawLed (g, { plate.getX() + 86, plate.getY() + 66 }, 4.5f, muteSwitch.getToggleState());

    drawDivider (g, plate.getX() + 250, plate.getY() + 12, plate.getBottom() - 12);
    g.setColour (Colours::orange);
    g.setFont (font (13.0f, true));
    g.drawText ("REFERENSI A4", Rectangle<float> (plate.getX() + 270, plate.getY() + 12, 240, 18), Justification::centred);
    g.setColour (Colours::white);
    g.setFont (font (20.0f, true));
    g.drawText (juce::String (juce::roundToInt (processor.tunerReference.load())) + " Hz",
                Rectangle<float> (plate.getX() + 330, plate.getY() + 40, 122, 30), Justification::centred);

    drawDivider (g, plate.getX() + 530, plate.getY() + 12, plate.getBottom() - 12);
    g.setColour (Colours::textDim);
    g.setFont (font (12.5f));
    g.drawFittedText ("Petik satu senar dan biarkan berbunyi. Hijau = pas.\n"
                      "Standar: E A D G B E  |  Drop D: D A D G B E\n"
                      "Tuner aktif hanya saat halaman ini dibuka.",
                      Rectangle<float> (plate.getX() + 550, plate.getY() + 10, plate.getWidth() - 570, plate.getHeight() - 20).toNearestInt(),
                      Justification::centredLeft, 3);
}

//==============================================================================
MainView::MainView (JNStudioAmpProcessor& p) : processor (p)
{
    setLookAndFeel (&lnf);
    auto& apvts = processor.apvts;

    // ---------- Header ----------
    for (auto* b : { &prevPreset, &nextPreset, &saveButton, &deleteButton, &undoButton, &redoButton, &settingsButton, &powerButton })
        addAndMakeVisible (b);
    for (auto* b : std::initializer_list<juce::Button*> { &abA, &abB, &abCopy })
        addAndMakeVisible (b);
    abA.onClick = [this] { processor.switchToSlot (0); };
    abB.onClick = [this] { processor.switchToSlot (1); };
    abCopy.onClick = [this] { processor.copyActiveSlotToOther(); };
    addAndMakeVisible (presetSelector);

    prevPreset.onClick = [this] { processor.stepPreset (-1); };
    nextPreset.onClick = [this] { processor.stepPreset (1); };
    presetSelector.onClick = [this] { showPresetMenu(); };
    saveButton.onClick = [this] { showSaveDialog(); };
    deleteButton.onClick = [this] { showDeleteDialog(); };
    undoButton.onClick = [this] { processor.undoManager.undo(); };
    redoButton.onClick = [this] { processor.undoManager.redo(); };
    settingsButton.onClick = [this] { showSettingsMenu(); };

    bypassAtt = std::make_unique<juce::ParameterAttachment> (*apvts.getParameter ("bypass"),
        [this] (float v) { powerButton.setToggleState (v < 0.5f, juce::dontSendNotification); powerButton.repaint(); }, nullptr);
    bypassAtt->sendInitialUpdate();
    powerButton.onClick = [this] { bypassAtt->setValueAsCompleteGesture (powerButton.getToggleState() ? 1.0f : 0.0f); };

    // ---------- Sidebar ----------
    const std::pair<Icon, const char*> side[] {
        { Icon::amp, "Amp" }, { Icon::cabinet, "Cabinet" }, { Icon::pedals, "Pedals" }, { Icon::irLoader, "IR Loader" },
        { Icon::eq, "EQ" }, { Icon::compressor, "Compressor" }, { Icon::reverb, "Reverb" }, { Icon::delay, "Delay" },
        { Icon::modulation, "Modulation" }, { Icon::tuner, "Tuner" } };
    for (int i = 0; i < numPages; ++i)
    {
        auto* b = sideButtons.add (new SidebarButton (side[i].first, side[i].second));
        b->onClick = [this, i] { showPage (i); };
        addAndMakeVisible (b);
    }

    // ---------- Halaman ----------
    using Item = ModulePage::Item;
    using Section = ModulePage::Section;
    irPanel = std::make_unique<IRLoaderPanel> (processor);

    pages.add (new AmpPage (processor));
    pages.add (new ModulePage (processor, "CABINET", "Simulasi speaker dan dua mikrofon", Icon::cabinet, {
        Section { "CABINET", "cabOn", { Item { Item::combo, "cabType", "MODEL" },
                                        Item { Item::combo, "mic1", "MIC 1" },
                                        Item { Item::combo, "mic2", "MIC 2" },
                                        Item { Item::knob, "micMix", "MIC MIX", "1", "2" },
                                        Item { Item::knob, "room", "ROOM", "0", "100" } } } }));
    pages.add (new ModulePage (processor, "PEDALS", "Noise gate, overdrive dan distortion sebelum amp", Icon::pedals, {
        Section { "NOISE GATE", "", { Item { Item::knob, "gate", "THRESHOLD", "OFF", "-20" } } },
        Section { "OVERDRIVE", "odOn", { Item { Item::knob, "odDrive", "DRIVE" }, Item { Item::knob, "odTone", "TONE" },
                                         Item { Item::knob, "odLevel", "LEVEL", "-12", "+12" } } },
        Section { "DISTORTION", "distOn", { Item { Item::knob, "distDrive", "DRIVE" }, Item { Item::knob, "distTone", "TONE" },
                                            Item { Item::knob, "distLevel", "LEVEL", "-12", "+12" } } } }));
    pages.add (new ModulePage (processor, "IR LOADER", "Impulse response kabinet dari file", Icon::irLoader, {
        Section { "IMPULSE RESPONSE", "cabOn", { Item { Item::custom, "", "", "", "", irPanel.get(), 640 } } } }));
    pages.add (new ModulePage (processor, "EQUALIZER", "EQ grafis 5-band setelah amp", Icon::eq, {
        Section { "5-BAND EQ", "eqOn", { Item { Item::fader, "eq100", "100 Hz" }, Item { Item::fader, "eq400", "400 Hz" },
                                         Item { Item::fader, "eq800", "800 Hz" }, Item { Item::fader, "eq2k", "2 kHz" },
                                         Item { Item::fader, "eq5k", "5 kHz" } } } }));
    pages.add (new ModulePage (processor, "COMPRESSOR", "Meratakan dinamika dan menambah sustain", Icon::compressor, {
        Section { "COMPRESSOR", "compOn", { Item { Item::knob, "compSustain", "SUSTAIN" },
                                            Item { Item::knob, "compLevel", "LEVEL", "-12", "+12" } } } }));
    pages.add (new ModulePage (processor, "REVERB", "Ruang dan ambience", Icon::reverb, {
        Section { "REVERB", "reverbOn", { Item { Item::knob, "reverbSize", "SIZE" }, Item { Item::knob, "reverbMix", "MIX" } } } }));
    pages.add (new ModulePage (processor, "DELAY", "Delay stereo ping-pong", Icon::delay, {
        Section { "DELAY", "delayOn", { Item { Item::knob, "delayTime", "TIME", "20ms", "1.5s" },
                                        Item { Item::knob, "delayFeedback", "FEEDBACK" },
                                        Item { Item::knob, "delayMix", "MIX" } } } }));
    pages.add (new ModulePage (processor, "MODULATION", "Chorus stereo", Icon::modulation, {
        Section { "CHORUS", "chorusOn", { Item { Item::knob, "chorusRate", "RATE", "0.1", "5Hz" },
                                          Item { Item::knob, "chorusDepth", "DEPTH" },
                                          Item { Item::knob, "chorusMix", "MIX" } } } }));
    pages.add (new TunerPage (processor));
    for (auto* pg : pages)
        addChildComponent (pg);

    // ---------- Pedalboard ----------
    struct PedalDef { const char* name; juce::uint32 colour; const char* on; const char* a; const char* b; int page; };
    const PedalDef pd[] {
        { "COMP",   0xff2f9a3f, "compOn",   "compSustain", "compLevel", compressor },
        { "OD",     0xffe2a51a, "odOn",     "odDrive",     "odLevel",   pedals },
        { "DIST",   0xffc22a30, "distOn",   "distDrive",   "distLevel", pedals },
        { "CHORUS", 0xff5a46b8, "chorusOn", "chorusRate",  "chorusMix", modulation },
        { "DELAY",  0xff2163c4, "delayOn",  "delayTime",   "delayMix",  delay },
        { "REVERB", 0xff1b9a8f, "reverbOn", "reverbSize",  "reverbMix", reverb } };
    for (auto& d : pd)
    {
        auto* ped = pedalComps.add (new Pedal (apvts, d.name, juce::Colour (d.colour), d.on, d.a, d.b));
        const int page = d.page;
        ped->onSelect = [this, page] { showPage (page); };
        pedalPage.push_back (page);
        addAndMakeVisible (ped);
    }

    // ---------- Panel kabinet ----------
    addAndMakeVisible (cabPrev);
    cabPrev.onClick = [this]
    {
        if (auto* c = dynamic_cast<juce::AudioParameterChoice*> (processor.apvts.getParameter ("cabType")))
        {
            const int next = (c->getIndex() + 1) % c->choices.size();
            c->beginChangeGesture();
            c->setValueNotifyingHost (c->convertTo0to1 ((float) next));
            c->endChangeGesture();
        }
    };

    for (auto [box, id, att] : { std::tuple { &cabCombo, "cabType", &cabAtt }, std::tuple { &mic1Combo, "mic1", &mic1Att },
                                 std::tuple { &mic2Combo, "mic2", &mic2Att } })
    {
        fillComboFromParameter (*box, apvts, id);
        addAndMakeVisible (*box);
        *att = std::make_unique<APVTS::ComboBoxAttachment> (apvts, id, *box);
    }

    mixKnob = std::make_unique<LabeledKnob> (apvts, "micMix", "MIX", "0", "100");
    roomKnob = std::make_unique<LabeledKnob> (apvts, "room", "ROOM", "0", "100");
    outputKnob = std::make_unique<LabeledKnob> (apvts, "output", "", "", "");
    outputKnob->showTitle = false;
    for (auto* k : { mixKnob.get(), roomKnob.get(), outputKnob.get() })
        addAndMakeVisible (k);
    addAndMakeVisible (meter);

    setSize (baseWidth, baseHeight);
    showPage (amp);
    tick();
}

MainView::~MainView()
{
    setLookAndFeel (nullptr);
}

void MainView::showPage (int page)
{
    currentPage = page;
    for (int i = 0; i < pages.size(); ++i)
        pages[i]->setVisible (i == page);
    for (int i = 0; i < sideButtons.size(); ++i)
        sideButtons[i]->setToggleState (i == page, juce::dontSendNotification);
    for (int i = 0; i < pedalComps.size(); ++i)
    {
        pedalComps[i]->selected = pedalPage[(size_t) i] == page;
        pedalComps[i]->repaint();
    }
    repaint (boardCabArea.toNearestInt().expanded (6));
}

void MainView::resized()
{
    // Header
    abA.setBounds (424, 15, 32, 34);
    abB.setBounds (458, 15, 32, 34);
    abCopy.setBounds (490, 14, 34, 36);
    prevPreset.setBounds (536, 16, 32, 32);
    presetSelector.setBounds (574, 12, 248, 40);
    nextPreset.setBounds (824, 16, 32, 32);
    saveButton.setBounds (884, 15, 34, 34);
    deleteButton.setBounds (922, 15, 34, 34);
    undoButton.setBounds (984, 15, 40, 34);
    redoButton.setBounds (1030, 15, 40, 34);
    settingsButton.setBounds (1099, 14, 38, 36);
    powerButton.setBounds (1170, 7, 50, 50);

    // Sidebar
    for (int i = 0; i < sideButtons.size(); ++i)
        sideButtons[i]->setBounds (0, 80 + juce::roundToInt ((float) i * 46.0f), 170, 45);

    for (auto* pg : pages)
        pg->setBounds (182, 64, 1046, 326);

    // Pedalboard
    const int centres[] { 380, 498, 611, 722, 834, 949 };
    for (int i = 0; i < pedalComps.size(); ++i)
        pedalComps[i]->setBounds (centres[i] - 36, 405, 72, 106);
    boardCabArea = { 1062.0f, 408.0f, 134.0f, 98.0f };

    // Panel kabinet
    cabPrev.setBounds (202, 574, 24, 28);
    cabCombo.setBounds (334, 574, 160, 36);
    mic1Combo.setBounds (612, 544, 100, 32);
    mic2Combo.setBounds (612, 592, 100, 32);
    mixKnob->setBounds (722, 536, 92, 100);
    roomKnob->setBounds (818, 536, 92, 100);
    meter.setBounds (943, 574, 180, 22);
    outputKnob->setBounds (1138, 548, 72, 76);
}

void MainView::paint (Graphics& g)
{
    g.fillAll (Colours::bg);

    // ---------- Header ----------
    g.setColour (Colours::header);
    g.fillRect (0, 0, baseWidth, 64);
    g.setColour (juce::Colour (0xff232326));
    g.drawHorizontalLine (63, 0.0f, (float) baseWidth);
    drawHeaderLogo (g, { 26.0f, 13.0f, 290.0f, 38.0f });
    g.setColour (Colours::textDim.brighter (0.2f));
    g.setFont (font (12.5f));
    g.drawText ("Guitar Effects", 322, 16, 96, 16, Justification::centredLeft);
    g.drawText ("& Amp Suite", 322, 32, 96, 16, Justification::centredLeft);

    auto groupBox = [&g] (Rectangle<float> r)
    {
        g.setColour (juce::Colour (0xff18181b));
        g.fillRoundedRectangle (r, 9.0f);
        g.setColour (juce::Colour (0xff27272b));
        g.drawRoundedRectangle (r, 9.0f, 1.0f);
    };
    groupBox ({ 420, 12, 106, 40 });
    groupBox ({ 530, 12, 332, 40 });
    groupBox ({ 878, 12, 84, 40 });
    groupBox ({ 976, 12, 102, 40 });
    groupBox ({ 1092, 12, 52, 40 });
    g.setColour (juce::Colour (0xff18181b));
    g.fillEllipse (1168.0f, 5.0f, 54.0f, 54.0f);

    // ---------- Sidebar ----------
    g.setColour (Colours::sidebar);
    g.fillRect (0, 64, 170, baseHeight - 64);
    g.setColour (juce::Colour (0xff1f1f22));
    g.drawVerticalLine (170, 64.0f, (float) baseHeight);
    drawLogo (g, { 30.0f, 566.0f, 110.0f, 62.0f }, true, 0.22f);

    // ---------- Pedalboard ----------
    drawInsetPanel (g, { 190, 396, 1032, 122 });
    drawGuitar (g, { 212.0f, 404.0f, 76.0f, 108.0f });
    {
        const float y = 457.0f;
        auto cable = [&g, y] (float x1, float x2)
        {
            g.setColour (Colours::orange.withAlpha (0.25f));
            g.drawLine (x1, y, x2, y, 5.0f);
            g.setColour (Colours::orange);
            g.drawLine (x1, y, x2, y, 2.0f);
        };
        float x = 290.0f;
        for (auto* ped : pedalComps)
        {
            cable (x, (float) ped->getX() + 4.0f);
            x = (float) ped->getRight() - 4.0f;
        }
        cable (x, 1042.0f);
        juce::Path arrow;
        arrow.addTriangle (1040.0f, y - 7.0f, 1052.0f, y, 1040.0f, y + 7.0f);
        g.setColour (Colours::orange);
        g.fillPath (arrow);
    }
    drawMiniCab (g, boardCabArea, currentPage == cabinet || currentPage == irLoader);

    // ---------- Panel kabinet ----------
    drawInsetPanel (g, { 190, 531, 1032, 110 });
    drawMiniCab (g, { 232.0f, 545.0f, 86.0f, 84.0f }, true);
    g.setColour (Colours::text);
    g.setFont (font (14.0f, true));
    g.drawText ("CABINET", 336, 548, 150, 20, Justification::centredLeft);
    drawDivider (g, 508.0f, 546.0f, 628.0f);

    drawIcon (g, Icon::mic, { 528.0f, 546.0f, 26.0f, 30.0f }, Colours::textDim);
    drawIcon (g, Icon::mic, { 528.0f, 594.0f, 26.0f, 30.0f }, Colours::textDim);
    g.setColour (Colours::text);
    g.setFont (font (14.0f));
    g.drawText ("MIC 1", 558, 545, 50, 30, Justification::centredLeft);
    g.drawText ("MIC 2", 558, 593, 50, 30, Justification::centredLeft);
    drawDivider (g, 724.0f, 546.0f, 628.0f);
    drawDivider (g, 922.0f, 546.0f, 628.0f);

    g.setColour (Colours::text);
    g.setFont (font (14.0f, true));
    g.drawText ("OUTPUT", 943, 548, 150, 20, Justification::centredLeft);
    const float outDb = processor.apvts.getRawParameterValue ("output")->load();
    g.setFont (font (15.0f));
    g.drawText (juce::String (outDb, 1) + " dB", 943, 603, 180, 20, Justification::centredRight);
}

void MainView::mouseUp (const juce::MouseEvent& e)
{
    if (! e.mouseWasClicked())
        return;
    if (boardCabArea.contains (e.position) || Rectangle<float> (232.0f, 545.0f, 86.0f, 84.0f).contains (e.position))
        showPage (cabinet);
}

void MainView::tick()
{
    meter.pushPeak (processor.popOutputPeak());

    presetSelector.setPreset (processor.getCurrentPresetName(), processor.isPresetDirty());
    deleteButton.setEnabled (processor.isCurrentPresetUser());
    abA.setToggleState (processor.getActiveSlot() == 0, juce::dontSendNotification);
    abB.setToggleState (processor.getActiveSlot() == 1, juce::dontSendNotification);
    undoButton.setEnabled (processor.undoManager.canUndo());
    redoButton.setEnabled (processor.undoManager.canRedo());

    // Setiap gerakan mouse yang selesai menjadi satu langkah undo
    if (! juce::ModifierKeys::currentModifiers.isAnyMouseButtonDown())
        processor.undoManager.beginNewTransaction();

    // Repaint pedal hanya jika nilainya berubah
    float hash = 0.0f, w = 1.0f;
    for (auto* id : { "compOn", "compSustain", "compLevel", "odOn", "odDrive", "odLevel", "distOn", "distDrive", "distLevel",
                      "chorusOn", "chorusRate", "chorusMix", "delayOn", "delayTime", "delayMix", "reverbOn", "reverbSize", "reverbMix" })
    {
        hash += processor.apvts.getParameter (id)->getValue() * w;
        w *= 1.37f;
    }
    if (hash != lastPedalHash)
    {
        lastPedalHash = hash;
        for (auto* ped : pedalComps)
            ped->repaint();
    }

    const float outDb = processor.apvts.getRawParameterValue ("output")->load();
    if (outDb != lastOutputDb)
    {
        lastOutputDb = outDb;
        repaint (943, 600, 180, 26);
    }
}

void MainView::showPresetMenu()
{
    juce::PopupMenu menu;
    const auto names = processor.getAllPresetNames();
    const int nf = processor.getNumFactoryPresets();
    const int current = processor.getCurrentPresetIndex();

    juce::String lastCategory;
    for (int i = 0; i < names.size(); ++i)
    {
        if (i < nf)
        {
            const auto cat = JNStudioAmpProcessor::getFactoryCategory (i);
            if (cat != lastCategory)
            {
                menu.addSectionHeader (cat.toUpperCase());
                lastCategory = cat;
            }
        }
        else if (i == nf)
            menu.addSectionHeader ("USER PRESETS");
        menu.addItem (i + 1, names[i], true, i == current);
    }
    if (names.size() == nf)
    {
        menu.addSectionHeader ("USER PRESETS");
        menu.addItem (-1, "(belum ada, tekan ikon simpan)", false);
    }

    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&presetSelector).withMinimumWidth (presetSelector.getWidth()),
                        [this] (int result)
                        {
                            if (result > 0)
                                processor.loadPreset (result - 1);
                        });
}

void MainView::showSaveDialog()
{
    auto* w = new juce::AlertWindow ("Simpan Preset", "Nama preset:", juce::MessageBoxIconType::NoIcon, this);
    w->setLookAndFeel (&lnf);
    w->addTextEditor ("name", processor.isCurrentPresetUser() ? processor.getCurrentPresetName() : juce::String());
    w->addButton ("SIMPAN", 1, juce::KeyPress (juce::KeyPress::returnKey));
    w->addButton ("BATAL", 0, juce::KeyPress (juce::KeyPress::escapeKey));
    w->enterModalState (true, juce::ModalCallbackFunction::create ([this, w] (int result)
    {
        if (result == 1)
        {
            const auto name = w->getTextEditorContents ("name");
            if (! processor.saveUserPreset (name))
                juce::AlertWindow::showAsync (juce::MessageBoxOptions().withIconType (juce::MessageBoxIconType::WarningIcon)
                                                  .withTitle ("Gagal menyimpan").withMessage ("Nama preset tidak valid atau folder tidak bisa ditulis.")
                                                  .withButton ("OK").withAssociatedComponent (this), nullptr);
        }
    }), true);
}

void MainView::showDeleteDialog()
{
    if (! processor.isCurrentPresetUser())
        return;

    juce::AlertWindow::showAsync (juce::MessageBoxOptions().withIconType (juce::MessageBoxIconType::QuestionIcon)
                                      .withTitle ("Hapus Preset")
                                      .withMessage ("Hapus preset \"" + processor.getCurrentPresetName() + "\"?")
                                      .withButton ("HAPUS").withButton ("BATAL").withAssociatedComponent (this),
                                  [this] (int result)
                                  {
                                      if (result == 1)
                                          processor.deleteCurrentUserPreset();
                                  });
}

void MainView::showSettingsMenu()
{
    juce::PopupMenu menu;
    menu.addItem (1, "Buka folder preset user");
    menu.addItem (2, "Reset semua ke default");
    menu.addSeparator();
    {
        juce::PopupMenu q;
        const int mode = processor.getQualityMode();
        q.addItem (10, "Eco (2x) - CPU ringan, untuk rekaman", true, mode == JNStudioAmpProcessor::qualityEco);
        q.addItem (11, "High (4x) - kualitas terbaik", true, mode == JNStudioAmpProcessor::qualityHigh);
        q.addItem (12, "Auto - Eco saat main, High saat export", true, mode == JNStudioAmpProcessor::qualityAuto);
        menu.addSubMenu (juce::String ("Kualitas suara: ") + (processor.isRunningHighQuality() ? "High" : "Eco"), q);
    }
    menu.addItem (4, "MIDI / footswitch...");
    menu.addSeparator();
    menu.addItem (3, "Tentang JN STUDIO AMP");

    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&settingsButton), [this] (int r)
    {
        if (r == 1)
        {
            auto folder = JNStudioAmpProcessor::getUserPresetFolder();
            folder.createDirectory();
            folder.startAsProcess();
        }
        else if (r == 2)
            processor.resetToDefault();
        else if (r >= 10 && r <= 12)
            processor.setQualityMode (r - 10);
        else if (r == 4)
            showMidiInfo();
        else if (r == 3)
            juce::AlertWindow::showAsync (juce::MessageBoxOptions().withIconType (juce::MessageBoxIconType::InfoIcon)
                                              .withTitle ("JN STUDIO AMP")
                                              .withMessage ("Guitar Effects & Amp Suite\nVersi " JucePlugin_VersionString
                                                            "\n\nRock / Pop Punk / Metal\n(c) JN STUDIO")
                                              .withButton ("OK").withAssociatedComponent (this), nullptr);
    });
}

void MainView::showMidiInfo()
{
    juce::AlertWindow::showAsync (juce::MessageBoxOptions().withIconType (juce::MessageBoxIconType::InfoIcon)
                                      .withTitle ("MIDI / Footswitch")
                                      .withMessage ("Kirim MIDI ke JN STUDIO AMP (di Cubase: output track MIDI -> JN STUDIO AMP):\n\n"
                                                    "Program Change 1, 2, 3 ... = preset ke-1, 2, 3 ... di daftar\n"
                                                    "CC " + juce::String (JNStudioAmpProcessor::ccNextPreset) + " = preset berikutnya\n"
                                                    "CC " + juce::String (JNStudioAmpProcessor::ccPrevPreset) + " = preset sebelumnya\n"
                                                    "CC " + juce::String (JNStudioAmpProcessor::ccToggleAB) + " = pindah A / B\n\n"
                                                    "CC aktif saat nilainya 64 atau lebih (tekan footswitch).")
                                      .withButton ("OK").withAssociatedComponent (this), nullptr);
}

//==============================================================================
JNStudioAmpEditor::JNStudioAmpEditor (JNStudioAmpProcessor& p)
    : AudioProcessorEditor (&p), processor (p), view (p)
{
    addAndMakeVisible (view);
    setResizable (true, true);
    setResizeLimits (MainView::baseWidth * 7 / 10, MainView::baseHeight * 7 / 10,
                     MainView::baseWidth * 3 / 2, MainView::baseHeight * 3 / 2);
    getConstrainer()->setFixedAspectRatio ((double) MainView::baseWidth / (double) MainView::baseHeight);
    setSize (MainView::baseWidth, MainView::baseHeight);
    startTimerHz (30);
}

void JNStudioAmpEditor::resized()
{
    const float scale = (float) getWidth() / (float) MainView::baseWidth;
    view.setBounds (0, 0, MainView::baseWidth, MainView::baseHeight);
    view.setTransform (juce::AffineTransform::scale (scale));
}

void JNStudioAmpEditor::timerCallback()
{
    view.tick();
}
