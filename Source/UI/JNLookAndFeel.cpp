#include "JNLookAndFeel.h"

namespace jnui
{

using namespace juce;

Font font (float size, bool bold, bool italic)
{
    int style = Font::plain;
    if (bold)   style |= Font::bold;
    if (italic) style |= Font::italic;
    return Font (FontOptions (size, style));
}

//==============================================================================
void drawIcon (Graphics& g, Icon icon, Rectangle<float> a, Colour c)
{
    g.setColour (c);
    const float s = jmin (a.getWidth(), a.getHeight());
    a = a.withSizeKeepingCentre (s, s);
    const float lw = jmax (1.4f, s * 0.075f);
    const auto stroke = PathStrokeType (lw, PathStrokeType::curved, PathStrokeType::rounded);
    const float x = a.getX(), y = a.getY();
    auto P = [x, y, s] (float px, float py) { return Point<float> (x + px * s, y + py * s); };

    Path p;
    switch (icon)
    {
        case Icon::prev:
            p.startNewSubPath (P (0.62f, 0.2f)); p.lineTo (P (0.35f, 0.5f)); p.lineTo (P (0.62f, 0.8f));
            g.strokePath (p, stroke); break;
        case Icon::next:
            p.startNewSubPath (P (0.38f, 0.2f)); p.lineTo (P (0.65f, 0.5f)); p.lineTo (P (0.38f, 0.8f));
            g.strokePath (p, stroke); break;
        case Icon::arrowLeft:
            p.addTriangle (P (0.7f, 0.2f), P (0.25f, 0.5f), P (0.7f, 0.8f));
            g.fillPath (p); break;
        case Icon::save:
            p.addRoundedRectangle (Rectangle<float> (x + s * 0.15f, y + s * 0.15f, s * 0.7f, s * 0.7f), s * 0.06f);
            p.addRectangle (x + s * 0.3f, y + s * 0.15f, s * 0.38f, s * 0.2f);
            p.addRectangle (x + s * 0.28f, y + s * 0.55f, s * 0.44f, s * 0.3f);
            g.strokePath (p, stroke); break;
        case Icon::trash:
            p.startNewSubPath (P (0.18f, 0.27f)); p.lineTo (P (0.82f, 0.27f));
            p.startNewSubPath (P (0.4f, 0.27f)); p.lineTo (P (0.4f, 0.17f)); p.lineTo (P (0.6f, 0.17f)); p.lineTo (P (0.6f, 0.27f));
            p.startNewSubPath (P (0.26f, 0.27f)); p.lineTo (P (0.3f, 0.85f)); p.lineTo (P (0.7f, 0.85f)); p.lineTo (P (0.74f, 0.27f));
            for (float px : { 0.4f, 0.5f, 0.6f }) { p.startNewSubPath (P (px, 0.4f)); p.lineTo (P (px, 0.72f)); }
            g.strokePath (p, stroke); break;
        case Icon::undo:
        case Icon::redo:
        {
            p.startNewSubPath (P (0.3f, 0.38f));
            p.lineTo (P (0.6f, 0.38f));
            p.cubicTo (P (0.9f, 0.38f), P (0.9f, 0.82f), P (0.6f, 0.82f));
            p.lineTo (P (0.38f, 0.82f));
            Path head;
            head.addTriangle (P (0.12f, 0.38f), P (0.34f, 0.22f), P (0.34f, 0.54f));
            if (icon == Icon::redo)
            {
                const auto flip = AffineTransform::scale (-1.0f, 1.0f, x + s * 0.5f, 0);
                p.applyTransform (flip);
                head.applyTransform (flip);
            }
            g.strokePath (p, stroke);
            g.fillPath (head);
            break;
        }
        case Icon::gear:
        {
            const auto c0 = a.getCentre();
            for (int i = 0; i < 8; ++i)
            {
                Path t;
                t.addRoundedRectangle (-s * 0.08f, -s * 0.45f, s * 0.16f, s * 0.2f, s * 0.03f);
                g.fillPath (t, AffineTransform::rotation ((float) i * MathConstants<float>::pi / 4.0f).translated (c0));
            }
            g.fillEllipse (Rectangle<float> (s * 0.62f, s * 0.62f).withCentre (c0));
            g.setColour (Colours::box);
            g.fillEllipse (Rectangle<float> (s * 0.26f, s * 0.26f).withCentre (c0));
            break;
        }
        case Icon::power:
        {
            const auto c0 = a.getCentre();
            p.addCentredArc (c0.x, c0.y + s * 0.03f, s * 0.36f, s * 0.36f, 0.0f, 0.75f, MathConstants<float>::twoPi - 0.75f, true);
            p.startNewSubPath (P (0.5f, 0.08f)); p.lineTo (P (0.5f, 0.45f));
            g.strokePath (p, PathStrokeType (lw * 1.6f, PathStrokeType::curved, PathStrokeType::rounded));
            break;
        }
        case Icon::amp:
            p.addRoundedRectangle (Rectangle<float> (x + s * 0.08f, y + s * 0.2f, s * 0.84f, s * 0.6f), s * 0.06f);
            p.startNewSubPath (P (0.08f, 0.42f)); p.lineTo (P (0.92f, 0.42f));
            g.strokePath (p, stroke);
            for (float px : { 0.25f, 0.42f, 0.59f, 0.76f })
                g.fillEllipse (Rectangle<float> (s * 0.08f, s * 0.08f).withCentre (P (px, 0.31f)));
            break;
        case Icon::cabinet:
            p.addRoundedRectangle (Rectangle<float> (x + s * 0.12f, y + s * 0.12f, s * 0.76f, s * 0.76f), s * 0.06f);
            p.addEllipse (Rectangle<float> (s * 0.42f, s * 0.42f).withCentre (a.getCentre()));
            g.strokePath (p, stroke);
            g.fillEllipse (Rectangle<float> (s * 0.12f, s * 0.12f).withCentre (a.getCentre()));
            break;
        case Icon::pedals:
            p.addRoundedRectangle (Rectangle<float> (x + s * 0.12f, y + s * 0.12f, s * 0.76f, s * 0.76f), s * 0.06f);
            g.strokePath (p, stroke);
            for (auto pt : { P (0.35f, 0.35f), P (0.65f, 0.35f), P (0.35f, 0.65f), P (0.65f, 0.65f) })
                g.fillEllipse (Rectangle<float> (s * 0.14f, s * 0.14f).withCentre (pt));
            break;
        case Icon::irLoader:
        {
            const float hs[] { 0.2f, 0.45f, 0.7f, 0.35f, 0.8f, 0.5f, 0.25f };
            for (int i = 0; i < 7; ++i)
            {
                const float px = 0.14f + (float) i * 0.12f;
                p.startNewSubPath (P (px, 0.5f - hs[i] * 0.5f)); p.lineTo (P (px, 0.5f + hs[i] * 0.5f));
            }
            g.strokePath (p, stroke); break;
        }
        case Icon::eq:
        {
            const float knobY[] { 0.35f, 0.65f, 0.45f };
            for (int i = 0; i < 3; ++i)
            {
                const float px = 0.25f + (float) i * 0.25f;
                p.startNewSubPath (P (px, 0.12f)); p.lineTo (P (px, 0.88f));
                g.fillRoundedRectangle (Rectangle<float> (s * 0.18f, s * 0.08f).withCentre (P (px, knobY[i])), 1.0f);
            }
            g.strokePath (p, stroke); break;
        }
        case Icon::compressor:
            p.addEllipse (Rectangle<float> (s * 0.76f, s * 0.76f).withCentre (a.getCentre()));
            p.startNewSubPath (a.getCentre()); p.lineTo (P (0.68f, 0.32f));
            g.strokePath (p, stroke); break;
        case Icon::reverb:
            for (int i = 0; i < 4; ++i)
            {
                const float py = 0.25f + (float) i * 0.17f;
                p.startNewSubPath (P (0.12f, py + 0.05f));
                p.quadraticTo (P (0.5f, py - 0.08f), P (0.88f, py + 0.05f));
            }
            g.strokePath (p, stroke); break;
        case Icon::delay:
            p.addEllipse (Rectangle<float> (s * 0.76f, s * 0.76f).withCentre (a.getCentre()));
            p.startNewSubPath (P (0.5f, 0.26f)); p.lineTo (P (0.5f, 0.5f)); p.lineTo (P (0.66f, 0.6f));
            g.strokePath (p, stroke); break;
        case Icon::modulation:
            p.startNewSubPath (P (0.1f, 0.5f));
            p.cubicTo (P (0.25f, -0.05f), P (0.35f, -0.05f), P (0.5f, 0.5f));
            p.cubicTo (P (0.65f, 1.05f), P (0.75f, 1.05f), P (0.9f, 0.5f));
            g.strokePath (p, stroke); break;
        case Icon::tuner:
        {
            // Busur meter dengan jarum
            const auto c0 = P (0.5f, 0.78f);
            p.addCentredArc (c0.x, c0.y, s * 0.42f, s * 0.42f, 0.0f, -1.25f, 1.25f, true);
            g.strokePath (p, stroke);
            Path n;
            n.startNewSubPath (c0); n.lineTo (P (0.66f, 0.3f));
            g.strokePath (n, PathStrokeType (lw * 1.2f, PathStrokeType::curved, PathStrokeType::rounded));
            g.fillEllipse (Rectangle<float> (s * 0.14f, s * 0.14f).withCentre (c0));
            break;
        }
        case Icon::copy:
            p.addRoundedRectangle (Rectangle<float> (x + s * 0.3f, y + s * 0.12f, s * 0.56f, s * 0.6f), s * 0.07f);
            p.addRoundedRectangle (Rectangle<float> (x + s * 0.14f, y + s * 0.3f, s * 0.56f, s * 0.6f), s * 0.07f);
            g.strokePath (p, stroke); break;
        case Icon::mic:
            g.fillRoundedRectangle (Rectangle<float> (x + s * 0.36f, y + s * 0.05f, s * 0.28f, s * 0.45f), s * 0.06f);
            g.setColour (c.darker (0.6f));
            for (int i = 0; i < 4; ++i)
                g.drawHorizontalLine ((int) (y + s * (0.12f + 0.08f * (float) i)), x + s * 0.39f, x + s * 0.61f);
            g.setColour (c);
            g.fillRect (Rectangle<float> (x + s * 0.44f, y + s * 0.5f, s * 0.12f, s * 0.42f));
            break;
    }
}

void drawLogo (Graphics& g, Rectangle<float> a, bool withStudio, float alpha)
{
    auto jnArea = withStudio ? a.removeFromTop (a.getHeight() * 0.66f) : a;

    // Swoosh oranye di atas huruf
    Path swoosh;
    const float w = jnArea.getWidth(), h = jnArea.getHeight();
    swoosh.startNewSubPath (jnArea.getX() + w * 0.08f, jnArea.getY() + h * 0.62f);
    swoosh.quadraticTo (jnArea.getX() + w * 0.55f, jnArea.getY() - h * 0.25f, jnArea.getX() + w * 0.98f, jnArea.getY() + h * 0.28f);
    swoosh.quadraticTo (jnArea.getX() + w * 0.55f, jnArea.getY() - h * 0.08f, jnArea.getX() + w * 0.08f, jnArea.getY() + h * 0.62f);
    g.setGradientFill (ColourGradient (Colours::orange.withAlpha (alpha), jnArea.getX(), jnArea.getY(),
                                       Colours::orangeDk.withAlpha (alpha), jnArea.getRight(), jnArea.getY(), false));
    g.fillPath (swoosh);

    // "JN" miring dengan gradasi perak
    GlyphArrangement ga;
    ga.addFittedText (font (h * 0.95f, true, true), "JN", jnArea.getX(), jnArea.getY() + h * 0.08f, w, h * 0.92f,
                      Justification::centred, 1);
    Path text;
    ga.createPath (text);
    g.setColour (Colours::black.withAlpha (0.6f * alpha));
    g.fillPath (text, AffineTransform::translation (1.5f, 2.0f));
    g.setGradientFill (ColourGradient (Colour (0xfff4f4f4).withAlpha (alpha), 0, jnArea.getY(),
                                       Colour (0xff9a9a9a).withAlpha (alpha), 0, jnArea.getBottom(), false));
    g.fillPath (text);

    if (withStudio)
    {
        g.setColour (Colour (0xffdedede).withAlpha (alpha));
        g.setFont (font (a.getHeight() * 0.9f, true).withExtraKerningFactor (0.12f));
        g.drawText ("STUDIO", a.expanded (a.getWidth(), 0), Justification::centred, false);
    }
}

void drawHeaderLogo (Graphics& g, Rectangle<float> a)
{
    auto jn = a.removeFromLeft (a.getHeight() * 1.9f);
    drawLogo (g, jn, false);
    a.removeFromLeft (4.0f);
    g.setFont (font (a.getHeight() * 0.62f, false, true).withExtraKerningFactor (0.04f));
    g.setColour (Colours::text);
    const auto f = g.getCurrentFont();
    const float studioW = GlyphArrangement::getStringWidth (f, "STUDIO ");
    g.drawText ("STUDIO", a.removeFromLeft (studioW).translated (0, 3), Justification::centredLeft);
    g.setFont (font (a.getHeight() * 0.62f, true, true));
    g.setColour (Colours::orange);
    g.drawText ("AMP", a.translated (0, 3), Justification::centredLeft);
}

void drawScrew (Graphics& g, Point<float> c, float r)
{
    g.setGradientFill (ColourGradient (Colour (0xffb8b8b8), c.x - r, c.y - r, Colour (0xff3a3a3a), c.x + r, c.y + r, false));
    g.fillEllipse (Rectangle<float> (r * 2, r * 2).withCentre (c));
    g.setColour (Colour (0xff202020));
    g.drawLine (c.x - r * 0.6f, c.y - r * 0.6f, c.x + r * 0.6f, c.y + r * 0.6f, 1.0f);
}

void drawGuitar (Graphics& g, Rectangle<float> a)
{
    // Gitar elektrik sederhana, diputar miring
    const float s = jmin (a.getWidth(), a.getHeight());
    Path body;
    body.addEllipse (-0.22f * s, 0.05f * s, 0.34f * s, 0.32f * s);
    body.addEllipse (-0.18f * s, -0.12f * s, 0.27f * s, 0.26f * s);
    body.addRectangle (-0.03f * s, -0.62f * s, 0.06f * s, 0.62f * s);          // neck
    body.addRoundedRectangle (-0.045f * s, -0.74f * s, 0.09f * s, 0.14f * s, 0.02f * s); // headstock
    const auto t = AffineTransform::rotation (0.62f).translated (a.getCentreX() - s * 0.05f, a.getCentreY() + s * 0.15f);

    g.setColour (Colours::black.withAlpha (0.5f));
    g.fillPath (body, t.translated (2.0f, 3.0f));
    g.setGradientFill (ColourGradient (Colour (0xffc9c4bf), a.getX(), a.getY(), Colour (0xff6d6a66), a.getRight(), a.getBottom(), false));
    g.fillPath (body, t);

    Path details;
    details.addRectangle (-0.08f * s, 0.12f * s, 0.16f * s, 0.025f * s);
    details.addRectangle (-0.08f * s, 0.2f * s, 0.16f * s, 0.025f * s);
    g.setColour (Colour (0xff3a3836));
    g.fillPath (details, t);
}

void drawMiniCab (Graphics& g, Rectangle<float> a, bool glow)
{
    if (glow)
    {
        g.setColour (Colours::orange.withAlpha (0.25f));
        g.drawRoundedRectangle (a.expanded (3.0f), 7.0f, 4.0f);
        g.setColour (Colours::orange);
        g.drawRoundedRectangle (a, 5.0f, 1.6f);
    }
    auto body = a.reduced (glow ? 3.0f : 0.0f);
    g.setColour (Colour (0xff1b1b1b));
    g.fillRoundedRectangle (body, 4.0f);
    g.setColour (Colour (0xff4a4a4a));
    g.drawRoundedRectangle (body, 4.0f, 1.2f);

    auto grille = body.reduced (body.getWidth() * 0.08f, body.getHeight() * 0.12f);
    g.setColour (Colour (0xff0c0c0c));
    g.fillRect (grille);
    {
        Graphics::ScopedSaveState ss (g);
        g.reduceClipRegion (grille.toNearestInt());
        drawTexture (g, grille, 3.0f, 0.06f);
    }
    drawLogo (g, grille.withSizeKeepingCentre (grille.getWidth() * 0.4f, grille.getHeight() * 0.4f), true, 0.85f);
}

void drawTexture (Graphics& g, Rectangle<float> a, float spacing, float alpha)
{
    g.setColour (Colours::white.withAlpha (alpha));
    for (float d = -a.getHeight(); d < a.getWidth(); d += spacing)
        g.drawLine (a.getX() + d, a.getBottom(), a.getX() + d + a.getHeight(), a.getY(), 0.6f);
}

void drawInsetPanel (Graphics& g, Rectangle<float> a, float corner)
{
    g.setGradientFill (ColourGradient (Colour (0xff1c1c1f), 0, a.getY(), Colour (0xff141416), 0, a.getBottom(), false));
    g.fillRoundedRectangle (a, corner);
    g.setColour (Colours::panelEdge);
    g.drawRoundedRectangle (a.reduced (0.5f), corner, 1.0f);
}

void drawSmallKnob (Graphics& g, Point<float> c, float r, float v)
{
    g.setColour (Colours::black.withAlpha (0.5f));
    g.fillEllipse (Rectangle<float> (r * 2, r * 2).withCentre (c.translated (0, 1.5f)));
    g.setGradientFill (ColourGradient (Colour (0xff3c3c3c), c.x, c.y - r, Colour (0xff0a0a0a), c.x, c.y + r, false));
    g.fillEllipse (Rectangle<float> (r * 2, r * 2).withCentre (c));
    const float ang = MathConstants<float>::pi * (-0.75f + 1.5f * v);
    g.setColour (Colour (0xffeeeeee));
    g.drawLine (c.x, c.y, c.x + std::sin (ang) * r * 0.8f, c.y - std::cos (ang) * r * 0.8f, 1.6f);
}

//==============================================================================
LookAndFeel::LookAndFeel()
{
    setColour (Label::textColourId, Colours::text);
    setColour (ComboBox::textColourId, Colours::text);
    setColour (ComboBox::backgroundColourId, Colours::box);
    setColour (ComboBox::outlineColourId, Colours::panelEdge);
    setColour (ComboBox::arrowColourId, Colours::text);
    setColour (PopupMenu::backgroundColourId, Colour (0xff1b1b1e));
    setColour (PopupMenu::textColourId, Colours::text);
    setColour (PopupMenu::headerTextColourId, Colours::orange);
    setColour (PopupMenu::highlightedBackgroundColourId, Colours::orange.withAlpha (0.85f));
    setColour (PopupMenu::highlightedTextColourId, Colours::bg);
    setColour (TextButton::buttonColourId, Colours::box);
    setColour (TextButton::textColourOffId, Colours::text);
    setColour (TextButton::textColourOnId, Colours::orange);
    setColour (Slider::textBoxTextColourId, Colours::text);
    setColour (Slider::textBoxOutlineColourId, Colours::panelEdge);
    setColour (Slider::textBoxBackgroundColourId, Colours::box);
    setColour (BubbleComponent::backgroundColourId, Colour (0xf0141416));
    setColour (BubbleComponent::outlineColourId, Colours::orange);
    setColour (TooltipWindow::textColourId, Colours::text);
    setColour (AlertWindow::backgroundColourId, Colour (0xff1b1b1e));
    setColour (AlertWindow::textColourId, Colours::text);
    setColour (AlertWindow::outlineColourId, Colours::orange);
    setColour (TextEditor::backgroundColourId, Colours::box);
    setColour (TextEditor::textColourId, Colours::text);
    setColour (TextEditor::outlineColourId, Colours::panelEdge);
    setColour (TextEditor::focusedOutlineColourId, Colours::orange);
}

void LookAndFeel::drawRotarySlider (Graphics& g, int x, int y, int w, int h, float pos,
                                    float startAngle, float endAngle, Slider&)
{
    const auto bounds = Rectangle<int> (x, y, w, h).toFloat();
    const float r = jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f - 1.0f;
    const auto c = bounds.getCentre();
    const float angle = startAngle + pos * (endAngle - startAngle);

    // Skala/tick di sekeliling kenop
    for (int i = 0; i <= 10; ++i)
    {
        const float a = startAngle + (float) i / 10.0f * (endAngle - startAngle);
        const float r1 = r * 0.9f, r2 = r * ((i % 5 == 0) ? 1.0f : 0.96f);
        g.setColour (Colours::textFaint);
        g.drawLine (c.x + std::sin (a) * r1, c.y - std::cos (a) * r1, c.x + std::sin (a) * r2, c.y - std::cos (a) * r2, 1.1f);
    }

    const float kr = r * 0.8f;
    // Bayangan
    g.setColour (Colours::black.withAlpha (0.65f));
    g.fillEllipse (Rectangle<float> (kr * 2.15f, kr * 2.15f).withCentre (c.translated (0, kr * 0.12f)));

    // Rim bergerigi
    g.setGradientFill (ColourGradient (Colour (0xff3d3d3d), c.x, c.y - kr, Colour (0xff070707), c.x, c.y + kr, false));
    g.fillEllipse (Rectangle<float> (kr * 2, kr * 2).withCentre (c));
    g.setColour (Colours::black.withAlpha (0.55f));
    for (int i = 0; i < 40; ++i)
    {
        const float a = (float) i / 40.0f * MathConstants<float>::twoPi;
        g.drawLine (c.x + std::sin (a) * kr * 0.86f, c.y - std::cos (a) * kr * 0.86f,
                    c.x + std::sin (a) * kr, c.y - std::cos (a) * kr, 1.0f);
    }

    // Permukaan atas
    const float tr = kr * 0.78f;
    g.setGradientFill (ColourGradient (Colour (0xff2e2e2e), c.x - tr * 0.5f, c.y - tr, Colour (0xff0c0c0c), c.x + tr * 0.3f, c.y + tr, true));
    g.fillEllipse (Rectangle<float> (tr * 2, tr * 2).withCentre (c));
    g.setColour (Colours::white.withAlpha (0.08f));
    g.drawEllipse (Rectangle<float> (tr * 2, tr * 2).withCentre (c), 1.0f);

    // Penunjuk oranye bercahaya
    const Point<float> p1 (c.x + std::sin (angle) * kr * 0.25f, c.y - std::cos (angle) * kr * 0.25f);
    const Point<float> p2 (c.x + std::sin (angle) * kr * 0.97f, c.y - std::cos (angle) * kr * 0.97f);
    g.setColour (Colours::orange.withAlpha (0.25f));
    g.drawLine ({ p1, p2 }, 6.0f);
    g.setColour (Colours::orange);
    g.drawLine ({ p1, p2 }, 2.6f);
}

void LookAndFeel::drawLinearSlider (Graphics& g, int x, int y, int w, int h, float pos, float, float,
                                    Slider::SliderStyle style, Slider& s)
{
    if (style != Slider::LinearVertical)
    {
        LookAndFeel_V4::drawLinearSlider (g, x, y, w, h, pos, 0, 0, style, s);
        return;
    }

    const auto b = Rectangle<int> (x, y, w, h).toFloat();
    const float cx = b.getCentreX();
    auto track = Rectangle<float> (6.0f, b.getHeight()).withCentre ({ cx, b.getCentreY() });
    g.setColour (Colour (0xff080808));
    g.fillRoundedRectangle (track, 3.0f);
    g.setColour (Colours::panelEdge);
    g.drawRoundedRectangle (track, 3.0f, 1.0f);

    // Garis skala
    g.setColour (Colours::textFaint);
    for (int i = 0; i <= 8; ++i)
    {
        const float yy = b.getY() + b.getHeight() * (float) i / 8.0f;
        const float len = (i == 4) ? 14.0f : 8.0f;
        g.drawLine (cx - 10 - len, yy, cx - 10, yy, 1.0f);
        g.drawLine (cx + 10, yy, cx + 10 + len, yy, 1.0f);
    }

    const float zeroY = b.getCentreY();
    g.setColour (Colours::orange);
    g.fillRect (Rectangle<float>::leftTopRightBottom (cx - 2, jmin (zeroY, pos), cx + 2, jmax (zeroY, pos)));

    auto thumb = Rectangle<float> (30.0f, 16.0f).withCentre ({ cx, pos });
    g.setColour (Colours::black.withAlpha (0.6f));
    g.fillRoundedRectangle (thumb.translated (0, 2), 3.0f);
    g.setGradientFill (ColourGradient (Colour (0xff5a5a5e), 0, thumb.getY(), Colour (0xff1e1e20), 0, thumb.getBottom(), false));
    g.fillRoundedRectangle (thumb, 3.0f);
    g.setColour (Colours::orange);
    g.drawLine (thumb.getX() + 4, thumb.getCentreY(), thumb.getRight() - 4, thumb.getCentreY(), 2.0f);
}

void LookAndFeel::drawComboBox (Graphics& g, int w, int h, bool, int, int, int, int, ComboBox& box)
{
    auto r = Rectangle<float> (0, 0, (float) w, (float) h).reduced (0.5f);
    g.setColour (Colour (0xff121214));
    g.fillRoundedRectangle (r, 6.0f);
    g.setColour (box.hasKeyboardFocus (false) ? Colours::orange : Colours::panelEdge);
    g.drawRoundedRectangle (r, 6.0f, 1.0f);

    const float s = (float) h * 0.32f;
    Path chevron;
    const float cx = (float) w - (float) h * 0.55f, cy = (float) h * 0.5f;
    chevron.startNewSubPath (cx - s * 0.6f, cy - s * 0.3f);
    chevron.lineTo (cx, cy + s * 0.3f);
    chevron.lineTo (cx + s * 0.6f, cy - s * 0.3f);
    g.setColour (Colours::text);
    g.strokePath (chevron, PathStrokeType (1.8f, PathStrokeType::curved, PathStrokeType::rounded));
}

void LookAndFeel::positionComboBoxText (ComboBox& box, Label& label)
{
    label.setBounds (12, 1, box.getWidth() - box.getHeight() - 12, box.getHeight() - 2);
    label.setFont (getComboBoxFont (box));
    label.setJustificationType (Justification::centredLeft);
}

Font LookAndFeel::getComboBoxFont (ComboBox& box)    { return font (jmin (15.0f, (float) box.getHeight() * 0.5f)); }
Font LookAndFeel::getPopupMenuFont()                  { return font (15.0f); }
Font LookAndFeel::getTextButtonFont (TextButton&, int h) { return font (jmin (14.0f, (float) h * 0.5f), true); }
Font LookAndFeel::getSliderPopupFont (Slider&)        { return font (13.0f, true); }

void LookAndFeel::drawPopupMenuBackground (Graphics& g, int w, int h)
{
    g.fillAll (findColour (PopupMenu::backgroundColourId));
    g.setColour (Colours::panelEdge);
    g.drawRect (0, 0, w, h);
}

void LookAndFeel::drawButtonBackground (Graphics& g, Button& b, const Colour&, bool over, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced (0.5f);
    g.setGradientFill (ColourGradient (Colour (0xff2a2a2e), 0, r.getY(), Colour (0xff17171a), 0, r.getBottom(), false));
    g.fillRoundedRectangle (r, 6.0f);
    g.setColour (down ? Colours::orange : over ? Colours::orange.withAlpha (0.6f) : Colours::panelEdge);
    g.drawRoundedRectangle (r, 6.0f, 1.0f);
}

Label* LookAndFeel::createSliderTextBox (Slider& s)
{
    auto* l = LookAndFeel_V4::createSliderTextBox (s);
    l->setFont (font (12.0f));
    return l;
}

void LookAndFeel::drawBubble (Graphics& g, BubbleComponent&, const Point<float>&, const Rectangle<float>& body)
{
    g.setColour (findColour (BubbleComponent::backgroundColourId));
    g.fillRoundedRectangle (body, 4.0f);
    g.setColour (Colours::orange);
    g.drawRoundedRectangle (body, 4.0f, 1.0f);
}

} // namespace jnui
