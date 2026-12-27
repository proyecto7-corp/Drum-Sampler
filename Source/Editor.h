// Interfaz de PadForge. Se incluye desde Plugin.cpp.
#pragma once

namespace ui
{
const juce::Colour bg { 0xff0f1222 }, card { 0xff1a1f35 }, well { 0xff12162a }, line { 0xff2c3354 },
                   text { 0xffe8ebff }, dim { 0xff8a91b8 }, accent { 0xff35d6c3 };

inline juce::Colour padColour(int pad)
{
    static const juce::Colour c[4] = { juce::Colour(0xff35d6c3), juce::Colour(0xff8b7bff),
                                       juce::Colour(0xffff6fa5), juce::Colour(0xff6fd06a) };
    return c[(pad / 4) % 4];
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
    Look()
    {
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
        g.setColour(well.brighter(0.15f));
        g.fillEllipse(juce::Rectangle<float>(radius * 1.3f, radius * 1.3f).withCentre(c));
        g.setColour(text);
        g.drawLine({ c.getPointOnCircumference(radius * 0.2f, angle), c.getPointOnCircumference(radius * 0.6f, angle) }, 2.5f);
    }
};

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
        slider.textFromValueFunction = [names, step = s.step](double v)
        {
            if (! names.isEmpty()) return names[juce::roundToInt(v)];
            return juce::String(std::abs(v) < 0.0005 ? 0.0 : v, step >= 1.0f ? 0 : step >= 0.1f ? 1 : 2);
        };
        slider.setRange(s.min, s.max, s.step);
        if (id == Cutoff || id == CompAtk || id == CompRel) slider.setSkewFactorFromMidPoint(std::sqrt(s.min * s.max));
        slider.setDoubleClickReturnValue(true, s.def);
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
        slider.setColour(juce::Slider::thumbColourId, padColour(selected));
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
    juce::Slider slider;
    juce::Label label;
};

struct PadButton : public juce::Component
{
    int pad = 0, layers = 0;
    bool selected = false, over = false;
    float flash = 0;
    juce::String name;
    std::function<void()> onHit, onMenu;

    void mouseDown(const juce::MouseEvent& e) override { if (e.mods.isPopupMenu()) onMenu(); else onHit(); }
    void paint(juce::Graphics& g) override
    {
        const auto r = getLocalBounds().toFloat().reduced(3.0f);
        const auto colour = padColour(pad);
        g.setColour((layers > 0 ? card.interpolatedWith(colour, 0.22f) : well).interpolatedWith(colour, flash * 0.7f));
        g.fillRoundedRectangle(r, 9.0f);
        g.setColour(selected || over ? colour : line);
        g.drawRoundedRectangle(r, 9.0f, selected || over ? 2.5f : 1.0f);

        auto inner = getLocalBounds().reduced(10, 8);
        g.setFont(font(11.0f));
        g.setColour(dim);
        g.drawText(juce::String(pad + 1), inner, juce::Justification::topLeft);
        g.drawText(juce::MidiMessage::getMidiNoteName(firstNote + pad, true, true, 3), inner, juce::Justification::topRight);
        g.setFont(font(13.0f, true));
        g.setColour(layers > 0 ? text : line.brighter(0.4f));
        g.drawFittedText(layers > 0 ? name : "+", inner.reduced(0, 14), juce::Justification::centred, 2);
        g.setColour(colour);
        for (int i = 0; i < juce::jmin(layers, 16); ++i)   // un punto por capa
            g.fillEllipse((float) inner.getX() + i * 5.0f, (float) inner.getBottom() - 4.0f, 3.5f, 3.5f);
    }
};

// Forma de onda con marcadores de inicio y final que se arrastran
struct Wave : public juce::Component
{
    Wave(Processor& p, const int& sel, const int& lay) : proc(p), selected(sel), layer(lay) {}
    Processor& proc;
    const int &selected, &layer;
    std::function<void()> onEdit;
    int dragging = -1;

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
        const float from = p.v[Start].load() * w, to = p.v[End].load() * w;
        const float mid = getHeight() * 0.5f, h = getHeight() * 0.44f;
        for (int x = 0; x < w; ++x)
        {
            const int a = (int) ((juce::int64) x * len / w);
            const auto range = data.findMinMax(0, a, juce::jmin(len - a, juce::jmax(1, len / w)));
            g.setColour(x >= from && x <= to ? padColour(selected) : line);
            g.drawVerticalLine(x, mid - range.getEnd() * h, mid - range.getStart() * h + 1.0f);
        }
        for (int i = 0; i < 2; ++i)
        {
            const float x = juce::jlimit(1.0f, w - 2.0f, i == 0 ? from : to);
            g.setColour(text);
            g.fillRect(x - 0.5f, 0.0f, 1.5f, (float) getHeight());
            const juce::Rectangle<float> tab(i == 0 ? x : x - 16.0f, getHeight() - 18.0f, 16.0f, 16.0f);
            g.fillRoundedRectangle(tab, 3.0f);
            g.setColour(bg);
            g.drawText(i == 0 ? "S" : "E", tab, juce::Justification::centred);
        }
        g.setColour(text);
        g.drawText(juce::File(l.path).getFileName(), getLocalBounds().reduced(8), juce::Justification::topLeft);
    }
    void mouseDown(const juce::MouseEvent& e) override
    {
        const auto& v = proc.pads[selected].v;
        const float x = e.position.x / getWidth();
        dragging = std::abs(x - v[Start].load()) <= std::abs(x - v[End].load()) ? Start : End;
        mouseDrag(e);
    }
    void mouseDrag(const juce::MouseEvent& e) override
    {
        if (dragging < 0) return;
        auto& v = proc.pads[selected].v;
        const float x = juce::jlimit(0.0f, 1.0f, e.position.x / getWidth());
        v[dragging] = dragging == Start ? juce::jmin(x, v[End].load()) : juce::jmax(x, v[Start].load());
        onEdit();
    }
};

// Grafica del efecto o de la envolvente seleccionada
struct Graph : public juce::Component
{
    enum Kind { Envelope, Distortion, Filter, Eq, Transient, Comp };
    Graph(Processor& p, const int& sel) : proc(p), selected(sel) {}
    Processor& proc;
    const int& selected;
    Kind kind = Envelope;

    // respuesta del efecto a una senal de prueba, medida con el mismo codigo que suena
    float response(float freq) const
    {
        Pad probe;
        const auto& v = proc.pads[selected].v;
        const int first = kind == Filter ? FiltType : EqLow, last = kind == Filter ? Reso : EqHigh;
        for (int k = first; k <= last; ++k) probe.v[k] = v[k].load();
        PadFx fx;
        float left[1024] {}, right[1024] {};
        left[0] = 1.0f;
        float* ch[2] = { left, right };
        fx.process(probe, ch, 1024, 44100.0);
        double re = 0, im = 0;
        for (int n = 0; n < 1024; ++n)
        {
            const double a = juce::MathConstants<double>::twoPi * freq * n / 44100.0;
            re += left[n] * std::cos(a);
            im -= left[n] * std::sin(a);
        }
        return juce::Decibels::gainToDecibels((float) std::sqrt(re * re + im * im));
    }

    void paint(juce::Graphics& g) override
    {
        panel(g, getLocalBounds(), well);
        const auto r = getLocalBounds().toFloat().reduced(8.0f);
        const auto& v = proc.pads[selected].v;
        g.setColour(line);
        for (int i = 1; i < 4; ++i)
        {
            g.drawHorizontalLine((int) (r.getY() + r.getHeight() * i / 4), r.getX(), r.getRight());
            g.drawVerticalLine((int) (r.getX() + r.getWidth() * i / 4), r.getY(), r.getBottom());
        }
        juce::Path path;
        const int points = 90;
        for (int i = 0; i <= points; ++i)
        {
            const float t = (float) i / points;
            float y = 0;   // 0 abajo, 1 arriba
            if (kind == Filter || kind == Eq)
                y = 0.5f + response(30.0f * std::pow(600.0f, t)) / 48.0f;
            else if (kind == Distortion)
            {
                const int type = juce::roundToInt(v[DistType].load());
                const float drive = juce::Decibels::decibelsToGain(v[Drive].load());
                const float x = (t * 2 - 1) * (type == 0 ? 1.0f : drive);
                const float out = type == 1 ? std::tanh(x) : type == 2 ? juce::jlimit(-1.0f, 1.0f, x) : type == 3 ? std::sin(x) : x;
                y = 0.5f + out * 0.45f;
            }
            else if (kind == Comp)
            {
                const float in = -48 + 48 * t, over = juce::jmax(0.0f, in - v[Thresh].load());
                const float out = in - over * (1 - 1 / v[Ratio].load()) + v[Makeup].load();
                y = (out + 48) / 60.0f;
            }
            else   // envolvente y transient: dibujo orientativo
            {
                const float attack = kind == Envelope ? 0.02f + v[Attack].load() / 2 * 0.4f : 0.08f;
                const float release = kind == Envelope ? 0.02f + v[Release].load() / 4 * 0.4f : 0.0f;
                if (kind == Envelope)
                    y = t < attack ? t / attack * 0.85f : t > 1 - release ? (1 - t) / release * 0.85f : 0.85f;
                else
                {
                    const float base = t < attack ? t / attack : std::exp(-(t - attack) * 4.0f);
                    const float shape = t < 0.2f ? v[TransAtk].load() : v[TransSus].load();
                    y = base * 0.6f * std::pow(2.0f, shape * 0.7f);
                }
            }
            const float px = r.getX() + t * r.getWidth(), py = r.getBottom() - juce::jlimit(0.0f, 1.0f, y) * r.getHeight();
            if (i == 0) path.startNewSubPath(px, py); else path.lineTo(px, py);
        }
        g.setColour(padColour(selected));
        g.strokePath(path, juce::PathStrokeType(2.5f));
    }
};
}

class Editor : public juce::AudioProcessorEditor,
               public juce::FileDragAndDropTarget,
               private juce::ChangeListener,
               private juce::Timer
{
public:
    explicit Editor(Processor& p) : AudioProcessorEditor(p), proc(p), wave(p, selected, layer), graph(p, selected)
    {
        setLookAndFeel(&look);
        for (int i = 0; i < 4; ++i)
        {
            banks[i].setButtonText(juce::String::charToString((juce::juce_wchar) ('A' + i)));
            banks[i].onClick = [this, i] { bank = i; select(i * padsPerBank + selected % padsPerBank); };
            addAndMakeVisible(banks[i]);
        }
        for (int i = 0; i < padsPerBank; ++i)
        {
            grid[i].onHit = [this, i]
            {
                select(bank * padsPerBank + i);
                proc.uiTriggers.fetch_or(juce::uint64(1) << selected);
            };
            grid[i].onMenu = [this, i]
            {
                select(bank * padsPerBank + i);
                juce::PopupMenu m;
                m.addItem("Agregar muestras...", [this] { browse(); });
                m.addItem("Vaciar pad", [this] { proc.clearPad(selected); });
                m.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(grid[i]));
            };
            addAndMakeVisible(grid[i]);
        }

        // ids: 0 Volume, 1 Pan, 2 Pitch, 3 Choke
        for (int id : { (int) Volume, (int) Pan, (int) Pitch, (int) Choke }) addKnob(quick, id);
        for (int id : { (int) Attack, (int) Release }) addKnob(pages[0], id);
        for (int id : { (int) HumVel, (int) HumPitch, (int) HumTime, (int) HumPan, (int) HumStart }) addKnob(pages[1], id);
        for (int id : { (int) DistType, (int) Drive }) addKnob(effects[0], id);
        for (int id : { (int) FiltType, (int) Cutoff, (int) Reso }) addKnob(effects[1], id);
        for (int id : { (int) EqLow, (int) EqLowMid, (int) EqHighMid, (int) EqHigh }) addKnob(effects[2], id);
        for (int id : { (int) TransAtk, (int) TransSus }) addKnob(effects[3], id);
        for (int id : { (int) Thresh, (int) Ratio, (int) CompAtk, (int) CompRel, (int) Makeup }) addKnob(effects[4], id);

        const char* tabNames[3] = { "Forma", "Humanizar", "Efectos" };
        for (int i = 0; i < 3; ++i)
        {
            tabs[i].setButtonText(tabNames[i]);
            tabs[i].onClick = [this, i] { showTab(i); };
            addAndMakeVisible(tabs[i]);
        }
        const char* fxNames[5] = { "Distorsion", "Filtro", "EQ", "Transient", "Compresor" };
        for (int i = 0; i < 5; ++i)
        {
            fxTabs[i].setButtonText(fxNames[i]);
            fxTabs[i].onClick = [this, i] { effect = i; refresh(); };
            addChildComponent(fxTabs[i]);
        }

        gate.onClick = [this] { toggle(Gate); };
        reverse.onClick = [this] { toggle(Reverse); };
        mode.addItemList({ "All Tight", "Round Robin", "Random" }, 1);
        mode.onChange = [this] { proc.pads[selected].v[Mode] = (float) mode.getSelectedItemIndex(); };
        for (int i = 0; i < maxLayers; ++i)
        {
            chips[i].setButtonText(juce::String(i + 1));
            chips[i].onClick = [this, i] { layer = i; refresh(); };
            addChildComponent(chips[i]);
        }
        add.onClick = [this] { browse(); };
        remove.onClick = [this] { proc.removeLayer(selected, layer); };
        for (auto* c : std::initializer_list<juce::Component*> { &wave, &graph, &gate, &reverse, &mode, &add, &remove,
                                                                &layerVol, &layerPitch, &master })
            addAndMakeVisible(c);
        wave.onEdit = [this] { wave.repaint(); };

        layerVol.setRange(-48, 12, 0.1);
        layerVol.setTextValueSuffix(" dB");
        layerVol.onValueChange = [this] { if (hasLayer()) proc.pads[selected].layers[layer].vol = (float) layerVol.getValue(); };
        layerPitch.setRange(-24, 24, 0.01);
        layerPitch.setTextValueSuffix(" st");
        layerPitch.onValueChange = [this] { if (hasLayer()) proc.pads[selected].layers[layer].pitch = (float) layerPitch.getValue(); };
        master.setRange(-48, 12, 0.1);
        master.setTextValueSuffix(" dB");
        master.onValueChange = [this] { proc.master = (float) master.getValue(); };

        proc.changed.addChangeListener(this);
        setSize(1000, 700);
        refresh();
        startTimerHz(30);
    }
    ~Editor() override { proc.changed.removeChangeListener(this); setLookAndFeel(nullptr); }

    // 0 forma, 1 humanizar, 2 efectos
    void showTab(int index) { tab = index; refresh(); }
    void showEffect(int index) { effect = index; refresh(); }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(ui::bg);
        ui::panel(g, { 12, 10, 976, 48 });
        g.setFont(ui::font(22.0f, true));
        g.setColour(ui::text);
        g.drawText("Pad", 26, 10, 60, 48, juce::Justification::centredLeft);
        g.setColour(ui::accent);
        g.drawText("Forge", 64, 10, 90, 48, juce::Justification::centredLeft);
        g.setFont(ui::font(12.0f));
        g.setColour(ui::dim);
        g.drawText("BANCO", 160, 10, 60, 48, juce::Justification::centredLeft);
        g.drawText("MASTER", 700, 10, 60, 48, juce::Justification::centredRight);
        g.setFont(ui::font(16.0f, true));
        g.setColour(ui::padColour(selected));
        g.drawText("PAD " + juce::String(selected + 1), 420, 10, 250, 48, juce::Justification::centred);

        ui::panel(g, { 12, 500, 420, 188 });
        ui::panel(g, { 444, 68, 544, 310 });
        ui::panel(g, { 444, 388, 544, 300 });
        g.setFont(ui::font(12.0f));
        g.setColour(ui::dim);
        g.drawText("Volumen capa", 456, 340, 90, 26, juce::Justification::centredLeft);
        g.drawText("Tono capa", 724, 340, 70, 26, juce::Justification::centredLeft);
        if (tab == 1)
            g.drawFittedText("Variacion aleatoria en cada golpe. En 0 suena siempre igual.",
                             { 456, 640, 520, 30 }, juce::Justification::centred, 1);
    }

    void resized() override
    {
        for (int i = 0; i < 4; ++i) banks[i].setBounds(214 + i * 40, 20, 36, 28);
        master.setBounds(766, 20, 210, 28);
        for (int i = 0; i < padsPerBank; ++i)   // pad 1 abajo a la izquierda, estilo MPC
            grid[i].setBounds(12 + (i % 4) * 105, 68 + (3 - i / 4) * 105, 105, 105);

        for (int i = 0; i < quick.size(); ++i) quick[i]->setBounds(20 + i * 101, 508, 100, 116);
        gate.setBounds(60, 640, 150, 32);
        reverse.setBounds(232, 640, 150, 32);

        mode.setBounds(456, 78, 130, 28);
        add.setBounds(786, 78, 92, 28);
        remove.setBounds(884, 78, 92, 28);
        for (int i = 0; i < maxLayers; ++i) chips[i].setBounds(456 + i * 32, 114, 30, 24);
        wave.setBounds(456, 146, 520, 184);
        layerVol.setBounds(546, 340, 164, 26);
        layerPitch.setBounds(794, 340, 182, 26);

        for (int i = 0; i < 3; ++i) tabs[i].setBounds(456 + i * 174, 398, 172, 30);
        for (int i = 0; i < 5; ++i) fxTabs[i].setBounds(456 + i * 104, 436, 102, 26);
        layoutLower();
    }

    bool isInterestedInFileDrag(const juce::StringArray&) override { return true; }
    void fileDragMove(const juce::StringArray&, int x, int y) override { highlight(padAt(x, y)); }
    void fileDragExit(const juce::StringArray&) override { highlight(-1); }
    void filesDropped(const juce::StringArray& files, int x, int y) override
    {
        const int target = padAt(x, y);
        highlight(-1);
        if (target >= 0) select(bank * padsPerBank + target);
        for (const auto& f : files) proc.addSample(selected, juce::File(f));   // todas como capas del pad
    }

private:
    Processor& proc;
    ui::Look look;
    int bank = 0, selected = 0, layer = 0, tab = 0, effect = 0;
    ui::Wave wave;
    ui::Graph graph;
    ui::PadButton grid[padsPerBank];
    juce::TextButton banks[4], tabs[3], fxTabs[5], chips[maxLayers],
                     gate { "Modo gate" }, reverse { "Reverse" }, add { "+ Muestra" }, remove { "Quitar capa" };
    juce::ComboBox mode;
    juce::Slider master { juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight },
                 layerVol { juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight },
                 layerPitch { juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight };
    juce::OwnedArray<ui::Knob> quick, pages[2], effects[5];
    std::unique_ptr<juce::FileChooser> chooser;

    void addKnob(juce::OwnedArray<ui::Knob>& group, int id)
    {
        addChildComponent(group.add(new ui::Knob(proc, selected, id, [this] { refresh(); })));
        group.getLast()->setVisible(&group == &quick);
    }
    bool hasLayer() const { return layer >= 0 && layer < proc.pads[selected].numLayers; }
    void select(int pad) { if (pad != selected) layer = 0; selected = pad; refresh(); }
    void toggle(int id) { auto& v = proc.pads[selected].v[id]; v = v > 0.5f ? 0.0f : 1.0f; refresh(); }
    void changeListenerCallback(juce::ChangeBroadcaster*) override { refresh(); }
    int padAt(int x, int y) const
    {
        for (int i = 0; i < padsPerBank; ++i) if (grid[i].getBounds().contains(x, y)) return i;
        return -1;
    }
    void highlight(int index)
    {
        for (int i = 0; i < padsPerBank; ++i) { grid[i].over = i == index; grid[i].repaint(); }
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
        const auto hits = proc.hits.exchange(0);
        for (int i = 0; i < padsPerBank; ++i)
        {
            const bool hit = (hits & (juce::uint64(1) << (bank * padsPerBank + i))) != 0;
            if (! hit && grid[i].flash <= 0) continue;
            grid[i].flash = hit ? 1.0f : grid[i].flash - 0.12f;
            grid[i].repaint();
        }
    }
    bool effectActive(int i) const
    {
        const auto& v = proc.pads[selected].v;
        const auto on = [&](int id) { return std::abs(v[id].load() - settings[id].def) > 0.001f; };
        if (i == 0) return on(DistType);
        if (i == 1) return on(FiltType);
        if (i == 2) return on(EqLow) || on(EqLowMid) || on(EqHighMid) || on(EqHigh);
        if (i == 3) return on(TransAtk) || on(TransSus);
        return on(Thresh) || on(Makeup);
    }
    void layoutLower()
    {
        const auto row = [](juce::OwnedArray<ui::Knob>& group, juce::Rectangle<int> r)
        {
            const int w = juce::jmin(104, r.getWidth() / juce::jmax(1, group.size()));
            r = r.withSizeKeepingCentre(w * group.size(), r.getHeight());
            for (auto* k : group) k->setBounds(r.removeFromLeft(w));
        };
        row(pages[0], { 456, 570, 520, 108 });
        row(pages[1], { 456, 480, 520, 130 });
        for (auto& group : effects) row(group, { 456, 580, 520, 100 });
        graph.setBounds(456, tab == 2 ? 470 : 438, 520, tab == 2 ? 102 : 124);
    }

    void refresh()
    {
        const auto& p = proc.pads[selected];
        const auto colour = ui::padColour(selected);
        layer = juce::jlimit(0, juce::jmax(0, p.numLayers - 1), layer);

        for (int i = 0; i < 4; ++i) banks[i].setToggleState(i == bank, juce::dontSendNotification);
        for (int i = 0; i < padsPerBank; ++i)
        {
            auto& b = grid[i];
            b.pad = bank * padsPerBank + i;
            b.layers = proc.pads[b.pad].numLayers;
            b.name = b.layers > 0 ? juce::File(proc.pads[b.pad].layers[0].path).getFileNameWithoutExtension() : juce::String();
            b.selected = b.pad == selected;
            b.repaint();
        }
        for (int i = 0; i < maxLayers; ++i)
        {
            chips[i].setVisible(i < p.numLayers);
            chips[i].setToggleState(i == layer, juce::dontSendNotification);
            chips[i].setColour(juce::TextButton::buttonOnColourId, colour);
        }
        for (int i = 0; i < 3; ++i) tabs[i].setToggleState(i == tab, juce::dontSendNotification);
        for (int i = 0; i < 5; ++i)
        {
            fxTabs[i].setVisible(tab == 2);
            fxTabs[i].setToggleState(i == effect, juce::dontSendNotification);
            fxTabs[i].setColour(juce::TextButton::buttonOnColourId, colour);
            fxTabs[i].setColour(juce::TextButton::textColourOffId, effectActive(i) ? colour : ui::dim);
            for (auto* k : effects[i]) { k->setVisible(tab == 2 && i == effect); k->refresh(); }
        }
        for (int i = 0; i < 2; ++i)
            for (auto* k : pages[i]) { k->setVisible(tab == i); k->refresh(); }
        for (auto* k : quick) k->refresh();

        static const ui::Graph::Kind kinds[5] = { ui::Graph::Distortion, ui::Graph::Filter, ui::Graph::Eq,
                                                  ui::Graph::Transient, ui::Graph::Comp };
        graph.kind = tab == 2 ? kinds[effect] : ui::Graph::Envelope;
        graph.setVisible(tab != 1);
        layoutLower();

        gate.setToggleState(p.v[Gate] > 0.5f, juce::dontSendNotification);
        reverse.setToggleState(p.v[Reverse] > 0.5f, juce::dontSendNotification);
        mode.setSelectedItemIndex(juce::roundToInt(p.v[Mode].load()), juce::dontSendNotification);
        remove.setEnabled(hasLayer());
        layerVol.setEnabled(hasLayer());
        layerPitch.setEnabled(hasLayer());
        layerVol.setValue(hasLayer() ? p.layers[layer].vol.load() : 0.0f, juce::dontSendNotification);
        layerPitch.setValue(hasLayer() ? p.layers[layer].pitch.load() : 0.0f, juce::dontSendNotification);
        master.setValue(proc.master.load(), juce::dontSendNotification);
        wave.repaint();
        graph.repaint();
        repaint();
    }
};
