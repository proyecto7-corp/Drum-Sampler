// Interfaz de Sample Drum. Se incluye desde Plugin.cpp.
#pragma once
#ifndef SD_BUILD
 #define SD_BUILD 0
#endif
#include <complex>

namespace ui
{
// Colores del programa. Se eligen en Ajustes > Skins.
struct Skin { const char* name; juce::uint32 bg, card, well, line, text, dim, accent, point, pads[4]; };
static const Skin skins[] = {
    { "Original", 0xff121212, 0xff1b1b1c, 0xff141415, 0xff2f2f32, 0xffececee, 0xff8f8f95, 0xff35d6c3, 0xffd8d8dc,
      { 0xff35d6c3, 0xff4fc3ea, 0xff6fe3a5, 0xffa9e9df } },
    { "Azul noche", 0xff0f1222, 0xff1a1f35, 0xff12162a, 0xff2c3354, 0xffe8ebff, 0xff8a91b8, 0xff35d6c3, 0xffffe45e,
      { 0xff35d6c3, 0xff8b7bff, 0xffff6fa5, 0xff6fd06a } },
    { "Negro oro", 0xff070706, 0xff161513, 0xff0e0d0c, 0xff33302a, 0xfff4efe2, 0xff9b9485, 0xffd9b45b, 0xfff4efe2,
      { 0xff35d6c3, 0xff8b7bff, 0xffff6fa5, 0xff6fd06a } },
    { "Blanco", 0xffcfd1d6, 0xffe3e4e8, 0xffd8dadf, 0xffbdc0c8, 0xff23262f, 0xff5d6270, 0xff0b7f8c, 0xffc07800,
      { 0xff35d6c3, 0xff8b7bff, 0xffff6fa5, 0xff6fd06a } },
    { "Grafito", 0xff17181b, 0xff26282d, 0xff1c1e22, 0xff44474f, 0xfff5efe7, 0xffaaa299, 0xffff9f45, 0xffffd9a8,
      { 0xffff9f45, 0xffffc65c, 0xffff7f66, 0xffe6b98a } },
    { "Cian", 0xff0c171c, 0xff11586f, 0xff0b222b, 0xff2f7f96, 0xffe8fbff, 0xffa7d4df, 0xff5fe3ff, 0xffe8fbff,
      { 0xff5fe3ff, 0xff86cbff, 0xff86f0d6, 0xffc4efff } },
    { "Verde", 0xff131a0e, 0xff46611f, 0xff18220f, 0xff6f9138, 0xfff4fbe5, 0xffcadba6, 0xffc9f26a, 0xfff4fbe5,
      { 0xffc9f26a, 0xffece36a, 0xff93e67f, 0xffe2f7b0 } } };
constexpr int numSkins = (int) (sizeof(skins) / sizeof(skins[0]));
inline juce::Colour bg, card, well, line, text, dim, accent, point;
inline int skin = 0;
inline bool light = false;
inline void setSkin(int index)
{
    skin = juce::jlimit(0, numSkins - 1, index);
    const auto& s = skins[skin];
    bg = juce::Colour(s.bg); card = juce::Colour(s.card); well = juce::Colour(s.well); line = juce::Colour(s.line);
    text = juce::Colour(s.text); dim = juce::Colour(s.dim); accent = juce::Colour(s.accent); point = juce::Colour(s.point);
    light = card.getPerceivedBrightness() > 0.6f;
}
// realza sobre el fondo: aclara en los temas oscuros y oscurece en los claros
inline juce::Colour lift(juce::Colour c, float amount) { return light ? c.darker(amount * 0.5f) : c.brighter(amount); }
// preferencias de la ventana, comunes a todos los proyectos
inline juce::File prefsFile()
{
    return juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory).getChildFile("Sample Drum").getChildFile("ui.txt");
}

inline juce::Colour defaultColour(int pad)
{
    return juce::Colour(skins[skin].pads[(pad / 4) % 4]);   // cuatro tonos a juego con el skin
}
inline juce::Colour padColour(const Processor& proc, int pad)
{
    const auto c = proc.pads[pad].colour.load();
    return c != 0 ? juce::Colour(c) : defaultColour(pad);
}
inline juce::Font font(float size, bool bold = false)
{
    return juce::Font(juce::FontOptions(size, bold ? juce::Font::bold : juce::Font::plain));
}
inline void panel(juce::Graphics& g, juce::Rectangle<int> r, juce::Colour c = card)
{
    g.setColour(c);
    g.fillRoundedRectangle(r.toFloat(), 8.0f);
}

struct Look : public juce::LookAndFeel_V4
{
    Look() { apply(); }
    void apply()
    {
        setColour(juce::PopupMenu::textColourId, text);
        setColour(juce::PopupMenu::highlightedTextColourId, text);
        setColour(juce::ComboBox::arrowColourId, dim);
        setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
        setColour(juce::TooltipWindow::backgroundColourId, card);
        setColour(juce::TooltipWindow::textColourId, text);
        setColour(juce::TextEditor::textColourId, text);
        setColour(juce::CaretComponent::caretColourId, text);
        setColour(juce::ToggleButton::textColourId, text);
        setColour(juce::ToggleButton::tickColourId, accent);
        setColour(juce::ToggleButton::tickDisabledColourId, dim);
        setColour(juce::ScrollBar::thumbColourId, accent.withAlpha(0.7f));
        setColour(juce::AlertWindow::backgroundColourId, card);
        setColour(juce::AlertWindow::textColourId, text);
        setColour(juce::AlertWindow::outlineColourId, accent);
        setColour(juce::TextEditor::backgroundColourId, well);
        setColour(juce::TextEditor::outlineColourId, line);
        setColour(juce::Slider::textBoxTextColourId, text);
        setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        setColour(juce::Slider::thumbColourId, accent);
        setColour(juce::Slider::trackColourId, accent.withAlpha(0.6f));
        setColour(juce::Slider::backgroundColourId, line);
        setColour(juce::Label::textColourId, dim);
        setColour(juce::ComboBox::backgroundColourId, well);
        setColour(juce::ComboBox::outlineColourId, line);
        setColour(juce::ComboBox::textColourId, text);
        setColour(juce::PopupMenu::backgroundColourId, card);
        setColour(juce::PopupMenu::highlightedBackgroundColourId, line);
        setColour(juce::TextButton::buttonColourId, well);
        setColour(juce::TextButton::buttonOnColourId, accent);
        setColour(juce::TextButton::textColourOffId, text);
        setColour(juce::TextButton::textColourOnId, bg);
    }
    void drawRotarySlider(juce::Graphics& g, int x, int y, int w, int h, float pos,
                          float from, float to, juce::Slider& s) override
    {
        const auto r = juce::Rectangle<int>(x, y, w, h).toFloat().reduced(4.0f);
        const float radius = juce::jmin(r.getWidth(), r.getHeight()) * 0.5f;
        const auto c = r.getCentre();
        const float angle = from + pos * (to - from);
        const bool bipolar = s.getMinimum() < 0 && juce::approximatelyEqual(s.getMaximum(), -s.getMinimum());
        const auto arc = [&](float a, float b, juce::Colour colour)
        {
            juce::Path p;
            p.addCentredArc(c.x, c.y, radius - 2, radius - 2, 0, a, b, true);
            g.setColour(colour);
            g.strokePath(p, juce::PathStrokeType(4.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        };
        arc(from, to, line);
        arc(bipolar ? (from + to) * 0.5f : from, angle, s.findColour(juce::Slider::thumbColourId));
        g.setColour(lift(well, 0.15f));
        g.fillEllipse(juce::Rectangle<float>(radius * 1.3f, radius * 1.3f).withCentre(c));
        g.setColour(text);
        g.drawLine({ c.getPointOnCircumference(radius * 0.2f, angle), c.getPointOnCircumference(radius * 0.6f, angle) }, 2.5f);
    }
};

struct MenuSlider : public juce::Slider
{
    std::function<void()> onMenu;
    double coarse = 0;   // salto al arrastrar; con Shift se ajustan los decimales. 0: sin saltos
    bool rightText = false;   // el valor pegado a la derecha
    void lookAndFeelChanged() override
    {
        juce::Slider::lookAndFeelChanged();
        for (auto* child : getChildren())
            if (auto* label = dynamic_cast<juce::Label*>(child); label != nullptr && rightText)
                label->setJustificationType(juce::Justification::centredRight);
    }
    double snapValue(double value, DragMode mode) override
    {
        if (coarse <= 0 || mode == notDragging || juce::ModifierKeys::currentModifiers.isShiftDown()) return value;
        return std::round(value / coarse) * coarse;
    }
    void mouseWheelMove(const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel) override
    {
        if (coarse <= 0 || ! isEnabled()) { juce::Slider::mouseWheelMove(e, wheel); return; }
        const float move = std::abs(wheel.deltaY) > 0 ? wheel.deltaY : wheel.deltaX;   // Shift+rueda llega en X
        if (move != 0) setValue(getValue() + (move > 0 ? 1 : -1) * (e.mods.isShiftDown() ? coarse * 0.1 : coarse), juce::sendNotificationSync);
    }
    void mouseDown(const juce::MouseEvent& e) override
    {
        if (e.mods.isPopupMenu()) { if (onMenu) onMenu(); return; }
        if (coarse > 0) setMouseDragSensitivity(e.mods.isShiftDown() ? 2000 : 250);
        juce::Slider::mouseDown(e);
    }
    void mouseDrag(const juce::MouseEvent& e) override { if (! e.mods.isPopupMenu()) juce::Slider::mouseDrag(e); }
    void mouseUp(const juce::MouseEvent& e) override { if (! e.mods.isPopupMenu()) juce::Slider::mouseUp(e); }
};

// -1..1 como L10 ... C ... R10
inline juce::String panText(double v)
{
    const double amount = std::round(std::abs(v) * 100.0) / 10.0;
    if (amount < 0.05) return "C";
    const bool whole = std::abs(amount - std::round(amount)) < 0.05;
    return (v < 0 ? "L" : "R") + (whole ? juce::String(juce::roundToInt(amount)) : juce::String(amount, 1));
}
inline double panValue(const juce::String& t)
{
    const auto s = t.trim().toUpperCase();
    if (s.startsWithChar('C')) return 0.0;
    const double amount = s.retainCharacters("0123456789.-").getDoubleValue() / 10.0;
    return s.startsWithChar('L') ? -amount : amount;
}

struct Knob : public juce::Component
{
    Knob(Processor& p, const int& sel, int id, std::function<void()> edited) : proc(p), selected(sel), param(id)
    {
        const auto& s = settings[id];
        slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 74, 16);
        juce::StringArray names;
        if (id == FiltType) names = { "Off", "Paso bajo", "Paso alto", "Banda" };
        if (id == DistType) names = { "Off", "Suave", "Dura", "Fold" };
        if (id == Choke) names = { "Off", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Self" };
        if (id == Volume || id == Pitch) slider.coarse = 1.0;
        if (id == Pan) slider.coarse = 0.1;   // L10 ... C ... R10
        slider.textFromValueFunction = [names, id, step = s.step](double v)
        {
            if (id == Pan) return panText(v);
            if (id == Pitch) return juce::String(std::abs(v) < 0.05 ? 0.0 : v, 1);
            if (id == Decay && v > 7.999) return juce::String("Max");
            if (! names.isEmpty()) return names[juce::roundToInt(v)];
            return juce::String(std::abs(v) < 0.0005 ? 0.0 : v, step >= 1.0f ? 0 : step >= 0.1f ? 1 : 2);
        };
        slider.setRange(s.min, s.max, s.step);
        if (id == Decay) slider.setSkewFactorFromMidPoint(0.6);
        if (id == Cutoff || id == CompAtk || id == CompRel) slider.setSkewFactorFromMidPoint(std::sqrt(s.min * s.max));
        slider.setDoubleClickReturnValue(true, s.def);
        if (id == Pan) slider.valueFromTextFunction = [](const juce::String& t) { return panValue(t); };
        slider.onValueChange = [this, edited]
        {
            auto& v = proc.pads[selected].v;
            v[param] = (float) slider.getValue();
            // evita que el paso alto o banda queden mudos con el corte al maximo
            if (param == FiltType && slider.getValue() > 1.5 && v[Cutoff] > 15000.0f)
                v[Cutoff] = slider.getValue() > 2.5 ? 1000.0f : 200.0f;
            edited();
        };
        label.setText(s.label, juce::dontSendNotification);
        label.setFont(font(12.0f));
        label.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(slider);
        addAndMakeVisible(label);
    }
    void refresh()
    {
        slider.setValue(proc.pads[selected].v[param].load(), juce::dontSendNotification);
        slider.setColour(juce::Slider::thumbColourId, padColour(proc, selected));
        slider.updateText();
        slider.repaint();
    }
    void resized() override
    {
        auto r = getLocalBounds();
        label.setBounds(r.removeFromTop(16));
        slider.setBounds(r);
    }
    Processor& proc;
    const int& selected;
    int param;
    MenuSlider slider;
    juce::Label label;
};

// Boton cuadrado con icono, sin texto (el nombre sale al pasar el mouse)
struct IconButton : public juce::Button
{
    enum Kind { ColourDot, Midi, Note, Reset, Add, Remove, Save, Load, Output };
    IconButton(Kind k, const juce::String& tip) : juce::Button(tip), kind(k) { setTooltip(tip); }
    Kind kind;
    juce::Colour tint;
    juce::String number;   // salida elegida
    void paintButton(juce::Graphics& g, bool over, bool down) override
    {
        const auto r = getLocalBounds().toFloat().reduced(1.0f);
        const bool on = getToggleState();
        g.setColour(on ? accent : down || over ? line : well);
        g.fillRoundedRectangle(r, 6.0f);
        g.setColour(line);
        g.drawRoundedRectangle(r, 6.0f, 1.0f);
        g.setColour((on ? bg : ui::text).withAlpha(isEnabled() ? 1.0f : 0.3f));
        const auto c = r.getCentre();
        const float u = juce::jmin(r.getWidth(), r.getHeight()) * 0.27f;
        const juce::PathStrokeType pen(1.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded);
        juce::Path p;
        const auto dot = [&](float x, float y, float d) { g.fillEllipse(juce::Rectangle<float>(d, d).withCentre({ x, y })); };
        const auto segment = [&](float x1, float y1, float x2, float y2) { p.startNewSubPath(c.x + x1 * u, c.y + y1 * u); p.lineTo(c.x + x2 * u, c.y + y2 * u); };
        switch (kind)
        {
            case ColourDot: g.setColour(tint); dot(c.x, c.y, u * 2.3f); return;
            case Output: g.setFont(font(15.0f, true)); g.drawText(number, r, juce::Justification::centred); return;
            case Midi:
                g.drawEllipse(juce::Rectangle<float>(u * 2.6f, u * 2.6f).withCentre(c), 1.6f);
                for (int i = 0; i < 5; ++i)
                {
                    const float a = pi * 0.25f * (float) i;
                    dot(c.x + std::cos(a) * u * 0.75f, c.y + std::sin(a) * u * 0.75f - u * 0.25f, 2.6f);
                }
                return;
            case Note:
                dot(c.x - u * 0.45f, c.y + u * 0.7f, u * 0.95f);
                segment(0.0f, 0.7f, 0.0f, -1.15f); segment(0.0f, -1.15f, 0.9f, -0.65f);
                break;
            case Add: segment(-1, 0, 1, 0); segment(0, -1, 0, 1); break;
            case Remove:
                segment(-1.0f, -0.6f, 1.0f, -0.6f); segment(-0.35f, -1.05f, 0.35f, -1.05f);
                segment(-0.7f, -0.6f, -0.55f, 1.1f); segment(-0.55f, 1.1f, 0.55f, 1.1f); segment(0.55f, 1.1f, 0.7f, -0.6f);
                break;
            case Reset:
            {
                // circulo de una linea con punta triangular arriba y hueco entre punta y cola
                const float radius = u * 1.05f;
                const auto at = [&](float angle, float distance) { return juce::Point<float>(c.x + std::sin(angle) * distance, c.y - std::cos(angle) * distance); };
                p.addCentredArc(c.x, c.y, radius, radius, 0, 0.75f, 5.4f, true);
                juce::Path head;
                // la punta sale de la linea siguiendo su direccion
                const float start = 0.75f;
                const juce::Point<float> base = at(start, radius), ahead(-std::cos(start), -std::sin(start)), side(std::sin(start), -std::cos(start));
                head.addTriangle(base + ahead * (radius * 0.85f), base + side * (radius * 0.6f), base - side * (radius * 0.6f));
                g.fillPath(head);
                break;
            }
            case Save:   // disquete
                p.startNewSubPath(c.x - u, c.y - u); p.lineTo(c.x + u * 0.55f, c.y - u); p.lineTo(c.x + u, c.y - u * 0.55f);
                p.lineTo(c.x + u, c.y + u); p.lineTo(c.x - u, c.y + u); p.closeSubPath();
                p.addRectangle(c.x - u * 0.55f, c.y + u * 0.15f, u * 1.1f, u * 0.85f);
                segment(-0.45f, -0.5f, 0.3f, -0.5f);
                break;
            case Load:   // carpeta abierta
                p.startNewSubPath(c.x - u * 1.1f, c.y + u * 0.85f); p.lineTo(c.x - u * 1.1f, c.y - u * 0.85f);
                p.lineTo(c.x - u * 0.35f, c.y - u * 0.85f); p.lineTo(c.x, c.y - u * 0.45f);
                p.lineTo(c.x + u * 0.85f, c.y - u * 0.45f); p.lineTo(c.x + u * 0.85f, c.y - u * 0.1f);
                p.startNewSubPath(c.x - u * 1.1f, c.y + u * 0.85f); p.lineTo(c.x - u * 0.6f, c.y - u * 0.1f);
                p.lineTo(c.x + u * 1.25f, c.y - u * 0.1f); p.lineTo(c.x + u * 0.75f, c.y + u * 0.85f); p.closeSubPath();
                break;
        }
        g.strokePath(p, pen);
    }
};

struct PadButton : public juce::Component
{
    int pad = 0, layers = 0, note = 0;
    juce::Colour tint;
    bool selected = false, over = false;
    float flash = 0;
    juce::String name;
    std::function<void(float)> onHit;
    std::function<void()> onMenu;
    std::function<void(juce::Point<int>, bool)> onDrag;   // posicion en pantalla, soltado
    bool dragging = false;
    std::function<void()> onPress;
    std::function<void(bool, bool)> onModifier;   // Ctrl, Shift
    std::function<void(juce::Point<int>)> onSweep;   // arrastre con Ctrl o Shift
    bool sweeping = false, copying = false;   // copying: Ctrl+arrastrar duplica el pad

    void mouseDown(const juce::MouseEvent& e) override
    {
        dragging = false;
        copying = ! e.mods.isPopupMenu() && e.mods.isCommandDown() && ! e.mods.isShiftDown();
        sweeping = ! e.mods.isPopupMenu() && e.mods.isShiftDown();
        if (onPress) onPress();
        if (e.mods.isPopupMenu()) onMenu();
        else if (sweeping) onModifier(e.mods.isCommandDown(), e.mods.isShiftDown());
        else if (copying) return;   // se decide al soltar o arrastrar
        else onHit(juce::jlimit(0.05f, 1.0f, 1.0f - e.position.y / getHeight()));
    }
    void mouseDrag(const juce::MouseEvent& e) override
    {
        if (sweeping) { onSweep(e.getScreenPosition()); return; }
        if (e.mods.isPopupMenu() || (! dragging && e.getDistanceFromDragStart() < 12)) return;
        dragging = true;
        setMouseCursor(copying ? juce::MouseCursor::CopyingCursor : juce::MouseCursor::DraggingHandCursor);
        onDrag(e.getScreenPosition(), false);
    }
    void mouseUp(const juce::MouseEvent& e) override
    {
        if (! dragging)
        {
            if (copying) onModifier(true, false);   // Ctrl+clic sin mover: seleccionar
            return;
        }
        dragging = false;
        setMouseCursor(juce::MouseCursor::NormalCursor);
        onDrag(e.getScreenPosition(), true);
    }
    void paint(juce::Graphics& g) override
    {
        const auto r = getLocalBounds().toFloat().reduced(3.0f);
        const auto colour = tint;
        g.setColour((layers > 0 ? card.interpolatedWith(colour, 0.22f) : well).interpolatedWith(colour, flash * 0.7f));
        g.fillRoundedRectangle(r, 9.0f);
        g.setColour(selected || over ? colour : line);
        g.drawRoundedRectangle(r, 9.0f, selected || over ? 2.5f : 1.0f);

        auto inner = getLocalBounds().reduced(10, 8);
        g.setFont(font(11.0f));
        g.setColour(dim);
        g.drawText(juce::MidiMessage::getMidiNoteName(note, true, true, 3), inner, juce::Justification::topRight);
        g.setFont(font(13.0f, true));
        g.setColour(name.isNotEmpty() ? text : lift(line, 0.4f));
        g.drawFittedText(name.isNotEmpty() ? name : juce::String("+"), inner.reduced(0, 14), juce::Justification::centred, 2);
        g.setColour(colour);
        for (int i = 0; i < juce::jmin(layers, 16); ++i)   // un punto por capa
            g.fillEllipse((float) inner.getX() + i * 5.0f, (float) inner.getBottom() - 4.0f, 3.5f, 3.5f);
    }
};

// Forma de onda: marcadores S y E y curva de volumen con puntos libres
struct Wave : public juce::Component
{
    Wave(Processor& p, const int& sel, const int& lay) : proc(p), selected(sel), layer(lay) {}
    Processor& proc;
    const int &selected, &layer;
    std::function<void()> onEdit;
    enum Drag { None, Marker, Point, Bend };
    Drag dragging = None;
    int index = 0;
    float startY = 0, startCurve = 0;

    float startX() const { return proc.pads[selected].v[Start].load() * getWidth(); }
    float endX() const { return proc.pads[selected].v[End].load() * getWidth(); }
    juce::Point<float> toScreen(float x, float y) const
    {
        return { startX() + x * (endX() - startX()), 26.0f + (1 - y) * (getHeight() - 46.0f) };
    }
    juce::Point<float> fromScreen(juce::Point<float> p) const
    {
        return { juce::jlimit(0.0f, 1.0f, (p.x - startX()) / juce::jmax(1.0f, endX() - startX())),
                 juce::jlimit(0.0f, 1.0f, 1 - (p.y - 26.0f) / (getHeight() - 46.0f)) };
    }
    juce::Point<float> middle(int i) const
    {
        const auto& e = proc.pads[selected].env;
        const float x = (e.x[i] + e.x[i + 1]) * 0.5f;
        return toScreen(x, e.at(x));
    }
    int pointAt(juce::Point<float> p) const
    {
        const auto& e = proc.pads[selected].env;
        for (int i = 0; i < e.n; ++i) if (toScreen(e.x[i], e.y[i]).getDistanceFrom(p) < 9) return i;
        return -1;
    }

    void paint(juce::Graphics& g) override
    {
        panel(g, getLocalBounds(), well);
        const auto& p = proc.pads[selected];
        g.setFont(font(13.0f));
        g.setColour(dim);
        if (layer < 0 || layer >= p.numLayers)
        {
            g.drawText("Arrastra aqui una o varias muestras", getLocalBounds(), juce::Justification::centred);
            return;
        }
        const auto& l = p.layers[layer];
        if (l.sample == nullptr)
        {
            g.drawFittedText("No se encontro: " + l.path, getLocalBounds().reduced(8), juce::Justification::centred, 3);
            return;
        }
        const auto& data = l.sample->data;
        const int len = data.getNumSamples(), w = getWidth();
        const float from = startX(), to = endX();
        const float mid = getHeight() * 0.5f, h = getHeight() * 0.42f;
        const auto colour = padColour(proc, selected);
        for (int x = 0; x < w; ++x)
        {
            const int a = (int) ((juce::int64) x * len / w);
            const auto range = data.findMinMax(0, a, juce::jmin(len - a, juce::jmax(1, len / w)));
            const bool inside = x >= from && x <= to;
            g.setColour(inside ? colour.withAlpha(0.18f) : line);
            g.drawVerticalLine(x, mid - range.getEnd() * h, mid - range.getStart() * h + 1.0f);
            if (! inside) continue;
            // la onda tal como suena con la curva de volumen
            const float amount = p.env.at(juce::jlimit(0.0f, 1.0f, ((float) x - from) / juce::jmax(1.0f, to - from)));
            g.setColour(colour.withAlpha(0.85f));
            g.drawVerticalLine(x, mid - range.getEnd() * h * amount, mid - range.getStart() * h * amount + 1.0f);
        }
        for (int i = 0; i < 2; ++i)
        {
            const float x = juce::jlimit(1.0f, w - 2.0f, i == 0 ? from : to);
            g.setColour(text.withAlpha(0.8f));
            g.fillRect(x - 0.5f, 0.0f, 1.5f, (float) getHeight());
            const juce::Rectangle<float> tab(i == 0 ? x : x - 16.0f, getHeight() - 17.0f, 16.0f, 16.0f);
            g.fillRoundedRectangle(tab, 3.0f);
            g.setColour(bg);
            g.drawText(i == 0 ? "S" : "E", tab, juce::Justification::centred);
        }
        juce::Path curve;
        curve.startNewSubPath(toScreen(0, p.env.y[0]));
        for (int i = 0; i < p.env.n - 1; ++i)
            for (int k = 1; k <= 24; ++k)
            {
                const float x = p.env.x[i] + (p.env.x[i + 1] - p.env.x[i]) * k / 24.0f;
                curve.lineTo(toScreen(x, k == 24 ? p.env.y[i + 1] : p.env.at(x)));
            }
        g.setColour(text);
        g.strokePath(curve, juce::PathStrokeType(2.0f));
        for (int i = 0; i < p.env.n - 1; ++i)
            g.drawEllipse(juce::Rectangle<float>(8, 8).withCentre(middle(i)), 1.2f);
        g.setColour(point);
        for (int i = 0; i < p.env.n; ++i)
            g.fillEllipse(juce::Rectangle<float>(9, 9).withCentre(toScreen(p.env.x[i], p.env.y[i])));
        g.setColour(text);
        g.drawText(juce::File(l.path).getFileName(), getLocalBounds().reduced(8, 4), juce::Justification::topLeft);
    }
    void mouseDown(const juce::MouseEvent& e) override
    {
        dragging = None;
        if (e.mods.isCtrlDown() || e.mods.isCommandDown())   // reservado para restablecer (doble clic)
            if (! e.mods.isRightButtonDown()) return;
        const auto pos = e.position;
        auto env = proc.pads[selected].env;
        const int point = pointAt(pos);
        if (e.mods.isPopupMenu())
        {
            if (point > 0) { env.remove(point); proc.setEnvelope(selected, env); onEdit(); }
            return;
        }
        const bool onTab = pos.y > getHeight() - 18;
        if (point >= 0 && ! onTab) { dragging = Point; index = point; return; }
        for (int i = 0; i < env.n - 1; ++i)
            if (middle(i).getDistanceFrom(pos) < 9)
            {
                dragging = Bend; index = i; startY = pos.y; startCurve = env.c[i];
                return;
            }
        const float ds = std::abs(pos.x - startX()), de = std::abs(pos.x - endX());
        if (onTab || juce::jmin(ds, de) < 7) { dragging = Marker; index = ds <= de ? Start : End; mouseDrag(e); return; }
        // un solo clic crea un punto y permite arrastrarlo enseguida
        if (layer >= 0 && layer < proc.pads[selected].numLayers && pos.x > startX() && pos.x < endX() && env.n < Envelope::maxPoints)
        {
            const auto p = fromScreen(pos);
            int at = 1;
            while (at < env.n - 1 && env.x[at] < p.x) ++at;
            env.insert(p.x, p.y);
            proc.setEnvelope(selected, env);
            dragging = Point; index = at;
            onEdit();
        }
    }
    void mouseDrag(const juce::MouseEvent& e) override
    {
        auto& v = proc.pads[selected].v;
        auto env = proc.pads[selected].env;
        if (dragging == Marker)
        {
            const float x = juce::jlimit(0.0f, 1.0f, e.position.x / getWidth());
            v[index] = index == Start ? juce::jmin(x, v[End].load()) : juce::jmax(x, v[Start].load());
        }
        else if (dragging == Point && index < env.n)
        {
            const auto p = fromScreen(e.position);
            env.y[index] = p.y;
            if (index > 0 && index < env.n - 1) env.x[index] = juce::jlimit(env.x[index - 1], env.x[index + 1], p.x);
            proc.setEnvelope(selected, env);
        }
        else if (dragging == Bend)
        {
            // arrastrar hacia arriba sube la curva
            const float direction = env.y[index + 1] >= env.y[index] ? 1.0f : -1.0f;
            env.c[index] = juce::jlimit(-1.0f, 1.0f, startCurve + direction * (e.position.y - startY) / 60.0f);
            proc.setEnvelope(selected, env);
        }
        else return;
        onEdit();
    }
    void mouseDoubleClick(const juce::MouseEvent& e) override
    {
        if (! (e.mods.isCtrlDown() || e.mods.isCommandDown()))   // doble clic: quita el punto
        {
            auto env = proc.pads[selected].env;
            const int point = pointAt(e.position);
            if (e.mods.isPopupMenu() || point <= 0 || point >= env.n - 1) return;   // S y E no se quitan
            env.remove(point);
            proc.setEnvelope(selected, env);
            dragging = None;
            onEdit();
            return;
        }
        proc.setEnvelope(selected, Envelope());
        proc.pads[selected].v[Start] = 0.0f;
        proc.pads[selected].v[End] = 1.0f;
        onEdit();
    }
};

// Grafica de la envolvente y de cada efecto. En el EQ los puntos se arrastran.
struct Graph : public juce::Component
{
    enum Kind { Shape, Distortion, Filter, Eq, Transient, Comp };
    Graph(Processor& p, const int& sel, const int& lay) : proc(p), selected(sel), layer(lay) {}
    Processor& proc;
    const int &selected, &layer;
    Kind kind = Shape;
    std::function<void()> onEdit;
    int band = -1;

    // datos en vivo del pad seleccionado
    static constexpr int window = 2048, history = 240;
    float liveIn[window] {}, liveOut[window] {}, levels[512] {};
    float pastIn[history] {}, pastOut[history] {};
    float inputPeak = 0, reductionDb = 0;
    juce::uint32 seen = 0;

    void update()   // lo llama el temporizador de la interfaz
    {
        const auto count = proc.scopeCount.load();
        auto fresh = count - seen;
        seen = count;
        if (fresh > 0)
        {
            fresh = juce::jmin(fresh, (juce::uint32) Processor::scopeSize);
            for (int i = 0; i < window; ++i)
            {
                const auto at = (count - (juce::uint32) window + (juce::uint32) i) % Processor::scopeSize;
                liveIn[i] = proc.scopeIn[at].load();
                liveOut[i] = proc.scopeOut[at].load();
            }
            for (juce::uint32 start = count - fresh; start != count;)
            {
                const auto size = juce::jmin((juce::uint32) 256, count - start);
                float a = 0, b = 0;
                for (juce::uint32 i = 0; i < size; ++i)
                {
                    a = juce::jmax(a, std::abs(proc.scopeIn[(start + i) % Processor::scopeSize].load()));
                    b = juce::jmax(b, std::abs(proc.scopeOut[(start + i) % Processor::scopeSize].load()));
                }
                push(a, b);
                start += size;
            }
            reductionDb = proc.reduction.load();
        }
        else   // sin audio: todo cae suavemente
        {
            for (int i = 0; i < window; ++i) { liveIn[i] *= 0.7f; liveOut[i] *= 0.7f; }
            for (int i = 0; i < 4; ++i) push(0, 0);
            reductionDb *= 0.8f;
        }
        float peak = 0;
        for (float v : liveIn) peak = juce::jmax(peak, std::abs(v));
        inputPeak = juce::jmax(peak, inputPeak * 0.8f);

        std::vector<std::complex<float>> a(window);
        for (int i = 0; i < window; ++i) a[(size_t) i] = liveOut[i] * (0.5f - 0.5f * std::cos(2.0f * pi * (float) i / window));
        fft(a);
        for (int i = 0; i < 512; ++i)
        {
            const int bin = juce::jlimit(1, window / 2 - 1, (int) (20.0f * std::pow(1000.0f, i / 511.0f) * window / proc.sampleRate()));
            const float level = juce::jlimit(0.0f, 1.0f, (juce::Decibels::gainToDecibels(std::abs(a[(size_t) bin]) * 4.0f / window) + 72) / 72);
            levels[i] = juce::jmax(level, levels[i] * 0.85f);
        }
        repaint();
    }
    void push(float in, float out)
    {
        std::memmove(pastIn, pastIn + 1, sizeof(float) * (history - 1));
        std::memmove(pastOut, pastOut + 1, sizeof(float) * (history - 1));
        pastIn[history - 1] = in;
        pastOut[history - 1] = out;
    }
    bool sounding() const
    {
        for (int i = 0; i < history; ++i) if (pastIn[i] > 0.002f) return true;
        return false;
    }

    float freqToX(float f) const { return 8 + std::log(f / 20.0f) / std::log(1000.0f) * (getWidth() - 16); }
    float xToFreq(float x) const { return 20.0f * std::pow(1000.0f, juce::jlimit(0.0f, 1.0f, (x - 8) / (getWidth() - 16))); }
    float dbToY(float db) const { return getHeight() * 0.5f - db / 24.0f * (getHeight() * 0.5f - 8); }
    float yToDb(float y) const { return (getHeight() * 0.5f - y) / (getHeight() * 0.5f - 8) * 24.0f; }
    juce::Point<float> node(int b) const
    {
        const auto& v = proc.pads[selected].v;
        return { freqToX(v[EqFreq + b].load()), dbToY(v[EqGain + b].load()) };
    }
    int nodeAt(juce::Point<float> p) const
    {
        int best = -1;
        float distance = 14;
        for (int b = 0; b < 6; ++b)
            if (node(b).getDistanceFrom(p) < distance) { best = b; distance = node(b).getDistanceFrom(p); }
        return best;
    }
    std::function<void()> onMenu;
    void mouseDown(const juce::MouseEvent& e) override
    {
        if (e.mods.isPopupMenu()) { band = -1; if (onMenu) onMenu(); return; }
        band = kind == Eq ? nodeAt(e.position) : -1;
        repaint();
    }
    void mouseDrag(const juce::MouseEvent& e) override
    {
        if (band < 0) return;
        auto& v = proc.pads[selected].v;
        v[EqFreq + band] = xToFreq(e.position.x);
        v[EqGain + band] = juce::jlimit(-18.0f, 18.0f, yToDb(e.position.y));
        onEdit();
    }
    void mouseDoubleClick(const juce::MouseEvent& e) override
    {
        const int b = kind == Eq ? nodeAt(e.position) : -1;
        if (b < 0) return;
        for (int id : { EqGain + b, EqFreq + b, EqQ + b }) proc.pads[selected].v[id] = settings[id].def;
        onEdit();
    }
    void mouseWheelMove(const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel) override
    {
        const int b = kind == Eq ? nodeAt(e.position) : -1;
        if (b < 1 || b > 4) return;   // los extremos son shelf
        auto& q = proc.pads[selected].v[EqQ + b];
        q = juce::jlimit(0.3f, 10.0f, q.load() * std::pow(2.0f, wheel.deltaY * 2.0f));
        band = b;
        onEdit();
    }

    const Sample* current() const
    {
        const auto& p = proc.pads[selected];
        return layer >= 0 && layer < p.numLayers ? p.layers[layer].sample.get() : nullptr;
    }
    static void fft(std::vector<std::complex<float>>& a)   // radix-2
    {
        const int size = (int) a.size();
        for (int i = 1, j = 0; i < size; ++i)
        {
            int bit = size >> 1;
            for (; j & bit; bit >>= 1) j ^= bit;
            j ^= bit;
            if (i < j) std::swap(a[(size_t) i], a[(size_t) j]);
        }
        for (int len = 2; len <= size; len <<= 1)
        {
            const auto step = std::polar(1.0f, -2.0f * pi / (float) len);
            for (int i = 0; i < size; i += len)
            {
                std::complex<float> w(1);
                for (int k = 0; k < len / 2; ++k, w *= step)
                {
                    const auto u = a[(size_t) (i + k)], t = w * a[(size_t) (i + k + len / 2)];
                    a[(size_t) (i + k)] = u + t;
                    a[(size_t) (i + k + len / 2)] = u - t;
                }
            }
        }
    }
    // respuesta en frecuencia medida con el mismo codigo que suena
    std::vector<std::complex<float>> response() const
    {
        Pad probe;
        const auto& v = proc.pads[selected].v;
        const int first = kind == Filter ? (int) FiltType : (int) EqGain, last = kind == Filter ? (int) Slope : (int) EqEnd;
        for (int k = first; k <= last; ++k) probe.v[k] = v[k].load();
        std::vector<float> left(4096), right(4096);
        left[0] = 1.0f;
        float* ch[2] = { left.data(), right.data() };
        PadFx fx;
        fx.process(probe, ch, 4096, 44100.0);
        std::vector<std::complex<float>> h(left.begin(), left.end());
        fft(h);
        return h;
    }
    void paintSpectrum(juce::Graphics& g)   // espectro en vivo sobre el de la muestra
    {
        juce::Path live;
        live.startNewSubPath(8.0f, getHeight() - 4.0f);
        for (int i = 0; i < 512; ++i)
            live.lineTo(8 + (getWidth() - 16) * i / 511.0f, getHeight() - 4 - levels[i] * (getHeight() - 12));
        live.lineTo(getWidth() - 8.0f, getHeight() - 4.0f);
        g.setColour(padColour(proc, selected).withAlpha(0.3f));
        g.fillPath(live);
        const auto* sample = current();
        if (sample == nullptr) return;
        std::vector<std::complex<float>> a(4096);
        const int n = juce::jmin(4096, sample->data.getNumSamples());
        for (int i = 0; i < n; ++i) a[(size_t) i] = sample->data.getSample(0, i);
        fft(a);
        juce::Path path;
        path.startNewSubPath(8.0f, getHeight() - 4.0f);
        for (int x = 8; x < getWidth() - 8; x += 2)
        {
            const int lo = juce::jlimit(1, 2047, (int) (xToFreq((float) x) * 4096 / sample->rate));
            const int hi = juce::jlimit(lo, 2047, (int) (xToFreq((float) x + 2) * 4096 / sample->rate));
            float peak = 0;
            for (int k = lo; k <= hi; ++k) peak = juce::jmax(peak, std::abs(a[(size_t) k]));
            const float level = juce::jlimit(0.0f, 1.0f, (juce::Decibels::gainToDecibels(peak / 1024.0f) + 80) / 80);
            path.lineTo((float) x, getHeight() - 4 - level * (getHeight() - 12));
        }
        path.lineTo(getWidth() - 8.0f, getHeight() - 4.0f);
        g.setColour(padColour(proc, selected).withAlpha(0.08f));
        g.fillPath(path);
    }

    // curva con relleno degradado y brillo
    void stroke(juce::Graphics& g, const juce::Path& path, float baseline) const
    {
        const auto colour = padColour(proc, selected);
        const auto bounds = path.getBounds();
        auto area = path;
        area.lineTo(bounds.getRight(), baseline);
        area.lineTo(bounds.getX(), baseline);
        area.closeSubPath();
        g.setGradientFill({ colour.withAlpha(0.35f), 0, 0, colour.withAlpha(0.06f), 0, (float) getHeight(), false });
        g.fillPath(area);
        g.setColour(colour.withAlpha(0.25f));
        g.strokePath(path, juce::PathStrokeType(7.0f));
        g.setColour(colour);
        g.strokePath(path, juce::PathStrokeType(2.2f));
    }
    static void note(juce::Graphics& g, const juce::String& t, float x, float y, float w = 100)
    {
        g.setColour(dim);
        g.setFont(font(10.0f));
        g.drawText(t, juce::Rectangle<float>(x, y, w, 12.0f), juce::Justification::left);
    }

    void paintOverChildren(juce::Graphics& g) override
    {
        const int effectIndex = kind == Eq ? 0 : kind == Transient ? 1 : kind == Filter ? 2 : kind == Distortion ? 3 : kind == Comp ? 4 : -1;
        const auto& v = proc.pads[selected].v;
        const bool tabOff = effectIndex >= 0 ? v[FxAllOn] <= 0.5f : v[FormaOn] <= 0.5f;
        if (! tabOff && (effectIndex < 0 || v[FxOn + effectIndex].load() > 0.5f)) return;
        g.setColour(well.withAlpha(0.7f));
        g.fillRoundedRectangle(getLocalBounds().toFloat(), 8.0f);
        g.setColour(text);
        g.setFont(font(13.0f, true));
        g.drawText(juce::String::fromUTF8(tabOff ? "Bypass (clic en la pesta\xc3\xb1" "a para activar)" : "Desactivado (clic en el nombre para activar)"),
                   getLocalBounds(), juce::Justification::centred);
    }
    void paint(juce::Graphics& g) override
    {
        panel(g, getLocalBounds(), well);
        const auto r = getLocalBounds().toFloat().reduced(8.0f);
        const auto& v = proc.pads[selected].v;
        const auto colour = padColour(proc, selected);
        juce::Path path;
        bool started = false;   // Path::isEmpty no sirve: es true hasta la primera linea
        const auto add = [&](float x, float y)
        {
            y = juce::jlimit(r.getY(), r.getBottom(), y);
            if (started) path.lineTo(x, y); else path.startNewSubPath(x, y);
            started = true;
        };

        if (kind == Filter || kind == Eq)
        {
            for (float f : { 100.0f, 1000.0f, 10000.0f })
            {
                g.setColour(line);
                g.drawVerticalLine((int) freqToX(f), r.getY(), r.getBottom());
                note(g, f < 500 ? "100 Hz" : f < 5000 ? "1 kHz" : "10 kHz", freqToX(f) + 3, r.getBottom() - 11);
            }
            for (float db : { 12.0f, 0.0f, -12.0f })
            {
                g.setColour(line);
                g.drawHorizontalLine((int) dbToY(db), r.getX(), r.getRight());
                note(g, juce::String((int) db) + " dB", r.getX(), dbToY(db) - 11);
            }
            paintSpectrum(g);
            const bool active = kind == Eq || v[FiltType] > 0.5f;
            const auto h = active ? response() : std::vector<std::complex<float>>();
            for (float x = 8; x <= getWidth() - 8.0f; x += 2)
            {
                const int bin = juce::jlimit(1, 2047, juce::roundToInt(xToFreq(x) * 4096 / 44100.0f));
                add(x, dbToY(active ? juce::Decibels::gainToDecibels(std::abs(h[(size_t) bin])) : 0.0f));
            }
            stroke(g, path, kind == Eq ? dbToY(0) : r.getBottom());
            if (kind != Eq) return;
            g.setFont(font(11.0f, true));
            for (int b = 0; b < 6; ++b)
            {
                const auto dot = juce::Rectangle<float>(18, 18).withCentre(node(b));
                g.setColour(b == band ? text : std::abs(v[EqGain + b].load()) > 0.05f ? colour : lift(line, 0.5f));
                g.fillEllipse(dot);
                g.setColour(bg);
                g.drawText(juce::String(b + 1), dot, juce::Justification::centred);
            }
            g.setColour(dim);
            g.drawText(band < 0 ? juce::String("Arrastra los puntos  |  rueda: ancho (2 a 5)  |  doble clic: reiniciar")
                                : juce::String(juce::roundToInt(v[EqFreq + band].load())) + " Hz   "
                                      + juce::String(v[EqGain + band].load(), 1) + " dB",
                       getLocalBounds().reduced(8, 4), juce::Justification::topRight);
        }
        else if (kind == Distortion)
        {
            const int type = juce::roundToInt(v[DistType].load());
            const float drive = type == 0 ? 1.0f : juce::Decibels::decibelsToGain(v[Drive].load());
            const auto shape = [type](float x)
            { return type == 1 ? std::tanh(x) : type == 2 ? juce::jlimit(-1.0f, 1.0f, x) : type == 3 ? std::sin(x) : x; };
            // una onda antes (gris) y despues, a todo el ancho
            const float split = r.getX() - 8, mid = r.getCentreY(), h = r.getHeight() * 0.46f;
            g.setColour(line);
            g.drawHorizontalLine((int) mid, r.getX(), r.getRight());
            juce::Path clean;
            const bool playing = sounding() && inputPeak > 0.002f;
            int trigger = 0;
            for (int i = 1; i < window - 600; ++i)
                if (liveIn[i - 1] <= 0 && liveIn[i] > 0) { trigger = i; break; }
            for (int i = 0; playing && i <= 300; ++i)
            {
                const float x = split + 8 + (r.getRight() - split - 8) * i / 300.0f;
                const float in = liveIn[trigger + i * 2] / inputPeak * 0.9f, out = liveOut[trigger + i * 2] / inputPeak * 0.9f;
                if (i == 0) clean.startNewSubPath(x, mid - in * h); else clean.lineTo(x, mid - in * h);
                add(x, mid - out * h);
            }
            for (int i = 0; ! playing && i <= 300; ++i)
            {
                const float x = split + 8 + (r.getRight() - split - 8) * i / 300.0f, in = std::sin(i / 300.0f * 4 * pi) * 0.9f;
                if (i == 0) clean.startNewSubPath(x, mid - in * h); else clean.lineTo(x, mid - in * h);
                add(x, mid - shape(in * drive) * h);
            }
            g.setColour(dim.withAlpha(0.7f));
            g.strokePath(clean, juce::PathStrokeType(1.0f));
            stroke(g, path, mid);
            note(g, "onda", r.getX(), r.getY());
        }
        else if (kind == Comp)
        {
            const float thr = v[Thresh], side = r.getWidth() - 40;
            const auto px = [&](float db) { return r.getX() + (db + 48) / 48 * side; };
            const auto py = [&](float db) { return r.getBottom() - (db + 48) / 60 * r.getHeight(); };
            g.setColour(line);
            for (float db : { -36.0f, -24.0f, -12.0f })
            {
                g.drawVerticalLine((int) px(db), r.getY(), r.getBottom());
                g.drawHorizontalLine((int) py(db), r.getX(), r.getX() + side);
            }
            g.drawLine(px(-48), py(-48), px(0), py(0), 1.0f);
            for (int i = 0; i <= 120; ++i)
            {
                const float in = -48 + 0.4f * i, over = juce::jmax(0.0f, in - thr);
                add(px(in), py(in - over * (1 - 1 / v[Ratio].load())));
            }
            stroke(g, path, r.getBottom());
            const float dashes[2] = { 4.0f, 4.0f };
            g.setColour(text.withAlpha(0.7f));
            g.drawDashedLine({ px(thr), r.getY(), px(thr), r.getBottom() }, dashes, 2);
            note(g, "umbral " + juce::String(thr, 1) + " dB", juce::jmin(px(thr) + 4, r.getX() + side - 90), r.getY());
            const float inputDb = juce::Decibels::gainToDecibels(inputPeak);
            if (inputDb > -48)   // punto que sigue el nivel de la senal
            {
                const float in = juce::jmin(0.0f, inputDb), over = juce::jmax(0.0f, in - thr);
                g.setColour(text);
                g.fillEllipse(juce::Rectangle<float>(10, 10).withCentre({ px(in), juce::jmax(r.getY(), py(in - over * (1 - 1 / v[Ratio].load()))) }));
                g.setColour(colour.withAlpha(0.5f));
                g.drawVerticalLine((int) px(in), r.getY(), r.getBottom());
            }
            const float reduction = juce::jlimit(0.0f, 1.0f, reductionDb / 24.0f);
            const juce::Rectangle<float> meter(r.getRight() - 22, r.getY() + 14, 12, r.getHeight() - 14);
            g.setColour(line);
            g.fillRoundedRectangle(meter, 3.0f);
            g.setColour(juce::Colour(0xffff6f61));
            g.fillRoundedRectangle(meter.withHeight(meter.getHeight() * reduction), 3.0f);
            note(g, "red.", r.getRight() - 26, r.getY(), 30);
        }
        else if (kind == Transient)   // onda centrada: original (blanco) y procesada (color)
        {
            const float mid = r.getCentreY(), half = r.getHeight() * 0.45f;
            // el golpe empieza en el centro y se desarrolla hacia la derecha
            std::vector<float> before, after;
            const auto* sample = current();
            int first = 0, len = 0;   // tramo audible de la muestra, sin silencios
            if (sample != nullptr)
            {
                const auto& data = sample->data;
                const int total = data.getNumSamples();
                const float floor = data.getMagnitude(0, 0, total) * 0.02f;
                while (first < total - 1 && std::abs(data.getSample(0, first)) <= floor) ++first;
                int last = total - 1;
                while (last > first && std::abs(data.getSample(0, last)) <= floor) --last;
                len = juce::jmin(juce::jmax(64, last - first + 1), total - first, (int) (sample->rate * 2));
            }
            if (sounding())   // en vivo: desde el ultimo golpe
            {
                int onset = history - 1;
                while (onset > 0 && ! (pastIn[onset] > 0.002f && pastIn[onset] > pastIn[onset - 1] * 2.0f + 0.002f)) --onset;
                const int span = juce::jlimit(30, (int) history, len > 0 ? len / 256 + 1 : (int) history);
                for (int i = 0; i < span; ++i)
                {
                    before.push_back(onset + i < history ? pastIn[onset + i] : 0.0f);
                    after.push_back(onset + i < history ? pastOut[onset + i] : 0.0f);
                }
            }
            else if (sample != nullptr && len > 0)
            {
                const auto& data = sample->data;
                juce::AudioBuffer<float> wet(2, len);
                for (int c = 0; c < 2; ++c) wet.copyFrom(c, 0, data, juce::jmin(c, data.getNumChannels() - 1), first, len);
                Pad probe;
                for (int k : { (int) TransAtk, (int) TransSus, FxOn + 1, FxGain + 1 }) probe.v[k] = v[k].load();
                PadFx fx;
                fx.process(probe, wet.getArrayOfWritePointers(), len, sample->rate);
                for (int i = 0; i < history; ++i)
                {
                    const int a = (int) ((juce::int64) i * (len - 1) / history), n = juce::jmin(len - a, juce::jmax(1, len / history));
                    before.push_back(data.getMagnitude(0, first + a, n));
                    after.push_back(wet.getMagnitude(0, a, n));
                }
            }
            else { note(g, "Carga una muestra", r.getX(), r.getY()); return; }

            float top = 0.05f;
            const int count = (int) before.size();
            for (int i = 0; i < count; ++i) top = juce::jmax(top, before[(size_t) i], after[(size_t) i]);
            // media onda desde la base, a todo el ancho
            const float onset = r.getX(), step = (r.getRight() - onset) / (float) juce::jmax(1, count - 1);
            const auto heightOf = [&](float level) { return r.getBottom() - level / top * r.getHeight() * 0.9f; };
            juce::Path dry;
            dry.startNewSubPath(onset, r.getBottom());
            add(onset, r.getBottom());
            for (int i = 0; i < count; ++i)
            {
                dry.lineTo(onset + step * i, heightOf(before[(size_t) i]));
                add(onset + step * i, heightOf(after[(size_t) i]));
            }
            stroke(g, path, r.getBottom());
            g.setColour(text.withAlpha(0.6f));
            g.strokePath(dry, juce::PathStrokeType(1.0f));
            note(g, "linea blanca: original", r.getRight() - 112, r.getY(), 112);
        }
        else   // forma: attack y decay
        {
            const float attack = 0.01f + v[Attack].load() / 2 * 0.4f, decay = v[Decay].load();
            const float top = r.getY() + r.getHeight() * 0.1f, length = 0.05f + std::sqrt(juce::jmin(decay, 8.0f) / 8.0f) * 0.8f;
            add(r.getX(), r.getBottom());
            add(r.getX() + attack * r.getWidth(), top);
            if (decay > 7.999f)
                add(r.getRight(), top);
            else
                for (int i = 1; i <= 60; ++i)
                {
                    const float t = i / 60.0f;
                    add(r.getX() + (attack + t * juce::jmin(length, 1.0f - attack)) * r.getWidth(),
                        r.getBottom() - (r.getBottom() - top) * std::pow(0.001f, t * 0.6f) * (1 - t * 0.5f) * (i == 60 ? 0.0f : 1.0f));
                }
            stroke(g, path, r.getBottom());
        }
    }
};
}

namespace ui
{
struct Swatch : public juce::Button
{
    Swatch(juce::uint32 c, bool plus = false) : juce::Button({}), argb(c), add(plus) {}
    juce::uint32 argb;   // 0: sin color
    bool add;
    std::function<void()> onRight;
    void mouseDown(const juce::MouseEvent& e) override
    {
        if (e.mods.isPopupMenu()) { if (onRight) onRight(); return; }
        juce::Button::mouseDown(e);
    }
    void paintButton(juce::Graphics& g, bool over, bool) override
    {
        const auto r = getLocalBounds().toFloat().reduced(3.0f);
        g.setColour(argb != 0 ? juce::Colour(argb) : well);
        g.fillEllipse(r);
        g.setColour(over ? ui::text : line);
        g.drawEllipse(r, 1.5f);
        const auto c = r.getCentre();
        const float u = r.getWidth() * 0.25f;
        g.setColour(ui::text);
        if (add) { g.drawLine(c.x - u, c.y, c.x + u, c.y, 2.0f); g.drawLine(c.x, c.y - u, c.x, c.y + u, 2.0f); }
        else if (argb == 0) g.drawLine(c.x - u, c.y + u, c.x + u, c.y - u, 2.0f);
    }
};

struct ColourPicker : public juce::Component, private juce::ChangeListener
{
    ColourPicker(juce::Colour initial, std::function<void(juce::Colour)> f) : apply(std::move(f))
    {
        selector.setCurrentColour(initial, juce::dontSendNotification);
        selector.addChangeListener(this);
        addAndMakeVisible(selector);
        keep.setToggleState(kept(), juce::dontSendNotification);
        keep.setWantsKeyboardFocus(false);
        keep.setTooltip("Marcado: la ventana no se cierra al elegir un color");
        keep.onClick = [this] { lib::writeLines("mantener.txt", juce::StringArray(keep.getToggleState() ? "1" : "0")); };
        addAndMakeVisible(keep);
        build();
    }
    ~ColourPicker() override { selector.removeChangeListener(this); }
    void changeListenerCallback(juce::ChangeBroadcaster*) override { apply(selector.getCurrentColour().withAlpha(1.0f)); }
    void build()
    {
        swatches.clear();
        for (int i = 0; i < 9; ++i) push(lib::padColours[i], juce::String(i + 1));
        push(0, "Sin color (0)");
        for (auto c : lib::customColours())
        {
            auto* s = push(c, "Clic derecho: eliminar");
            s->onRight = [this, c] { removeColour(c); };
        }
        auto* plus = swatches.add(new Swatch(0, true));
        plus->setTooltip("Agregar el color actual");
        plus->onClick = [this] { addColour(); };
        addAndMakeVisible(plus);
        const int rows = (swatches.size() + perRow - 1) / perRow;
        keep.setBounds(width - 100, 2, 98, 24);
        selector.setBounds(0, head, width, 260);
        for (int i = 0; i < swatches.size(); ++i)
        {
            swatches[i]->setWantsKeyboardFocus(false);
            swatches[i]->setBounds(4 + (i % perRow) * 32, head + 264 + (i / perRow) * 32, 32, 32);
        }
        setSize(width, head + 268 + rows * 32);
    }
    Swatch* push(juce::uint32 c, const juce::String& tip)
    {
        auto* s = swatches.add(new Swatch(c));
        s->setTooltip(tip);
        s->onClick = [this, c]
        {
            if (c != 0) selector.setCurrentColour(juce::Colour(c), juce::dontSendNotification);
            apply(juce::Colour(c));
            if (! kept() && done) done();
        };
        addAndMakeVisible(s);
        return s;
    }
    void addColour()
    {
        auto list = lib::customColours();
        list.addIfNotAlreadyThere(selector.getCurrentColour().withAlpha(1.0f).getARGB());
        lib::saveCustomColours(list);
        rebuild();
    }
    void removeColour(juce::uint32 c)
    {
        auto list = lib::customColours();
        list.removeFirstMatchingValue(c);
        lib::saveCustomColours(list);
        rebuild();
    }
    void rebuild()   // despues del clic, para no borrar el boton que se esta usando
    {
        const juce::Component::SafePointer<ColourPicker> safe(this);
        juce::MessageManager::callAsync([safe] { if (safe != nullptr) safe->build(); });
    }
    static bool kept() { const auto l = lib::readLines("mantener.txt"); return ! l.isEmpty() && l[0] == "1"; }
    void paint(juce::Graphics& g) override
    {
        g.setColour(ui::text);
        g.setFont(font(14.0f, true));
        g.drawText("Color", 8, 2, 100, 24, juce::Justification::centredLeft);
    }
    static constexpr int width = 264, perRow = 8, head = 28;
    std::function<void()> done;
    juce::ToggleButton keep { "Mantener" };
    std::function<void(juce::Colour)> apply;
    juce::ColourSelector selector { juce::ColourSelector::showColourspace | juce::ColourSelector::showSliders };
    juce::OwnedArray<Swatch> swatches;
};

// Un preset reciente: clic en el nombre lo carga, la X lo quita de la lista
struct RecentRow : public juce::PopupMenu::CustomComponent
{
    RecentRow(juce::String n, std::function<void()> l, std::function<void()> r)
        : juce::PopupMenu::CustomComponent(false), name(std::move(n)), load(std::move(l)), remove(std::move(r)) {}
    void getIdealSize(int& w, int& h) override
    {
        w = juce::jlimit(160, 320, juce::GlyphArrangement::getStringWidthInt(font(15.0f), name) + 60);
        h = 26;
    }
    void paint(juce::Graphics& g) override
    {
        if (isItemHighlighted()) { g.setColour(ui::line); g.fillRect(getLocalBounds()); }
        g.setColour(ui::text);
        g.setFont(font(15.0f));
        g.drawText(name, 12, 0, getWidth() - 44, getHeight(), juce::Justification::centredLeft);
        const float cx = (float) getWidth() - 16.0f, cy = (float) getHeight() * 0.5f;
        g.setColour(ui::dim);
        g.drawLine(cx - 4, cy - 4, cx + 4, cy + 4, 1.6f);
        g.drawLine(cx - 4, cy + 4, cx + 4, cy - 4, 1.6f);
    }
    void mouseUp(const juce::MouseEvent& e) override
    {
        const auto action = e.x > getWidth() - 30 ? remove : load;
        triggerMenuItem();
        action();
    }
    juce::String name;
    std::function<void()> load, remove;
};

// Fila de skins dentro del menu de ajustes: un circulo por skin
struct SkinRow : public juce::PopupMenu::CustomComponent
{
    explicit SkinRow(std::function<void(int)> f) : juce::PopupMenu::CustomComponent(false), pick(std::move(f)) {}
    void getIdealSize(int& w, int& h) override { w = 16 + numSkins * 34; h = 66; }
    static juce::uint32 face(int i)
    {
        static const juce::uint32 c[numSkins] = { 0xff121212, 0xff2b376b, 0xffd9b45b, 0xffe3e4e8, 0xff565b64, 0xff146783, 0xff66862d };
        return c[i];
    }
    juce::Rectangle<float> circle(int i) const { return { 10.0f + (float) i * 34.0f, 28.0f, 30.0f, 30.0f }; }
    void paint(juce::Graphics& g) override
    {
        g.setFont(font(13.0f));
        g.setColour(dim);
        g.drawText("Skin - " + juce::String(skins[skin].name), 12, 4, getWidth() - 20, 20, juce::Justification::centredLeft);
        for (int i = 0; i < numSkins; ++i)
        {
            const juce::Colour c(face(i));
            const auto r = circle(i);
            g.setColour(c);
            g.fillEllipse(r);
            g.setColour(i == skin ? text : dim.withAlpha(0.6f));
            g.drawEllipse(r, i == skin ? 2.5f : 1.5f);
            if (i == skin)
            {
                const auto m = r.getCentre();
                juce::Path tick;
                tick.startNewSubPath(m.x - 6, m.y); tick.lineTo(m.x - 2, m.y + 5); tick.lineTo(m.x + 7, m.y - 5);
                g.setColour(c.contrasting(1.0f));
                g.strokePath(tick, juce::PathStrokeType(2.4f));
            }
        }
    }
    void mouseUp(const juce::MouseEvent& e) override
    {
        for (int i = 0; i < numSkins; ++i)
            if (circle(i).contains(e.position)) { pick(i); triggerMenuItem(); return; }
    }
    std::function<void(int)> pick;
};
}

struct ShortcutPanel : public juce::Component
{
    struct Group { const char* title; std::vector<int> ids; };
    static std::vector<Group> groups()
    {
        const auto run = [](int first, int count) { std::vector<int> v; for (int k = 0; k < count; ++k) v.push_back(first + k); return v; };
        auto colours = run(lib::actColor1, 10);
        colours.insert(colours.begin(), lib::actColour);
        auto samples = run(lib::actLayer1, 9);
        for (int k : run(lib::actLayer10, 7)) samples.push_back(k);
        return {
            { "Programa", { lib::actSave, lib::actLoad, lib::actCollect, lib::actUndo, lib::actRedo } },
            { "Ventana y bancos", { lib::actBankA, lib::actBankB, lib::actBankC, lib::actBankD, lib::actDual, lib::actCompact } },
            { "Pads", { lib::actPlay, lib::actPrevPad, lib::actNextPad, lib::actName, lib::actRename, lib::actLearn, lib::actClear } },
            { "Color", colours },
            { "Choke", run(lib::actChoke0, 12) },
            { "Forma, Efectos y Humanizar", { lib::actForma, lib::actEfectos, lib::actHumanizar, lib::actOnForma, lib::actOnFx,
                                              lib::actOnHum, lib::actReverse, lib::actGate, lib::actCurve } },
            { "Muestra elegida", { lib::actMono, lib::actInvert, lib::actSplit, lib::actAdd, lib::actRemove } },
            { "Tocar pads", run(lib::actPad1, 16) },
            { "Tocar muestras", samples } };
    }
    static juce::String pretty(const juce::KeyPress& k)
    {
        return k.getTextDescription().replace("ctrl + ", "Ctrl+").replace("command + ", "Cmd+").replace("shift + ", "Shift+")
                .replace("alt + ", "Alt+").replace("spacebar", "Espacio").replace("delete", "Supr");
    }
    ShortcutPanel(lib::Shortcuts& s, std::function<void()> close) : shortcuts(s), onClose(close)
    {
        restore.onClick = [this] { shortcuts.reset(); shortcuts.save(); listening = -1; refresh(); };
        done.onClick = close;
        for (auto* b : { &restore, &done }) { b->setWantsKeyboardFocus(false); addAndMakeVisible(b); }
        for (int i = 0; i < lib::numActions; ++i)
        {
            auto* name = names.add(new juce::Label({}, juce::String::fromUTF8(lib::actions[i].label)));
            name->setColour(juce::Label::textColourId, ui::text);
            auto* key = keys.add(new juce::TextButton());
            key->onClick = [this, i] { listening = listening == i ? -1 : i; refresh(); };
            auto* clear = clears.add(new juce::TextButton(juce::String::fromUTF8("\xc3\x97")));
            clear->setTooltip("Quitar atajo");
            clear->setColour(juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
            clear->setColour(juce::ComboBox::outlineColourId, juce::Colours::transparentBlack);
            clear->onClick = [this, i] { shortcuts.keys[i] = {}; shortcuts.save(); listening = -1; refresh(); };
            for (juce::Component* c : { (juce::Component*) name, (juce::Component*) key, (juce::Component*) clear })
            {
                c->setWantsKeyboardFocus(false);
                list.addAndMakeVisible(c);
            }
        }
        for (const auto& group : groups())
        {
            auto* title = titles.add(new juce::Label({}, group.title));
            title->setFont(ui::font(14.0f, true));
            title->setColour(juce::Label::textColourId, ui::accent);
            list.addAndMakeVisible(title);
        }
        view.setViewedComponent(&list, false);
        view.setScrollBarsShown(true, false);
        addAndMakeVisible(view);
        setWantsKeyboardFocus(true);
        refresh();
    }
    bool handle(const juce::KeyPress& k)
    {
        const bool escape = k.getKeyCode() == juce::KeyPress::escapeKey;
        if (listening >= 0)
        {
            if (! escape) shortcuts.assign(listening, k);
            listening = -1;
            refresh();
        }
        else if (escape) onClose();
        return true;
    }
    bool keyPressed(const juce::KeyPress& k) override { return handle(k); }
    void refresh()
    {
        for (int i = 0; i < lib::numActions; ++i)
        {
            const bool set = shortcuts.keys[i].isValid();
            keys[i]->setButtonText(i == listening ? juce::String("Pulsa...") : set ? pretty(shortcuts.keys[i]) : juce::String("Sin tecla  +"));
            keys[i]->setColour(juce::TextButton::textColourOffId, set ? ui::text : ui::dim);
            keys[i]->setToggleState(i == listening, juce::dontSendNotification);
            clears[i]->setVisible(set && i != listening);
        }
    }
    juce::Rectangle<int> box() const { return getLocalBounds().withSizeKeepingCentre(juce::jmin(460, getWidth() - 16), juce::jmin(700, getHeight() - 24)); }
    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colours::black.withAlpha(0.65f));
        g.setColour(ui::card);
        g.fillRoundedRectangle(box().toFloat(), 10.0f);
        g.setColour(ui::accent);
        g.drawRoundedRectangle(box().toFloat(), 10.0f, 1.5f);
        g.setColour(ui::text);
        g.setFont(ui::font(18.0f, true));
        g.drawText("Atajos", box().reduced(18, 0).removeFromTop(44), juce::Justification::centredLeft);
        g.setFont(ui::font(12.0f));
        g.setColour(ui::dim);
        g.drawText("Clic y pulsa las teclas. Esc cancela.", box().reduced(18, 0).removeFromTop(44), juce::Justification::centredRight);
    }
    void resized() override
    {
        auto r = box().reduced(14);
        r.removeFromTop(34);
        auto bottom = r.removeFromBottom(32);
        restore.setBounds(bottom.removeFromLeft((bottom.getWidth() - 12) / 2));
        done.setBounds(bottom.withTrimmedLeft(12));
        r.removeFromBottom(10);
        view.setBounds(r);
        const int w = r.getWidth() - view.getScrollBarThickness() - 4;
        int y = 0, index = 0;
        for (const auto& group : groups())
        {
            titles[index++]->setBounds(0, y, w, 28);
            y += 30;
            for (int i : group.ids)
            {
                names[i]->setBounds(0, y, w - 122, 22);
                keys[i]->setBounds(w - 118, y, 118, 22);
                clears[i]->setBounds(w - 24, y + 1, 22, 20);
                y += 26;
            }
            y += 6;
        }
        list.setSize(w, y);
    }
    lib::Shortcuts& shortcuts;
    std::function<void()> onClose;
    int listening = -1;
    juce::Component list;
    juce::Viewport view;
    juce::OwnedArray<juce::Label> names, titles;
    juce::OwnedArray<juce::TextButton> keys, clears;
    juce::TextButton restore { "Atajos de fabrica" }, done { "Cerrar" };
};

class Editor : public juce::AudioProcessorEditor,
               public juce::FileDragAndDropTarget,
               private juce::ChangeListener,
               private juce::Timer
{
public:
    explicit Editor(Processor& p) : AudioProcessorEditor(p), proc(p), wave(p, selected, layer), graph(p, selected, layer)
    {
        setLookAndFeel(&look);
        for (int i = 0; i < 4; ++i)
        {
            banks[i].setButtonText(juce::String::charToString((juce::juce_wchar) ('A' + i)));
            banks[i].onClick = [this, i]
            {
                bank = i;
                // con Ctrl solo se cambia la vista, sin perder los pads seleccionados
                if (juce::ModifierKeys::currentModifiers.isCommandDown() || juce::ModifierKeys::currentModifiers.isShiftDown()) refresh();
                else select(i * padsPerBank + selected % padsPerBank);
            };
            addAndMakeVisible(banks[i]);
        }
        for (int i = 0; i < numCells; ++i)
        {
            grid[i].onModifier = [this, i](bool ctrl, bool shift)
            {
                if (shift) selectRange(padOf(i), ctrl); else toggleSelection(padOf(i));
            };
            grid[i].onSweep = [this](juce::Point<int> screen)
            {
                const auto pos = getLocalPoint(nullptr, screen);
                const int over = padAt(pos.x, pos.y);
                if (over >= 0) addToSelection(padOf(over));
            };
            grid[i].onHit = [this, i](float hitVelocity)
            {
                select(padOf(i));
                proc.uiVelocity = hitVelocity;
                proc.uiTriggers.fetch_or(juce::uint64(1) << selected);
            };
            grid[i].onMenu = [this, i]
            {
                if ((multi & bit(padOf(i))) == 0) select(padOf(i));
                juce::PopupMenu m;
                const juce::Component::SafePointer<Editor> safe(this);
                m.addItem("Nombre", [safe]
                {
                    juce::MessageManager::callAsync([safe] { if (safe != nullptr) safe->padName.showEditor(); });
                });
                m.addItem("Color", [safe]
                {
                    juce::MessageManager::callAsync([safe] { if (safe != nullptr) safe->openPicker(); });
                });
                m.addSubMenu("Nota Midi", noteMenu());
                m.addItem("Agregar Muestra", [this] { browse(); });
                m.addItem("Vaciar Pad", [this] { clearTargets(); });
                m.addSeparator();
                m.addItem("Copiar todos los ajustes", [this] { copyAll(); });
                m.addItem("Copiar solo los efectos", [this] { copyEffects(); });
                addPaste(m);
                m.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(grid[i]));
            };
            grid[i].onPress = [this] { exporting = false; dragSource = -1; };
            grid[i].onDrag = [this, i](juce::Point<int> screen, bool dropped) { dragPad(i, screen, dropped); };
            addChildComponent(grid[i]);
        }

        // ids: 0 Volume, 1 Pan, 2 Pitch, 3 Choke
        for (int id : { (int) Volume, (int) Pan, (int) Pitch, (int) Choke }) addKnob(quick, id);
        for (int id : { (int) Attack, (int) Decay }) addKnob(pages[0], id);
        for (int id : { (int) HumVel, (int) HumPitch, (int) HumTime, (int) HumPan, (int) HumStart }) addKnob(pages[1], id);
        for (int id : { (int) DistType, (int) Drive }) addKnob(effects[3], id);
        for (int id : { (int) FiltType, (int) Cutoff, (int) Reso, (int) Slope }) addKnob(effects[2], id);
        for (int id : { (int) TransAtk, (int) TransSus }) addKnob(effects[1], id);
        for (int id : { (int) Thresh, (int) Ratio, (int) CompAtk, (int) CompRel }) addKnob(effects[4], id);

        for (int i = 1; i < 5; ++i) addKnob(effects[i], FxGain + i);   // el EQ no lleva Gain

        const char* tabNames[3] = { "Forma", "Efectos", "Humanizar" };
        for (int i = 0; i < 3; ++i)
        {
            tabs[i].setButtonText(tabNames[i]);
            tabs[i].onClick = [this, i]
            {
                if (tab == i && ! rightPress && ! modPress) toggle(tabSwitch(i));   // segundo clic: bypass
                else showTab(i);
            };
            addAndMakeVisible(tabs[i]);
        }
        const char* fxNames[5] = { "EQ", "Transient", "Filter", "Distortion", "Compressor" };
        for (int i = 0; i < 5; ++i)
        {
            fxTabs[i].setButtonText(fxNames[i]);
            fxTabs[i].onClick = [this, i]
            {
                if (rightPress) { effect = i; refresh(); }          // clic derecho: solo menu
                else if (modPress) return;                          // Ctrl/Shift: ya atendido
                else if ((fxMulti & (1u << i)) != 0) toggleEffects();
                else if (effect == i) { fxMulti = 0; toggle(FxOn + i); }   // segundo clic: activa o desactiva
                else { effect = i; fxMulti = 0; refresh(); }
            };
            addChildComponent(fxTabs[i]);
        }
        graph.onMenu = [this]
        {
            if (tab == 1) settingsMenu(&graph, fxTabs[effect].getButtonText(), effectIds(effect));
            else if (tab == 0) settingsMenu(&graph, "Forma", pageIds(0), true);
        };

        colourButton.onClick = [this] { openPicker(); };
        noteButton.onClick = [this] { noteMenu().showMenuAsync(juce::PopupMenu::Options().withTargetComponent(noteButton)); };
        output.onClick = [this]
        {
            juce::PopupMenu m;
            const int active = juce::roundToInt(proc.pads[selected].v[Out].load());
            for (int i = 0; i < Processor::numOutputs; ++i)
                m.addItem("Stereo " + juce::String(i + 1), true, i == active, [this, i]
                {
                    proc.commit();
                    const auto mask = targets();
                    for (int k = 0; k < numPads; ++k) if ((mask & bit(k)) != 0) proc.pads[k].v[Out] = (float) i;
                    sync();
                    proc.commit();
                    refresh();
                });
            m.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(output));
        };
        padName.onEditorShow = [this] { if (auto* editor = padName.getCurrentTextEditor()) editor->addKeyListener(&nameNav); };
        nameNav.on = pickerNav.on = [this](const juce::KeyPress& k) { return navKey(k); };
        presetLabel.setEditable(false, true, false);
        presetLabel.setFont(ui::font(15.0f, true));
        presetLabel.setJustificationType(juce::Justification::centred);
        presetLabel.setMinimumHorizontalScale(1.0f);
        presetLabel.setTooltip("Doble clic: cambiar el nombre. Clic derecho: abrir ubicacion");
        presetLabel.onEditorShow = [this]
        {
            if (auto* editor = presetLabel.getCurrentTextEditor()) { editor->setText(proc.presetName, false); editor->selectAll(); }
        };
        presetLabel.onTextChange = [this] { renameCurrent(presetLabel.getText()); };
        padName.setEditable(true, true);
        padName.setFont(ui::font(15.0f, true));
        padName.setJustificationType(juce::Justification::centred);
        padName.setColour(juce::Label::backgroundColourId, ui::well);
        padName.setColour(juce::Label::textColourId, ui::text);
        padName.setColour(juce::Label::textWhenEditingColourId, ui::text);
        padName.setTooltip("Clic para renombrar el pad");
        padName.onTextChange = [this]
        {
            const auto mask = targets();
            for (int k = 0; k < numPads; ++k) if ((mask & bit(k)) != 0) proc.pads[k].name = padName.getText().trim();
            refresh();
        };
        savePresetButton.onClick = [this] { savePresetAs(); };
        loadPresetButton.onClick = [this] { loadMenu().showMenuAsync(juce::PopupMenu::Options().withTargetComponent(loadPresetButton).withDeletionCheck(*this)); };
        shortcuts.load();
        learn.onClick = [this] { proc.learnMask = targets(); proc.learnPad = proc.learnPad < 0 ? selected : -1; refresh(); };
        mono.onClick = [this] { if (hasLayer()) { const bool on = ! proc.pads[selected].layers[layer].mono.load(); forLayers([on](Layer& l) { l.mono = on; }); refresh(); } };
        invert.onClick = [this] { if (hasLayer()) { const bool on = ! proc.pads[selected].layers[layer].invert.load(); forLayers([on](Layer& l) { l.invert = on; }); refresh(); } };
        flat.onClick = [this]
        {
            proc.setEnvelope(selected, Envelope());
            proc.pads[selected].v[Start] = 0.0f;
            proc.pads[selected].v[End] = 1.0f;
            refresh();
        };
        graph.onEdit = [this] { refresh(); };
        split.onClick = [this] { proc.splitVelocity(selected); };
        velocity.setSliderStyle(juce::Slider::TwoValueHorizontal);
        velocity.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
        velocity.setRange(1, 127, 1);
        velocity.onValueChange = [this]
        {
            if (! hasLayer()) return;
            const int lo = (int) velocity.getMinValue(), hi = (int) velocity.getMaxValue();
            forLayers([lo, hi](Layer& l) { l.velLo = lo; l.velHi = hi; });
            repaint();
        };
        gate.onClick = [this] { toggle(Gate); };
        reverse.onClick = [this] { toggle(Reverse); };
        mode.addItemList({ "All Tight", "Round Robin", "Random" }, 1);
        mode.onChange = [this] { proc.pads[selected].v[Mode] = (float) mode.getSelectedItemIndex(); };
        for (int i = 0; i < maxLayers; ++i)
        {
            chips[i].setButtonText(juce::String(i + 1));
            chips[i].onClick = [this, i]
            {
                if (rightPress || modPress) return;                 // clic derecho o Ctrl/Shift: ya atendido
                if ((crossed & (1u << i)) != 0) { const auto doomed = crossed; crossed = 0; removeLayers(doomed); }
                else if ((layerMulti & (1u << i)) != 0 && (layerMulti & (layerMulti - 1)) != 0)
                {
                    layer = i;                                      // sigue la seleccion: suenan juntas
                    proc.preview(selected, layerMulti, true);
                }
                else { layer = i; layerMulti = 0; proc.preview(selected, 1u << i, true); }
                refresh();
            };
            chips[i].setTriggeredOnMouseDown(false);
            addChildComponent(chips[i]);
        }
        add.onClick = [this] { browse(); };
        layerVol.setDoubleClickReturnValue(true, 0.0, juce::ModifierKeys::commandModifier);   // doble clic o Ctrl+clic
        layerPan.setDoubleClickReturnValue(true, 0.0, juce::ModifierKeys::commandModifier);
        layerPitch.setDoubleClickReturnValue(true, 0.0, juce::ModifierKeys::commandModifier);
        layerVol.coarse = 1.0;
        layerPitch.coarse = 1.0;
        layerPan.coarse = 0.1;
        master.setDoubleClickReturnValue(true, 0.0, juce::ModifierKeys::commandModifier);
        master.coarse = 1.0;
        master.setSliderSnapsToMousePosition(false);
        master.setVelocityModeParameters(1.0, 1, 0.0, false);
        velocity.addMouseListener(this, false);
        remove.onClick = [this] { removeLayers(layerMask()); };
        for (auto* c : std::initializer_list<juce::Component*> { &wave, &graph, &gate, &reverse, &mode, &add, &remove,
                                                                &layerVol, &layerPan, &layerPitch, &master, &presetLabel,
                                                                &colourButton, &noteButton, &output, &learn, &padName, &savePresetButton, &loadPresetButton, &mono, &invert, &flat, &velocity, &split })
            addAndMakeVisible(c);
        wave.onEdit = [this] { mirror(); wave.repaint(); graph.repaint(); };

        master.setSliderStyle(juce::Slider::LinearHorizontal);
        master.rightText = true;
        master.setTextBoxStyle(juce::Slider::TextBoxRight, false, 52, 22);
        for (auto* s : { &layerVol, &layerPan, &layerPitch })
        {
            s->setSliderStyle(juce::Slider::LinearHorizontal);
            s->setTextBoxStyle(juce::Slider::TextBoxRight, false, 36, 22);
            s->setSliderSnapsToMousePosition(false);   // arrastre relativo: preciso aunque la linea sea corta
            s->setVelocityModeParameters(1.0, 1, 0.0, false);   // Ctrl queda para restablecer
        }
        layerPan.setRange(-1, 1, 0.01);
        layerPan.textFromValueFunction = [](double v) { return ui::panText(v); };
        layerPan.valueFromTextFunction = [](const juce::String& t) { return ui::panValue(t); };
        layerPan.onValueChange = [this]
        {
            if (! hasLayer()) return;
            const float delta = (float) layerPan.getValue() - proc.pads[selected].layers[layer].pan.load();
            forLayers([delta](Layer& l) { l.pan = juce::jlimit(-1.0f, 1.0f, l.pan.load() + delta); });
        };
        layerVol.setRange(-48, 12, 0.1);
        layerVol.setNumDecimalPlacesToDisplay(1);
        layerVol.onValueChange = [this]
        {
            if (! hasLayer()) return;
            const float delta = (float) layerVol.getValue() - proc.pads[selected].layers[layer].vol.load();
            forLayers([delta](Layer& l) { l.vol = juce::jlimit(-48.0f, 12.0f, l.vol.load() + delta); });
        };
        layerPitch.setRange(-24, 24, 0.1);
        layerPitch.setNumDecimalPlacesToDisplay(1);
        layerPitch.onValueChange = [this]
        {
            if (! hasLayer()) return;
            const float delta = (float) layerPitch.getValue() - proc.pads[selected].layers[layer].pitch.load();
            forLayers([delta](Layer& l) { l.pitch = juce::jlimit(-24.0f, 24.0f, l.pitch.load() + delta); });
        };
        master.setRange(-48, 12, 0.1);
        master.setNumDecimalPlacesToDisplay(1);
        master.onValueChange = [this] { proc.master = (float) master.getValue(); };

        proc.changed.addChangeListener(this);
        setWantsKeyboardFocus(true);
        addMouseListener(this, true);
        proc.commit();
        const auto prefs = juce::StringArray::fromTokens(ui::prefsFile().loadFileAsString(), false);
        dual = prefs.size() > 1 && prefs[1].getIntValue() != 0;
        compact = prefs.size() > 2 && prefs[2].getIntValue() != 0;
        applySkin(prefs.size() > 0 ? prefs[0].getIntValue() : 0);
        sync();
        resizeWindow();
        refresh();
        startTimerHz(30);
    }
    ~Editor() override
    {
        removeMouseListener(this);
        velocity.removeMouseListener(this);
        proc.commit();
        proc.learnPad = -1;
        proc.changed.removeChangeListener(this);
        setLookAndFeel(nullptr);
    }

    bool keyPressed(const juce::KeyPress& key) override
    {
        if (shortcutPanel != nullptr) return shortcutPanel->handle(key);
        if (navKey(key)) return true;
        const int a = shortcuts.find(key);
        if (a < 0) return false;
        // Ctrl+S: copia las muestras y deja pasar la tecla para que el DAW guarde
        if (a == lib::actCollect && lib::sameKey(key, lib::defaultKey(a))) { collectNow(false); return false; }
        if (a < 9) heldCode[a] = key.getKeyCode();
        if (a >= lib::actLayer10 && a < lib::actLayer10 + 7) heldCode[9 + a - lib::actLayer10] = key.getKeyCode();
        if (a >= lib::actPad1 && a < lib::actPad1 + 16) heldPadCode[a - lib::actPad1] = key.getKeyCode();
        return runAction(a);
    }
    bool runAction(int a)
    {
        const auto press = [](juce::Button& b) { if (b.isEnabled() && b.onClick) b.onClick(); };
        if (a >= lib::actLayer1 && a < 9) return playDigit(a);
        if (a >= lib::actLayer10 && a < lib::actLayer10 + 7) return playDigit(9 + a - lib::actLayer10);
        if (a >= lib::actColor1 && a <= lib::actNoColour)
        {
            applyColour(a == lib::actNoColour ? 0u : lib::padColours[a - lib::actColor1], targets());
            if (pickerBox != nullptr && ! ui::ColourPicker::kept()) closePicker();
            return true;
        }
        if (a >= lib::actPad1 && a < lib::actPad1 + 16)
        {
            const int i = a - lib::actPad1;
            if ((heldPads & (1u << i)) != 0) return true;   // repeticion del teclado
            if (heldPadCode[i] != 0) heldPads |= 1u << i;
            select(bank * padsPerBank + i);
            proc.uiTriggers.fetch_or(bit(selected));
            return true;
        }
        if (a >= lib::actChoke0 && a <= lib::actChokeSelf)
        {
            proc.commit();
            const auto mask = targets();
            for (int k = 0; k < numPads; ++k) if ((mask & bit(k)) != 0) proc.pads[k].v[Choke] = (float) (a - lib::actChoke0);
            sync();
            proc.commit();
            refresh();
            return true;
        }
        switch (a)
        {
            case lib::actOnForma: toggle(FormaOn); break;
            case lib::actOnFx: toggle(FxAllOn); break;
            case lib::actOnHum: toggle(HumOn); break;
            case lib::actSplit: press(split); break;
            case lib::actCollect: collectNow(true); break;
            case lib::actClear: clearTargets(); break;
            case lib::actUndo: undo(false); break;
            case lib::actRedo: undo(true); break;
            case lib::actSave: savePresetAs(); break;
            case lib::actLoad: press(loadPresetButton); break;
            case lib::actRename: autoRename(); break;
            case lib::actPlay: proc.uiTriggers |= bit(selected); break;
            case lib::actPrevPad: stepPad(true); break;
            case lib::actNextPad: stepPad(false); break;
            case lib::actForma: case lib::actEfectos: case lib::actHumanizar: showTab(a - lib::actForma); break;
            case lib::actBankA: case lib::actBankB: case lib::actBankC: case lib::actBankD: press(banks[a - lib::actBankA]); break;
            case lib::actDual: showDual(! dual); break;
            case lib::actCompact: showCompact(! compact); break;
            case lib::actName: padName.showEditor(); break;
            case lib::actColour: if (pickerBox != nullptr) closePicker(); else press(colourButton); break;
            case lib::actLearn: press(learn); break;
            case lib::actReverse: toggle(Reverse); break;
            case lib::actGate: toggle(Gate); break;
            case lib::actMono: press(mono); break;
            case lib::actInvert: press(invert); break;
            case lib::actCurve: press(flat); break;
            case lib::actAdd: press(add); break;
            case lib::actRemove: press(remove); break;
            default: return false;
        }
        return true;
    }
    void mouseDown(const juce::MouseEvent& e) override
    {
        rightPress = e.mods.isPopupMenu();
        exporting = false;
        modPress = ! rightPress && (e.mods.isCommandDown() || e.mods.isShiftDown());
        if (shortcutPanel != nullptr || (dialog != nullptr && dialog->isVisible())) return;
        // este metodo llega dos veces cuando el clic es sobre el fondo: el menu solo una
        if (rightPress && e.eventComponent == this && e.eventTime != menuTime
            && juce::Rectangle<int>(12, 10, 170, 48).contains(e.getPosition())) { menuTime = e.eventTime; showSettings(); }
        for (int i = 0; modPress && i < maxLayers; ++i) if (e.eventComponent == &chips[i]) pickLayer(i, e.mods.isShiftDown());
        for (int i = 0; modPress && i < 5; ++i) if (e.eventComponent == &fxTabs[i]) pickEffect(i, e.mods.isShiftDown());
        for (int i = 0; e.mods.isPopupMenu() && i < 5; ++i)
            if (e.eventComponent == &fxTabs[i]) settingsMenu(&fxTabs[i], fxTabs[i].getButtonText(), effectIds(i));
        int onChip = -1;
        for (int i = 0; i < maxLayers; ++i) if (e.eventComponent == &chips[i]) onChip = i;
        if (e.mods.isPopupMenu() && onChip >= 0)   // (x) en las que se van a eliminar
        {
            if ((layerMask() & (1u << onChip)) == 0) { layer = onChip; layerMulti = 0; }
            crossed = layerMask();
            refresh();
        }
        else if (crossed != 0 && (onChip < 0 || (crossed & (1u << onChip)) == 0)) { crossed = 0; refresh(); }
        // toma el teclado para que funcione Ctrl+Z, salvo al escribir
        if (rightPress && e.eventComponent == &presetLabel) presetMenu();
        if (! padName.isBeingEdited() && ! presetLabel.isBeingEdited() && dynamic_cast<juce::TextEditor*>(e.eventComponent) == nullptr) grabKeyboardFocus();
    }
    void mouseDoubleClick(const juce::MouseEvent& e) override
    {
        if (e.eventComponent == &velocity && hasLayer()) velocity.setMinAndMaxValues(1, 127, juce::sendNotificationSync);
    }

    // 0 forma, 1 efectos, 2 humanizar
    void showTab(int index) { tab = index; refresh(); }
    void showEffect(int index) { effect = index; refresh(); }
   #ifdef SD_TEST
    friend int ::main();
    void testToggle(int pad) { toggleSelection(pad); }
    void testRange(int pad) { selectRange(pad, false); }
    void testDigit(int i) { heldDigits = 0; playDigit(i); }
    void testPick(int i) { pickLayer(i, false); }
    void testKnob(int i, double v) { quick[i]->slider.setValue(v, juce::sendNotificationSync); }
    void testSelect(int pad) { select(pad); }
    void testEffects(int a, int b) { showTab(1); effect = a; fxMulti = 0; pickEffect(b, false); toggleEffects(); }
    void testSync() { sync(); }
    void testKey(int code, bool ctrl) { keyPressed(juce::KeyPress(code, ctrl ? juce::ModifierKeys::commandModifier : 0, 0)); }
    void testDual(bool on) { showDual(on); }
    void testCompact(bool on) { showCompact(on); }
    bool testPress(const juce::KeyPress& k) { return keyPressed(k); }
    void testShortcuts() { openShortcuts(); }
    void testClosePanel() { shortcutPanel.reset(); }
    lib::Shortcuts& testKeys() { return shortcuts; }
    int testTab() const { return tab; }
    int testBank() const { return bank; }
    void testMenus() { loadMenu(); settingsPopup(); }
    void testSave() { savePresetAs(); }
    void testSaveButton(int result) { if (dialog != nullptr) dialog->exitModalState(result); }
    juce::AlertWindow* testDialog() { return dialog.get(); }
    ui::PadButton& testGrid(int i) { return grid[i]; }
    void testSkin(int i) { applySkin(i); refresh(); }
   #endif

    void paint(juce::Graphics& g) override
    {
        const int x = extra();
        g.fillAll(ui::bg);
        ui::panel(g, { 12, 12, getWidth() - 24, 44 + top() });
        g.setFont(ui::font(21.0f, true));
        g.setColour(ui::text);
        g.drawText("Sample", 32, 10, 80, 48, juce::Justification::centredLeft);
        g.setColour(ui::accent);
        g.drawText("Drum", 110, 10, 60, 48, juce::Justification::centredLeft);
        g.setColour(ui::dim);
        g.setFont(ui::font(12.0f));
        g.drawText("MASTER", master.getX() - 62, master.getY() - 10, 56, 48, juce::Justification::centredRight);
        ui::panel(g, { 12, 500 + top(), 420 + x, 228 });
        g.addTransform(juce::AffineTransform::translation((float) x, 0.0f));   // columna derecha
        ui::panel(g, { 444, 68, 544, 310 });
        ui::panel(g, { 444, 388, 544, 340 });
        g.setFont(ui::font(12.0f));
        g.setColour(ui::dim);
        g.drawText("Vol", 456, 308, 30, 26, juce::Justification::centredLeft);
        g.drawText("Pan", 590, 308, 28, 26, juce::Justification::centredLeft);
        g.drawText("Ton", 710, 308, 28, 26, juce::Justification::centredLeft);
        g.drawText("Vel", 456, 340, 30, 26, juce::Justification::centredLeft);
        if (hasLayer())
        {
            const auto& l = proc.pads[selected].layers[layer];
            g.setColour(ui::text);
            g.drawText(juce::String(l.velLo.load()) + " - " + juce::String(l.velHi.load()), 836, 340, 62, 26,
                       juce::Justification::centred);
            g.setColour(ui::dim);
        }
        if (tab == 2)
            g.drawFittedText("Variacion aleatoria en cada golpe. En 0 suena siempre igual.",
                             { 456, 640, 520, 30 }, juce::Justification::centred, 1);
    }

    void resized() override
    {
        const int x = extra();
        const auto place = [x](juce::Component& c, int left, int top, int w, int h) { c.setBounds(left + x, top, w, h); };
        // A B C D alineados con el borde derecho de los pads
        for (int i = 0; i < 4; ++i) place(banks[i], 276 + i * 40 - (compact ? 20 : 0), 20, 36, 28);   // oculto: mismo margen que el titulo
        if (compact)   // segunda fila: preset, guardar, cargar y master
        {
            master.setBounds(getWidth() - 27 - 130, 58, 130, 28);
            loadPresetButton.setBounds(master.getX() - 92, 58, 32, 28);
            savePresetButton.setBounds(master.getX() - 128, 58, 32, 28);
        }
        else
        {
            place(savePresetButton, 701, 20, 32, 28);
            place(loadPresetButton, 737, 20, 32, 28);
            place(master, 833, 20, 140, 28);   // el valor termina a la misma distancia del borde que "Sample"
        }
        if (compact) presetLabel.setBounds(24, 56, savePresetButton.getX() - 28, 36);
        else presetLabel.setBounds(440 + x, 14, 253, 40);
        if (shortcutPanel != nullptr) shortcutPanel->setBounds(getLocalBounds());
        for (int i = 0; i < numCells; ++i)   // pad 1 abajo a la izquierda, estilo MPC
            grid[i].setBounds(9 + (i / padsPerBank) * 428 + (i % 4) * 107, 65 + top() + (3 - (i % padsPerBank) / 4) * 107, 105, 105);

        for (int i = 0; i < quick.size(); ++i) quick[i]->setBounds(22 + x / 2 + i * 100, 508 + top(), 100, 116);
        padName.setBounds(62 + x / 2, 638 + top(), 320, 32);
        // cuatro botones centrados bajo el nombre
        colourButton.setBounds(138 + x / 2, 680 + top(), 36, 34);
        learn.setBounds(182 + x / 2, 680 + top(), 36, 34);
        noteButton.setBounds(226 + x / 2, 680 + top(), 36, 34);
        output.setBounds(270 + x / 2, 680 + top(), 36, 34);

        place(mode, 456, 80, 130, 28);
        place(flat, 872, 80, 32, 28);
        place(add, 908, 80, 32, 28);
        place(remove, 944, 80, 32, 28);
        for (int i = 0; i < maxLayers; ++i) place(chips[i], 456 + (i * 522) / maxLayers, 114, ((i + 1) * 522) / maxLayers - (i * 522) / maxLayers - 2, 24);
        place(wave, 456, 146, 520, 156);
        place(velocity, 486, 340, 351, 26);
        place(split, 904, 340, 72, 26);
        // Vol, Pan y Ton: columnas iguales, entre los extremos de la linea de Vel
        place(layerVol, 486, 308, 102, 26);
        place(layerPan, 606, 308, 102, 26);
        place(layerPitch, 726, 308, 102, 26);
        place(mono, 836, 308, 62, 26);
        place(invert, 904, 308, 72, 26);
        place(reverse, 756, 606, 180, 32);   // en espejo con Attack y Decay
        place(gate, 756, 650, 180, 32);

        for (int i = 0; i < 3; ++i) place(tabs[i], 456 + i * 174, 398, 172, 30);
        for (int i = 0; i < 5; ++i) place(fxTabs[fxOrder(i)], 456 + (i * 522) / 5, 436, ((i + 1) * 522) / 5 - (i * 522) / 5 - 2, 26);
        layoutLower();
    }

    bool isInterestedInFileDrag(const juce::StringArray&) override { return true; }
    void fileDragMove(const juce::StringArray&, int x, int y) override { highlight(padAt(x, y)); }
    void fileDragExit(const juce::StringArray&) override { highlight(-1); }
    void filesDropped(const juce::StringArray& files, int x, int y) override
    {
        const int target = padAt(x, y);
        highlight(-1);
        if (exporting) return;   // es nuestro propio arrastre
        if (target >= 0) select(padOf(target));
        for (const auto& f : files) proc.addSample(selected, juce::File(f));   // todas como capas del pad
    }

private:
    Processor& proc;
    ui::Look look;
    int bank = 0, selected = 0, layer = 0, tab = 0, effect = 0;
    ui::Wave wave;
    ui::Graph graph;
    static constexpr int numCells = 2 * padsPerBank;   // la segunda mitad solo se ve con dos bancos
    ui::PadButton grid[numCells];
    bool dual = false, compact = false;
    juce::uint64 multi = 0;   // pads seleccionados con Ctrl (incluye el principal)
    // copia del pad principal para saber que ha cambiado
    int basePad = 0;
    float base[numSettings] {};
    Envelope baseEnv;
    juce::uint32 baseColour = 0;

    static juce::uint64 bit(int pad) { return juce::uint64(1) << pad; }
    int extra() const { return dual ? 428 : 0; }   // cuatro columnas de pads mas
    int shownCells() const { return dual ? numCells : padsPerBank; }
    int padOf(int cell) const { return (dual ? bank & ~1 : bank) * padsPerBank + cell; }
    void sync()
    {
        const auto& p = proc.pads[selected];
        basePad = selected;
        for (int k = 0; k < numSettings; ++k) base[k] = p.v[k].load();
        baseEnv = p.env;
        baseColour = p.colour.load();
    }
    // lo que se cambia en el pad principal se aplica a los demas seleccionados, conservando sus diferencias
    void mirror()
    {
        if (basePad != selected) { sync(); return; }
        const auto& p = proc.pads[selected];
        const bool envChanged = p.env.n != baseEnv.n
                                || ! std::equal(p.env.x, p.env.x + p.env.n, baseEnv.x)
                                || ! std::equal(p.env.y, p.env.y + p.env.n, baseEnv.y)
                                || ! std::equal(p.env.c, p.env.c + p.env.n, baseEnv.c);
        const auto colour = p.colour.load();
        for (int other = 0; other < numPads; ++other)
        {
            if (other == selected || (multi & bit(other)) == 0) continue;
            auto& q = proc.pads[other];
            for (int k = 0; k < numSettings; ++k)
            {
                const float now = p.v[k].load();
                if (now == base[k]) continue;
                const bool choice = k == FormaOn || k == FxAllOn || k == HumOn || k == Out || k == Choke || k == Gate || k == Reverse || k == Mode || k == FiltType || k == DistType
                                    || (k >= FxOn && k < FxGain);
                // frecuencias y tiempos se mueven en proporcion, el resto sumando la misma cantidad
                const bool ratio = k == Decay || k == Cutoff || k == CompAtk || k == CompRel || (k >= EqFreq && k < EqEnd);
                const float value = choice ? now : ratio ? q.v[k].load() * now / base[k] : q.v[k].load() + now - base[k];
                q.v[k] = juce::jlimit(settings[k].min, settings[k].max, value);
            }
            if (q.v[Start] > q.v[End]) q.v[Start] = q.v[End].load();
            if (envChanged) proc.setEnvelope(other, p.env);
            if (colour != baseColour) q.colour = colour;
        }
        sync();
    }
    void toggleSelection(int pad)
    {
        mirror();
        if (multi == 0) multi = bit(selected);
        if (pad != selected) multi ^= bit(pad);
        else if ((multi & ~bit(pad)) != 0)   // quitar el principal: otro pasa a serlo
        {
            multi &= ~bit(pad);
            for (int i = 0; i < numPads; ++i) if ((multi & bit(i)) != 0) { selected = i; break; }
            layer = 0; crossed = 0;
        }
        if (multi == bit(selected)) multi = 0;
        sync();
        refresh();
    }
    static int countOf(juce::uint64 mask) { return juce::BigInteger((juce::int64) mask).countNumberOfSetBits(); }
    juce::uint64 targets() const { return multi | bit(selected); }   // bit 63 incluido
    void selectRange(int pad, bool keep)   // Shift: desde el pad principal hasta este
    {
        mirror();
        juce::uint64 mask = keep ? targets() : bit(selected);
        for (int i = juce::jmin(selected, pad); i <= juce::jmax(selected, pad); ++i) mask |= bit(i);
        multi = mask == bit(selected) ? 0 : mask;
        sync();
        refresh();
    }
    void addToSelection(int pad)
    {
        if ((targets() & bit(pad)) != 0) return;
        mirror();
        multi = targets() | bit(pad);
        sync();
        refresh();
    }
    void clearTargets()   // vacia los pads elegidos; Ctrl+Z los recupera
    {
        proc.commit();
        const auto mask = targets();
        for (int k = 0; k < numPads; ++k) if ((mask & bit(k)) != 0) proc.clearPad(k);
        sync();
        proc.commit();
        refresh();
    }
    void stepPad(bool back)   // Tab: pasa al pad siguiente
    {
        const int next = (selected + (back ? numPads - 1 : 1)) % numPads;
        bank = next / padsPerBank;
        select(next);
    }
    // TAB + flechas, mientras se escribe el nombre o se elige el color
    bool navKey(const juce::KeyPress& k)
    {
        const bool picking = pickerBox != nullptr;
        if (! padName.isBeingEdited() && ! picking) return false;
        const int code = k.getKeyCode();
        if (code == juce::KeyPress::tabKey)
        {
            if (! tabDown) { tabDown = true; tabUsed = false; tabBack = k.getModifiers().isShiftDown(); }
            return true;
        }
        const int move = code == juce::KeyPress::leftKey ? -1 : code == juce::KeyPress::rightKey ? 1
                       : code == juce::KeyPress::upKey ? 4 : code == juce::KeyPress::downKey ? -4 : 0;
        if (tabDown && move != 0) { tabUsed = true; goToPad(neighbour(move)); return true; }
        if (picking && shortcuts.find(k) == lib::actColour) { closePicker(); return true; }
        return false;
    }
    int neighbour(int move) const   // como se ven en pantalla; con dos bancos pasa de uno al otro
    {
        const int column = selected % 4, pair = (selected / padsPerBank) % 2;
        if (move == 1) return column < 3 ? selected + 1 : dual && pair == 0 ? selected + 13 : selected;
        if (move == -1) return column > 0 ? selected - 1 : dual && pair == 1 ? selected - 13 : selected;
        const int next = selected + move;
        return next >= 0 && next < numPads ? next : selected;
    }
    void goToPad(int pad)
    {
        const juce::Component::SafePointer<Editor> safe(this);
        juce::MessageManager::callAsync([safe, pad]
        {
            if (safe == nullptr) return;
            const bool naming = safe->padName.isBeingEdited(), picking = safe->pickerBox != nullptr;
            if (naming) safe->padName.hideEditor(false);   // guarda el nombre
            if (picking) safe->closePicker();
            safe->bank = pad / padsPerBank;
            safe->select(pad);
            if (naming) safe->padName.showEditor();
            if (picking) safe->openPicker();
        });
    }
    void closePicker()
    {
        if (pickerBox != nullptr) pickerBox->dismiss();
        pickerBox = nullptr;
    }
    void openPicker()
    {
        closePicker();
        const juce::Component::SafePointer<Editor> safe(this);
        const auto mask = targets();
        auto picker = std::make_unique<ui::ColourPicker>(ui::padColour(proc, selected),
            [safe, mask](juce::Colour c)
            {
                if (safe == nullptr) return;
                for (int k = 0; k < numPads; ++k) if ((mask & bit(k)) != 0) safe->proc.pads[k].colour = c.getARGB();   // 0: sin color
                safe->refresh();
            });
        auto* content = picker.get();
        content->done = [safe] { if (safe != nullptr) safe->closePicker(); };
        auto& box = juce::CallOutBox::launchAsynchronously(std::move(picker), colourButton.getBounds(), this);
        pickerBox = &box;
        box.addKeyListener(&pickerNav);
        content->setWantsKeyboardFocus(true);
        content->addKeyListener(&pickerNav);
    }
    juce::PopupMenu noteMenu()
    {
        juce::PopupMenu m;
        const int active = proc.pads[selected].note.load();
        for (int octave = 0; octave <= 10; ++octave)
        {
            juce::PopupMenu sub;
            for (int n = octave * 12; n < juce::jmin(128, octave * 12 + 12); ++n)
                sub.addItem(juce::MidiMessage::getMidiNoteName(n, true, true, 3) + "  (" + juce::String(n) + ")", true, n == active,
                            [this, n, mask = targets()]
                            {
                                for (int k = 0; k < numPads; ++k) if ((mask & bit(k)) != 0) proc.setNote(k, n);
                                refresh();
                            });
            m.addSubMenu(juce::MidiMessage::getMidiNoteName(octave * 12, true, true, 3), sub, true, nullptr, active / 12 == octave);
        }
        return m;
    }
    juce::uint32 layerMask() const { return layerMulti != 0 ? layerMulti : 1u << layer; }
    juce::uint32 effectMask() const { return fxMulti != 0 ? fxMulti : 1u << effect; }
    template <typename F> void forLayers(F change)
    {
        for (int i = 0; i < proc.pads[selected].numLayers; ++i)
            if ((layerMask() & (1u << i)) != 0) change(proc.pads[selected].layers[i]);
    }
    void removeLayers(juce::uint32 mask)
    {
        proc.commit();
        for (int i = proc.pads[selected].numLayers; --i >= 0;)
            if ((mask & (1u << i)) != 0) proc.removeLayer(selected, i);
        layerMulti = 0;
        layer = 0;
        proc.commit();
        refresh();
    }
    void pickLayer(int i, bool range)
    {
        juce::uint32 mask = layerMask();
        if (range) for (int k = juce::jmin(layer, i); k <= juce::jmax(layer, i); ++k) mask |= 1u << k;
        else if (mask != (1u << i)) mask ^= 1u << i;
        if ((mask & (1u << layer)) == 0)
            for (int k = 0; k < maxLayers; ++k) if ((mask & (1u << k)) != 0) { layer = k; break; }
        layerMulti = mask;
        proc.preview(selected, mask, true);   // suenan juntas las elegidas
        refresh();
    }
    bool playDigit(int i)   // teclas 1-9: la capa i, o todas las elegidas si es una de ellas
    {
        if (i >= proc.pads[selected].numLayers) return false;
        if ((heldDigits & (1u << i)) != 0) return true;   // repeticion del teclado
        heldDigits |= 1u << i;
        const bool group = (layerMulti & (1u << i)) != 0;
        if (! group) { layer = i; layerMulti = 0; refresh(); }
        proc.preview(selected, group ? layerMulti : 1u << i, false);
        return true;
    }
    bool keyStateChanged(bool) override
    {
        for (int i = 0; i < maxLayers; ++i)
            if (heldCode[i] == 0 || ! juce::KeyPress::isKeyCurrentlyDown(heldCode[i]))
                heldDigits &= ~(1u << i);
        for (int i = 0; i < 16; ++i)
            if (heldPadCode[i] == 0 || ! juce::KeyPress::isKeyCurrentlyDown(heldPadCode[i]))
                heldPads &= ~(1u << i);
        return false;
    }
    void pickEffect(int i, bool range)
    {
        juce::uint32 mask = effectMask();
        if (range)
        {
            const int a = fxPosition(effect), b = fxPosition(i);
            for (int k = juce::jmin(a, b); k <= juce::jmax(a, b); ++k) mask |= 1u << fxOrder(k);
        }
        else if (mask != (1u << i)) mask ^= 1u << i;
        if ((mask & (1u << effect)) == 0)
            for (int k = 0; k < 5; ++k) if ((mask & (1u << k)) != 0) { effect = k; break; }
        fxMulti = mask;
        refresh();
    }
    void toggleEffects()   // apaga todos los elegidos; si ya estan apagados, los enciende
    {
        bool anyOn = false;
        for (int k = 0; k < 5; ++k) anyOn = anyOn || ((fxMulti & (1u << k)) != 0 && proc.pads[selected].v[FxOn + k] > 0.5f);
        mirror();
        for (int p = 0; p < numPads; ++p)
            for (int k = 0; (targets() & bit(p)) != 0 && k < 5; ++k)
                if ((fxMulti & (1u << k)) != 0) proc.pads[p].v[FxOn + k] = anyOn ? 0.0f : 1.0f;
        sync();
        refresh();
    }
    static int fxOrder(int position) { static const int order[5] = { 0, 2, 1, 3, 4 }; return order[position]; }
    static int fxPosition(int id) { return id == 1 ? 2 : id == 2 ? 1 : id; }
    void undo(bool redo)
    {
        if (redo) proc.redo(); else proc.undo();
        sync();
        refresh();
    }
    void applySkin(int index)
    {
        ui::setSkin(index);
        shownSkin = ui::skin;
        look.apply();
        padName.setColour(juce::Label::backgroundColourId, ui::well);
        padName.setColour(juce::Label::textColourId, ui::text);
        padName.setColour(juce::Label::textWhenEditingColourId, ui::text);
        presetLabel.setColour(juce::Label::textColourId, ui::accent);
        presetLabel.setColour(juce::Label::textWhenEditingColourId, ui::text);
        presetLabel.setColour(juce::Label::backgroundWhenEditingColourId, ui::well);
        sendLookAndFeelChange();
        repaint();
    }
    void savePrefs()
    {
        const auto f = ui::prefsFile();
        f.getParentDirectory().createDirectory();
        f.replaceWithText(juce::String(ui::skin) + " " + juce::String((int) dual) + " " + juce::String((int) compact));
    }
    void showDual(bool on)
    {
        dual = on;
        savePrefs();
        resizeWindow();
        refresh();
    }
    // Con la edicion oculta solo quedan los pads y sus perillas; la columna derecha queda fuera de la ventana
    void showCompact(bool on)
    {
        compact = on;
        savePrefs();
        resizeWindow();
        refresh();
    }
    int top() const { return compact ? 44 : 0; }   // la cabecera pasa a dos filas
    void resizeWindow()
    {
        setSize((compact ? 444 : 1000) + extra(), 740 + top());
        resized();
    }
    juce::PopupMenu settingsPopup()
    {
        juce::PopupMenu m, midiMenu;
        const juce::Component::SafePointer<Editor> safe(this);
        m.addCustomItem(1, std::make_unique<ui::SkinRow>([safe](int i)
        {
            if (safe != nullptr) { safe->applySkin(i); safe->savePrefs(); safe->refresh(); }
        }));
        m.addSeparator();
        midiMenu.addItem("Guardar mapeo", [safe]
        {
            if (safe != nullptr)
                safe->tell(safe->proc.saveMidiMap() ? "Mapeo MIDI guardado. Se usara en los proyectos nuevos y al cargar presets."
                                                    : "No se pudo guardar el mapeo.");
        });
        midiMenu.addItem("Restablecer mapeo", [safe]
        {
            if (safe == nullptr) return;
            safe->proc.commit(); safe->proc.resetMidiMap(); safe->proc.commit(); safe->refresh();
            safe->tell("Mapeo de fabrica restaurado (pad 1 = C1, en orden).");
        });
        midiMenu.addItem("Aplicar mi mapeo guardado", lib::dataDir().getChildFile("midi.txt").existsAsFile(), false, [safe]
        {
            if (safe != nullptr) { safe->proc.commit(); safe->proc.applyMidiMap(); safe->proc.commit(); safe->refresh(); }
        });
        m.addSubMenu("Midi", midiMenu);
        m.addItem("Atajos", [safe] { if (safe != nullptr) safe->openShortcuts(); });
        m.addItem("Renombrar", [safe] { if (safe != nullptr) safe->autoRename(); });
        m.addItem("Copiar archivos originales", [safe] { if (safe != nullptr) safe->collectNow(true); });
        m.addItem("Elegir carpeta del proyecto", [safe] { if (safe != nullptr) safe->chooseProject(); });
        m.addSeparator();
        m.addItem("Juntar bancos", true, dual, [safe] { if (safe != nullptr) safe->showDual(! safe->dual); });
        m.addItem(juce::String::fromUTF8("Ocultar edici\xc3\xb3n"), true, compact, [safe] { if (safe != nullptr) safe->showCompact(! safe->compact); });
        m.addItem("Deshacer", proc.canUndo(), false, [safe] { if (safe != nullptr) safe->undo(false); });
        m.addItem("Rehacer", proc.canRedo(), false, [safe] { if (safe != nullptr) safe->undo(true); });
        m.addSeparator();
        m.addItem("Version 1.0 (compilacion " + juce::String(SD_BUILD) + ")", false, false, [] {});
        return m;
    }
    void showSettings()   // clic derecho sobre el nombre
    {
        settingsPopup().showMenuAsync(juce::PopupMenu::Options().withTargetComponent(this)
                                          .withTargetScreenArea(localAreaToGlobal(juce::Rectangle<int>(24, 40, 1, 1))).withDeletionCheck(*this));
    }
    void applyColour(juce::uint32 argb, juce::uint64 mask)
    {
        proc.commit();
        for (int k = 0; k < numPads; ++k) if ((mask & bit(k)) != 0) proc.pads[k].colour = argb;
        proc.commit();
        refresh();
    }
    void autoRename()
    {
        proc.commit();
        proc.autoRename();
        proc.commit();
        refresh();
    }
    void openShortcuts()
    {
        const juce::Component::SafePointer<Editor> safe(this);
        shortcutPanel = std::make_unique<ShortcutPanel>(shortcuts, [safe]
        {
            juce::MessageManager::callAsync([safe] { if (safe != nullptr) { safe->shortcutPanel.reset(); safe->grabKeyboardFocus(); } });
        });
        addAndMakeVisible(*shortcutPanel);
        shortcutPanel->setBounds(getLocalBounds());
        if (shortcutPanel->isShowing()) shortcutPanel->grabKeyboardFocus();
    }

    // --- Avisos y preguntas dentro de la ventana del plugin ---
    void ask(const juce::String& message, const juce::String& ok, bool withText, std::function<void(juce::String)> yes, bool cancel = true)
    {
        dialog = std::make_unique<juce::AlertWindow>("Sample Drum", message, juce::MessageBoxIconType::NoIcon, this);
        if (withText) dialog->addTextEditor("t", {});
        dialog->addButton(ok, 1, juce::KeyPress(juce::KeyPress::returnKey));
        if (cancel) dialog->addButton("Cancelar", 0, juce::KeyPress(juce::KeyPress::escapeKey));
        addAndMakeVisible(*dialog);
        dialog->setCentrePosition(getLocalBounds().getCentre());
        const juce::Component::SafePointer<Editor> safe(this);
        dialog->enterModalState(true, juce::ModalCallbackFunction::create([safe, yes](int result)
        {
            if (safe == nullptr || safe->dialog == nullptr) return;
            const auto text = safe->dialog->getTextEditorContents("t").trim();
            safe->dialog->setVisible(false);
            if (result == 1 && yes) yes(text);
        }), false);
    }
    void tell(const juce::String& message) { ask(message, "OK", false, {}, false); }

    // --- Copiar las muestras a la carpeta del proyecto ---
    void collectNow(bool announce)
    {
        if (! proc.projectDir.isDirectory()) { chooseProject(); return; }
        const int n = proc.collectSamples();
        refresh();
        if (n < 0) tell("No se pudieron copiar todas las muestras a la carpeta del proyecto.");
        else if (announce) tell(juce::String(n) + " archivos copiados en la carpeta \"Sample Drum\" del proyecto.");
    }
    void chooseProject()
    {
        chooser = std::make_unique<juce::FileChooser>("Elige la carpeta de tu proyecto", proc.projectDir);
        const juce::Component::SafePointer<Editor> safe(this);
        chooser->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectDirectories,
            [safe](const juce::FileChooser& c)
            {
                if (safe == nullptr || ! c.getResult().isDirectory()) return;
                safe->proc.projectDir = c.getResult();
                safe->collectNow(true);
            });
    }

    // --- Nombre del preset en la cabecera ---
    juce::File currentPreset() const
    {
        if (proc.presetFile.existsAsFile() && proc.presetFile.getFileNameWithoutExtension() == proc.presetName) return proc.presetFile;
        return lib::findPreset(proc.presetName);
    }
    void renameCurrent(const juce::String& typed)
    {
        const auto name = juce::File::createLegalFileName(typed).trim();
        if (name.isNotEmpty() && name != proc.presetName)
        {
            const auto file = currentPreset();
            if (! file.existsAsFile()) tell("Primero guarda el preset para poder cambiarle el nombre.");
            else if (const auto renamed = lib::renamePreset(file, name); renamed == juce::File())
                tell("No se pudo: ya hay un preset con ese nombre.");
            else { proc.presetName = name; proc.presetFile = renamed; }
        }
        refresh();
    }
    void presetMenu()
    {
        juce::PopupMenu m;
        const auto file = currentPreset();
        m.addItem(juce::String::fromUTF8("Abrir ubicaci\xc3\xb3n"), file.existsAsFile(), false, [file] { file.revealToUser(); });
        m.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(presetLabel).withDeletionCheck(*this));
    }

    // --- Presets ---
    // Una sola ventana: nombre, carpeta y cual es el preset Default
    void savePresetAs()
    {
        const auto folders = lib::folders();   // crea "Artistas" la primera vez
        juce::Array<juce::File> presets;
        juce::StringArray folderNames, choices { "Ninguno", "Este que guardo" };
        for (const auto& folder : folders)
        {
            folderNames.add(folder.getFileName());
            auto files = folder.findChildFiles(juce::File::findFiles, true, juce::String("*") + lib::presetExt);
            files.sort();
            for (const auto& f : files) { presets.add(f); choices.add(f.getParentDirectory().getFileName() + " / " + f.getFileNameWithoutExtension()); }
        }
        if (folders.isEmpty()) folderNames.add("Artistas");
        folderNames.add("Sin carpeta (suelto)");
        dialog = std::make_unique<juce::AlertWindow>("Guardar preset", juce::String(), juce::MessageBoxIconType::NoIcon, this);
        dialog->addTextEditor("n", proc.presetName.isNotEmpty() ? proc.presetName : juce::String("Default"), "Nombre:");
        dialog->addComboBox("c", folderNames, "Carpeta:");
        dialog->addTextEditor("f", {}, "Nueva carpeta (opcional):");
        dialog->addComboBox("d", choices, "Preset Default (abre al iniciar):");
        const auto used = lib::recents();
        const int folderIndex = used.isEmpty() ? -1 : folders.indexOf(used[0].getParentDirectory());
        dialog->getComboBoxComponent("c")->setSelectedItemIndex(juce::jmax(0, folderIndex >= 0 ? folderIndex : folderNames.indexOf("Artistas")));
        const int current = presets.indexOf(lib::defaultPreset());
        dialog->getComboBoxComponent("d")->setSelectedItemIndex(current >= 0 ? current + 2 : 0);
        const int initial = current >= 0 ? current + 2 : 0;
        dialog->addButton("Guardar", 1, juce::KeyPress(juce::KeyPress::returnKey));
        dialog->addButton("Solo Default", 2);
        dialog->addButton("Cancelar", 0, juce::KeyPress(juce::KeyPress::escapeKey));
        addAndMakeVisible(*dialog);
        dialog->setCentrePosition(getLocalBounds().getCentre());
        const juce::Component::SafePointer<Editor> safe(this);
        dialog->enterModalState(true, juce::ModalCallbackFunction::create([safe, folders, presets, initial](int result)
        {
            if (safe == nullptr || safe->dialog == nullptr) return;
            auto& w = *safe->dialog;
            const auto name = juce::File::createLegalFileName(w.getTextEditorContents("n")).trim();
            const auto fresh = juce::File::createLegalFileName(w.getTextEditorContents("f")).trim();
            const int where = w.getComboBoxComponent("c")->getSelectedItemIndex();
            const int choice = w.getComboBoxComponent("d")->getSelectedItemIndex();
            w.setVisible(false);
            if (result == 0) return;
            const bool keep = choice == 0 && initial == 0;   // no eligio nada: Default queda como estaba
            const auto chosen = choice >= 2 ? presets[choice - 2] : juce::File();
            if (result == 2)
            {
                if (choice != 1 && ! keep) lib::setDefaultPreset(chosen);
                return;
            }
            const auto folder = fresh.isNotEmpty() ? lib::presetsDir().getChildFile(fresh)
                              : where < folders.size() ? folders[where]
                              : folders.isEmpty() && where == 0 ? lib::presetsDir().getChildFile("Artistas") : lib::presetsDir();
            if (name.isEmpty()) return;
            const auto file = folder.getChildFile(name + lib::presetExt);
            juce::MessageManager::callAsync([safe, file, choice, chosen, keep]   // otra ventana: fuera de esta
            {
                if (safe == nullptr) return;
                if (! file.existsAsFile()) { safe->writePreset(file, choice, chosen, keep); return; }
                safe->ask("Ya existe \"" + file.getFileNameWithoutExtension() + "\". Reemplazarlo?", "Reemplazar", false,
                          [safe, file, choice, chosen, keep](juce::String) { if (safe != nullptr) safe->writePreset(file, choice, chosen, keep); });
            });
        }), false);
    }
    void writePreset(const juce::File& file, int choice, const juce::File& chosen, bool keep)
    {
        if (! proc.savePreset(file))
        {
            const juce::Component::SafePointer<Editor> safe(this);
            juce::MessageManager::callAsync([safe] { if (safe != nullptr) safe->tell("No se pudo guardar el preset."); });
            return;
        }
        if (file.getParentDirectory() != lib::presetsDir()) lib::addFolder(file.getParentDirectory());
        if (! keep) lib::setDefaultPreset(choice == 1 ? file : chosen);
        refresh();
    }
    void openPreset(const juce::File& file)
    {
        const int missing = proc.loadPreset(file);
        sync();
        refresh();
        if (missing < 0) tell("Ese archivo no es un preset de Sample Drum.");
        else if (missing > 0) tell("Preset cargado, pero faltan " + juce::String(missing) + " muestras que se movieron o borraron.");
    }
    juce::PopupMenu::Item presetItem(const juce::File& file, const juce::String& label)
    {
        const juce::Component::SafePointer<Editor> safe(this);
        juce::PopupMenu::Item item(label);
        item.itemID = 1;
        item.action = [safe, file] { if (safe != nullptr) safe->openPreset(file); };
        return item;
    }
    juce::PopupMenu folderMenu(const juce::File& folder, int depth)
    {
        juce::PopupMenu m, erase;
        const juce::Component::SafePointer<Editor> safe(this);
        auto subfolders = folder.findChildFiles(juce::File::findDirectories, false);
        subfolders.sort();
        if (depth < 4) for (const auto& sub : subfolders) m.addSubMenu(sub.getFileName(), folderMenu(sub, depth + 1));
        auto files = folder.findChildFiles(juce::File::findFiles, false, juce::String("*") + lib::presetExt);
        files.sort();
        for (const auto& f : files)
        {
            if (f != lib::defaultPreset()) m.addItem(presetItem(f, f.getFileNameWithoutExtension()));   // el Default ya sale arriba
            erase.addItem(f.getFileNameWithoutExtension(), [safe, f]
            {
                if (safe != nullptr)
                    safe->ask("Eliminar el preset \"" + f.getFileNameWithoutExtension() + "\"? Va a la papelera.", "Eliminar", false,
                              [safe, f](juce::String) { if (safe != nullptr && ! f.moveToTrash()) safe->tell("No se pudo eliminar."); lib::removeRecent(f); });
            });
        }
        if (files.isEmpty() && subfolders.isEmpty()) m.addItem("(vacia)", false, false, [] {});
        m.addSeparator();
        if (! files.isEmpty()) m.addSubMenu("Eliminar un preset", erase);
        return m;
    }
    juce::PopupMenu loadMenu()
    {
        juce::PopupMenu m, recent;
        const juce::Component::SafePointer<Editor> safe(this);
        const auto folders = lib::folders();
        // arriba: el Default y los presets sueltos, cada uno una sola vez
        m.addSectionHeader("Presets");
        auto top = lib::presetsDir().findChildFiles(juce::File::findFiles, false, juce::String("*") + lib::presetExt);
        top.sort();
        const auto start = lib::defaultPreset();
        if (start != juce::File()) { top.removeAllInstancesOf(start); top.insert(0, start); }
        for (const auto& f : top) m.addItem(presetItem(f, f.getFileNameWithoutExtension()));
        for (const auto& folder : folders) m.addSubMenu(folder.getFileName(), folderMenu(folder, 0));
        const auto used = lib::recents();
        int id = 1000;
        for (const auto& f : used)
            recent.addCustomItem(id++, std::make_unique<ui::RecentRow>(f.getFileNameWithoutExtension(),
                                     [safe, f] { if (safe != nullptr) safe->openPreset(f); },
                                     [f] { lib::removeRecent(f); }), nullptr, f.getFileNameWithoutExtension());
        m.addSubMenu("Recientes", recent, ! used.isEmpty());
        m.addItem("Carpeta de presets", [] { lib::presetsDir().revealToUser(); });
        return m;
    }
    juce::TextButton banks[4], tabs[3], fxTabs[5], chips[maxLayers],
                     gate { "Gate" }, reverse { "Reverse" };
    ui::IconButton add { ui::IconButton::Add, "Agregar muestra" }, remove { ui::IconButton::Remove, "Quitar capa" };
    juce::ComboBox mode;
    juce::TooltipWindow tooltips { this, 600 };
    juce::Label padName;
    int ticks = 0;
    ui::MenuSlider master;
    ui::MenuSlider layerVol, layerPan, layerPitch;
    ui::IconButton colourButton { ui::IconButton::ColourDot, "Color del pad" }, learn { ui::IconButton::Midi, "Detectar MIDI" },
                   noteButton { ui::IconButton::Note, "Nota MIDI" }, flat { ui::IconButton::Reset, "Restablecer curva" },
                   output { ui::IconButton::Output, "Salida" },
                   savePresetButton { ui::IconButton::Save, "Guardar preset" }, loadPresetButton { ui::IconButton::Load, "Cargar preset" };
    lib::Shortcuts shortcuts;
    int heldCode[maxLayers] {}, heldPadCode[16] {};
    juce::uint32 heldPads = 0;
    std::unique_ptr<ShortcutPanel> shortcutPanel;
    std::unique_ptr<juce::AlertWindow> dialog;
    juce::TextButton mono { "Mono" }, invert { "Inv. fase" }, split { "Repartir" };
    juce::Slider velocity;
    juce::uint32 layerMulti = 0, fxMulti = 0;   // capas y efectos elegidos con Ctrl o Shift
    int layerPad = 0;
    bool modPress = false;
    juce::Time menuTime;
    struct NavKey : public juce::KeyListener
    {
        std::function<bool(const juce::KeyPress&)> on;
        bool keyPressed(const juce::KeyPress& k, juce::Component*) override { return on && on(k); }
    } nameNav, pickerNav;
    bool tabDown = false, tabUsed = false, tabBack = false;
    juce::Label presetLabel;
    juce::Component::SafePointer<juce::CallOutBox> pickerBox;
    int shownSkin = 0, shownNote = -1, dragSource = -1;
    juce::uint32 crossed = 0;      // capas que muestran la (x)
    juce::uint32 heldDigits = 0;   // teclas 1-9 pulsadas, para no repetir
    bool waiting = false, rightPress = false, exporting = false;
    juce::OwnedArray<ui::Knob> quick, pages[2], effects[5];
    std::unique_ptr<juce::FileChooser> chooser;

    void addKnob(juce::OwnedArray<ui::Knob>& group, int id)
    {
        addChildComponent(group.add(new ui::Knob(proc, selected, id, [this] { refresh(); })));
        auto* knob = group.getLast();
        knob->setVisible(&group == &quick);
        knob->slider.onMenu = [this, knob, id]
        {
            // el grupo de esta perilla: un efecto, Forma, Humanizar o las de la izquierda
            for (int i = 0; i < 5; ++i)
                for (int k : effectIds(i))
                    if (k == id) return settingsMenu(knob, fxTabs[i].getButtonText(), effectIds(i), false, id);
            for (int k : pageIds(0)) if (k == id) return settingsMenu(knob, "Forma", pageIds(0), true, id);
            for (int k : pageIds(1)) if (k == id) return settingsMenu(knob, "Humanizar", pageIds(1), false, id);
            settingsMenu(knob, "Perillas principales", { Volume, Pan, Pitch, Choke }, false, id);
        };
    }
    static std::vector<int> effectIds(int effectIndex)   // en el orden de las fichas
    {
        std::vector<int> ids;
        if (effectIndex == 0) for (int k = EqGain; k <= EqEnd; ++k) ids.push_back(k);
        if (effectIndex == 1) ids = { TransAtk, TransSus };
        if (effectIndex == 2) ids = { FiltType, Cutoff, Reso, Slope };
        if (effectIndex == 3) ids = { DistType, Drive };
        if (effectIndex == 4) ids = { Thresh, Ratio, CompAtk, CompRel };
        ids.push_back(FxOn + effectIndex);
        if (effectIndex > 0) ids.push_back(FxGain + effectIndex);
        return ids;
    }
    static std::vector<int> pageIds(int page)
    {
        if (page == 0) return { Attack, Decay, Gate, Reverse };
        return { HumVel, HumPitch, HumTime, HumPan, HumStart };
    }
    void copyEffects()
    {
        std::vector<int> ids;
        for (int i = 0; i < 5; ++i) for (int k : effectIds(i)) ids.push_back(k);
        proc.copySettings(selected, "todos los efectos", ids);
    }
    void copyAll()
    {
        std::vector<int> ids;
        for (int k = 0; k < numSettings; ++k) ids.push_back(k);
        proc.copySettings(selected, "todos los ajustes", ids, true);
    }
    void addPaste(juce::PopupMenu& m)
    {
        const auto& what = proc.clipboard.what;
        m.addItem(what.isEmpty() ? juce::String("Pegar") : "Pegar " + what, what.isNotEmpty(), false, [this]
        {
            proc.commit();
            mirror();
            for (int i = 0; i < numPads; ++i)
                if (i == selected || (multi & bit(i)) != 0) proc.pasteSettings(i);
            sync();          // pegar copia los valores tal cual
            proc.commit();   // un solo paso de Ctrl+Z
            refresh();
        });
    }
    void settingsMenu(juce::Component* target, const juce::String& group, std::vector<int> ids, bool envelope = false, int single = -1)
    {
        juce::PopupMenu m;
        if (single >= 0)
            m.addItem("Copiar " + juce::String(settings[single].label), [this, single] { proc.copySettings(selected, settings[single].label, { single }); });
        m.addItem("Copiar " + group, [this, group, ids, envelope] { proc.copySettings(selected, group, ids, envelope); });
        m.addItem("Copiar todos los efectos", [this] { copyEffects(); });
        m.addItem("Copiar todos los ajustes del pad", [this] { copyAll(); });
        m.addSeparator();
        addPaste(m);
        m.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(target));
    }
    juce::String padTitle(int pad) const
    {
        const auto& p = proc.pads[pad];
        if (p.name.isNotEmpty()) return p.name;
        return p.numLayers > 0 ? juce::File(p.layers[0].path).getFileNameWithoutExtension() : juce::String();
    }
    bool hasLayer() const { return layer >= 0 && layer < proc.pads[selected].numLayers; }
    void select(int pad)
    {
        mirror();
        multi = 0;
        if (pad != selected) { layer = 0; crossed = 0; }
        selected = pad;
        sync();
        refresh();
    }
    static int tabSwitch(int i) { return i == 0 ? FormaOn : i == 1 ? FxAllOn : HumOn; }
    void toggle(int id) { auto& v = proc.pads[selected].v[id]; v = v > 0.5f ? 0.0f : 1.0f; refresh(); }
    void changeListenerCallback(juce::ChangeBroadcaster*) override { sync(); refresh(); }
    int padAt(int x, int y) const
    {
        for (int i = 0; i < shownCells(); ++i) if (grid[i].getBounds().contains(x, y)) return i;
        return -1;
    }
    void highlight(int index)
    {
        for (int i = 0; i < numCells; ++i) { grid[i].over = i == index; grid[i].repaint(); }
    }
    // arrastrar un pad sobre otro los intercambia; pasar sobre A-D cambia de banco
    void dragPad(int cell, juce::Point<int> screen, bool dropped)
    {
        if (exporting) return;
        if (dragSource < 0) dragSource = padOf(cell);
        const auto pos = getLocalPoint(nullptr, screen);
        if (! dropped && ! getLocalBounds().contains(pos))   // fuera del plugin
        {
            const auto& p = proc.pads[dragSource];
            juce::StringArray files;
            for (int i = 0; i < p.numLayers; ++i)
                if (juce::File(p.layers[i].path).existsAsFile()) files.addIfNotAlreadyThere(p.layers[i].path);
            highlight(-1);
            dragSource = -1;
            exportFiles(files, &grid[cell]);
            return;
        }
        for (int i = 0; i < 4; ++i)
            if (! dropped && i != bank && banks[i].getBounds().contains(pos)) { bank = i; refresh(); }
        const int over = padAt(pos.x, pos.y);
        highlight(dropped ? -1 : over);
        if (! dropped) return;
        const int source = dragSource;
        dragSource = -1;
        if (over < 0 || padOf(over) == source) { bank = selected / padsPerBank; refresh(); return; }
        const int destination = padOf(over);
        mirror();
        if (grid[cell].copying)
        {
            proc.commit();
            proc.copyPad(source, destination);
            // sin color propio, el tono depende de la posicion: la copia se queda con el que se veia
            if (proc.pads[source].colour.load() == 0 && ui::defaultColour(source) != ui::defaultColour(destination))
                proc.pads[destination].colour = ui::defaultColour(source).getARGB();
        }
        else proc.swapPads(source, destination);
        layer = 0;
        multi = 0;
        selected = destination;
        sync();
        proc.commit();   // un solo paso de Ctrl+Z
        refresh();
    }
    void exportFiles(const juce::StringArray& files, juce::Component* source)
    {
        if (files.isEmpty()) return;
        exporting = true;
        const juce::Component::SafePointer<Editor> safe(this);
        // false: el destino copia el archivo, nunca mueve el original
        if (! juce::DragAndDropContainer::performExternalDragDropOfFiles(files, false, source,
                                                                         [safe] { if (safe != nullptr) safe->exporting = false; }))
            exporting = false;
    }
    void mouseDrag(const juce::MouseEvent& e) override   // arrastrar un numero de capa fuera del plugin
    {
        if (shortcutPanel != nullptr) return;
        if (exporting || e.mods.isPopupMenu()) return;
        const auto pos = e.getEventRelativeTo(this).getPosition();
        if (modPress)   // barrido sobre numeros de capa o efectos
        {
            if (dynamic_cast<juce::TextButton*>(e.eventComponent) == nullptr) return;
            for (int i = 0; i < proc.pads[selected].numLayers; ++i)
                if (chips[i].getBounds().contains(pos) && (layerMask() & (1u << i)) == 0) { layerMulti = layerMask() | (1u << i); refresh(); }
            for (int i = 0; i < 5; ++i)
                if (tab == 1 && fxTabs[i].getBounds().contains(pos) && (effectMask() & (1u << i)) == 0) { fxMulti = effectMask() | (1u << i); refresh(); }
            return;
        }
        if (getLocalBounds().contains(pos)) return;
        for (int i = 0; i < proc.pads[selected].numLayers; ++i)
        {
            if (e.eventComponent != &chips[i]) continue;
            const auto mask = (layerMask() & (1u << i)) != 0 ? layerMask() : 1u << i;
            juce::StringArray files;
            for (int k = 0; k < proc.pads[selected].numLayers; ++k)
                if ((mask & (1u << k)) != 0 && juce::File(proc.pads[selected].layers[k].path).existsAsFile())
                    files.addIfNotAlreadyThere(proc.pads[selected].layers[k].path);
            exportFiles(files, &chips[i]);
        }
    }
    void browse()
    {
        chooser = std::make_unique<juce::FileChooser>("Agregar muestras", juce::File(), proc.formats.getWildcardForAllFormats());
        chooser->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles
                                 | juce::FileBrowserComponent::canSelectMultipleItems,
            [this, pad = selected](const juce::FileChooser& c)
            {
                for (const auto& f : c.getResults()) proc.addSample(pad, f);
            });
    }
    void timerCallback() override
    {
        if (tabDown && ! juce::KeyPress::isKeyCurrentlyDown(juce::KeyPress::tabKey))   // TAB solo: pad siguiente
        {
            tabDown = false;
            if (! tabUsed && (padName.isBeingEdited() || pickerBox != nullptr))
                goToPad((selected + (tabBack ? numPads - 1 : 1)) % numPads);
        }
        const auto hits = proc.hits.exchange(0);
        if (tab == 1) graph.update();
        if (shownSkin != ui::skin) applySkin(ui::skin);   // cambiado desde otra ventana
        if (multi != 0) mirror();
        if (++ticks % 8 == 0 && ! juce::ModifierKeys::currentModifiers.isAnyMouseButtonDown() && ! padName.isBeingEdited())
        {
            proc.commit();   // paso para Ctrl+Z
        }
        if (proc.pads[selected].note.load() != shownNote || (proc.learnPad >= 0) != waiting) refresh();
        for (int i = 0; i < shownCells(); ++i)
        {
            const bool hit = (hits & bit(padOf(i))) != 0;
            if (! hit && grid[i].flash <= 0) continue;
            grid[i].flash = hit ? 1.0f : grid[i].flash - 0.12f;
            grid[i].repaint();
        }
    }
    bool effectActive(int i) const
    {
        const auto& v = proc.pads[selected].v;
        const auto on = [&](int id) { return std::abs(v[id].load() - settings[id].def) > 0.001f; };
        if (v[FxOn + i] < 0.5f) return false;
        if (on(FxGain + i)) return true;
        if (i == 3) return on(DistType);
        if (i == 2) return on(FiltType);
        if (i == 0) {
            for (int b = 0; b < 6; ++b) if (on(EqGain + b)) return true;
            return false;
        }
        if (i == 1) return on(TransAtk) || on(TransSus);
        return on(Thresh);
    }
    void layoutLower()
    {
        const auto row = [](juce::OwnedArray<ui::Knob>& group, juce::Rectangle<int> r)
        {
            const int w = juce::jmin(104, r.getWidth() / juce::jmax(1, group.size()));
            r = r.withSizeKeepingCentre(w * group.size(), r.getHeight());
            for (auto* k : group) k->setBounds(r.removeFromLeft(w));
        };
        row(pages[0], { 482, 584, 208, 120 });
        row(pages[1], { 456, 480, 520, 130 });
        for (auto& group : effects) row(group, { 456, 622, 520, 100 });
        for (auto* group : { &pages[0], &pages[1], &effects[0], &effects[1], &effects[2], &effects[3], &effects[4] })
            for (auto* k : *group) k->setTopLeftPosition(k->getX() + extra(), k->getY());
        const bool eq = tab == 1 && effect == 0;   // el EQ no tiene perillas: usa todo el alto
        graph.setBounds(456 + extra(), tab == 1 ? 470 : 438, 520, eq ? 246 : tab == 1 ? 146 : 124);
    }

    void refresh()
    {
        mirror();
        const auto& p = proc.pads[selected];
        const auto colour = ui::padColour(proc, selected);
        layer = juce::jlimit(0, juce::jmax(0, p.numLayers - 1), layer);
        if (layerPad != selected) { layerMulti = 0; layerPad = selected; }
        layerMulti &= (1u << p.numLayers) - 1u;

        for (int i = 0; i < 4; ++i)
            banks[i].setToggleState(dual ? i / 2 == bank / 2 : i == bank, juce::dontSendNotification);
        for (int i = 0; i < numCells; ++i)
        {
            auto& b = grid[i];
            b.setVisible(i < shownCells());
            if (i >= shownCells()) continue;
            b.pad = padOf(i);
            b.layers = proc.pads[b.pad].numLayers;
            b.name = padTitle(b.pad);
            b.selected = b.pad == selected || (multi & bit(b.pad)) != 0;
            b.tint = ui::padColour(proc, b.pad);
            b.note = proc.pads[b.pad].note.load();
            b.repaint();
        }
        for (int i = 0; i < maxLayers; ++i)
        {
            chips[i].setVisible(i < p.numLayers);
            chips[i].setButtonText((crossed & (1u << i)) != 0 ? juce::String::fromUTF8("\xc3\x97") : juce::String(i + 1));
            chips[i].setToggleState((layerMask() & (1u << i)) != 0, juce::dontSendNotification);
            chips[i].setColour(juce::TextButton::buttonOnColourId, colour);
            chips[i].setColour(juce::TextButton::textColourOnId, juce::Colour(colour.getPerceivedBrightness() > 0.5f ? 0xff121212 : 0xffffffff));
        }
        for (int i = 0; i < 3; ++i)
        {
            tabs[i].setToggleState(i == tab, juce::dontSendNotification);
            tabs[i].setAlpha(p.v[tabSwitch(i)] > 0.5f ? 1.0f : 0.4f);
        }
        for (int i = 0; i < 5; ++i)
        {
            fxTabs[i].setVisible(tab == 1);
            fxTabs[i].setToggleState((effectMask() & (1u << i)) != 0, juce::dontSendNotification);
            fxTabs[i].setColour(juce::TextButton::buttonOnColourId, colour);
            fxTabs[i].setColour(juce::TextButton::textColourOffId, effectActive(i) ? colour : ui::dim);
            fxTabs[i].setAlpha(p.v[FxAllOn] > 0.5f && p.v[FxOn + i] > 0.5f ? 1.0f : 0.4f);
            for (auto* k : effects[i]) { k->setVisible(tab == 1 && i == effect); k->refresh(); }
        }
        for (int i = 0; i < 2; ++i)
            for (auto* k : pages[i]) { k->setVisible(tab == i * 2); k->refresh(); k->setAlpha(p.v[tabSwitch(i * 2)] > 0.5f ? 1.0f : 0.4f); }
        reverse.setAlpha(p.v[FormaOn] > 0.5f ? 1.0f : 0.4f);
        gate.setAlpha(p.v[FormaOn] > 0.5f ? 1.0f : 0.4f);
        for (auto& group : effects)
            for (auto* k : group) k->setAlpha(p.v[FxAllOn] > 0.5f ? 1.0f : 0.4f);
        for (auto* k : quick) k->refresh();

        static const ui::Graph::Kind kinds[5] = { ui::Graph::Eq, ui::Graph::Transient, ui::Graph::Filter,
                                                  ui::Graph::Distortion, ui::Graph::Comp };
        graph.kind = tab == 1 ? kinds[effect] : ui::Graph::Shape;
        graph.setVisible(tab != 2);
        gate.setVisible(tab == 0);
        reverse.setVisible(tab == 0);
        proc.scopePad = selected;
        if (! padName.isBeingEdited())
            padName.setText(padTitle(selected).isNotEmpty() ? padTitle(selected) : "Pad " + juce::String(selected + 1), juce::dontSendNotification);
        layoutLower();

        gate.setToggleState(p.v[Gate] > 0.5f, juce::dontSendNotification);
        reverse.setToggleState(p.v[Reverse] > 0.5f, juce::dontSendNotification);
        mode.setSelectedItemIndex(juce::roundToInt(p.v[Mode].load()), juce::dontSendNotification);
        shownNote = p.note.load();
        waiting = proc.learnPad >= 0;
        output.number = juce::String(juce::roundToInt(p.v[Out].load()) + 1);
        output.setTooltip("Stereo " + output.number);
        output.repaint();
        noteButton.setTooltip("Nota MIDI: " + juce::MidiMessage::getMidiNoteName(shownNote, true, true, 3));
        learn.setTooltip(waiting ? "Toca una nota..." : "Detectar MIDI");
        learn.setToggleState(waiting, juce::dontSendNotification);
        colourButton.tint = colour;
        colourButton.repaint();
        velocity.setEnabled(hasLayer());
        split.setEnabled(p.numLayers > 1);
        velocity.setMinAndMaxValues(hasLayer() ? p.layers[layer].velLo.load() : 1, hasLayer() ? p.layers[layer].velHi.load() : 127,
                                    juce::dontSendNotification);
        velocity.setColour(juce::Slider::thumbColourId, colour);
        mono.setEnabled(hasLayer());
        invert.setEnabled(hasLayer());
        mono.setToggleState(hasLayer() && p.layers[layer].mono.load(), juce::dontSendNotification);
        invert.setToggleState(hasLayer() && p.layers[layer].invert.load(), juce::dontSendNotification);
        remove.setEnabled(hasLayer());
        layerVol.setEnabled(hasLayer());
        layerPitch.setEnabled(hasLayer());
        layerPan.setEnabled(hasLayer());
        layerPan.setValue(hasLayer() ? p.layers[layer].pan.load() : 0.0f, juce::dontSendNotification);
        layerVol.setValue(hasLayer() ? p.layers[layer].vol.load() : 0.0f, juce::dontSendNotification);
        layerPitch.setValue(hasLayer() ? p.layers[layer].pitch.load() : 0.0f, juce::dontSendNotification);
        master.setValue(proc.master.load(), juce::dontSendNotification);
        if (! presetLabel.isBeingEdited())
            presetLabel.setText((proc.presetName.isNotEmpty() ? proc.presetName : juce::String("Default")).toUpperCase(), juce::dontSendNotification);
        wave.repaint();
        graph.repaint();
        repaint();
    }
};
