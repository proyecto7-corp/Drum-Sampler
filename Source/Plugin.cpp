// PadForge: sampler de percusion de 64 pads (VST3).
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_gui_basics/juce_gui_basics.h>

constexpr int numPads = 64, padsPerBank = 16, firstNote = 36, maxVoices = 128, maxLayers = 16, chunk = 512;
constexpr float pi = juce::MathConstants<float>::pi;

struct Sample : public juce::ReferenceCountedObject
{
    using Ptr = juce::ReferenceCountedObjectPtr<Sample>;
    juce::AudioBuffer<float> data;
    double rate = 44100.0;
};

struct Setting { const char* id; const char* label; float min, max, def, step; };
enum {
    Volume, Pan, Pitch, Attack, Release, Start, End, Choke, Gate, Reverse, Mode,
    HumVel, HumPitch, HumTime, HumPan, HumStart,
    FiltType, Cutoff, Reso, DistType, Drive,
    EqLow, EqLowMid, EqHighMid, EqHigh,
    Thresh, Ratio, CompAtk, CompRel, Makeup, TransAtk, TransSus,
    numSettings };
static const Setting settings[numSettings] = {
    { "vol", "Volumen (dB)", -48, 12, 0, 0.1f },   { "pan", "Paneo", -1, 1, 0, 0.01f },
    { "pitch", "Tono (st)", -24, 24, 0, 0.01f },   { "atk", "Ataque (s)", 0, 2, 0, 0.001f },
    { "rel", "Release (s)", 0.005f, 4, 0.05f, 0.001f }, { "start", "Inicio", 0, 1, 0, 0.001f },
    { "end", "Final", 0, 1, 1, 0.001f },           { "choke", "Grupo corte", 0, 8, 0, 1 },
    { "gate", "Modo gate", 0, 1, 0, 1 },           { "rev", "Reverse", 0, 1, 0, 1 },
    { "mode", "Modo capas", 0, 2, 0, 1 },
    { "hvel", "Velocity", 0, 1, 0, 0.01f },        { "hpitch", "Pitch", 0, 1, 0, 0.01f },
    { "htime", "Time", 0, 1, 0, 0.01f },           { "hpan", "Pan", 0, 1, 0, 0.01f },
    { "hstart", "S Start", 0, 1, 0, 0.01f },
    { "ftype", "Filtro", 0, 3, 0, 1 },             { "cut", "Corte (Hz)", 40, 20000, 20000, 1 },
    { "res", "Resonancia", 0.5f, 8, 0.707f, 0.001f },
    { "dtype", "Distorsion", 0, 3, 0, 1 },         { "drive", "Drive (dB)", 0, 36, 12, 0.1f },
    { "eq1", "EQ 100 Hz", -18, 18, 0, 0.1f },      { "eq2", "EQ 500 Hz", -18, 18, 0, 0.1f },
    { "eq3", "EQ 2.5 kHz", -18, 18, 0, 0.1f },     { "eq4", "EQ 8 kHz", -18, 18, 0, 0.1f },
    { "thr", "Umbral (dB)", -48, 0, 0, 0.1f },     { "ratio", "Ratio", 1, 20, 4, 0.1f },
    { "catk", "Comp atk (ms)", 0.1f, 100, 10, 0.1f }, { "crel", "Comp rel (ms)", 10, 1000, 100, 1 },
    { "makeup", "Makeup (dB)", 0, 24, 0, 0.1f },
    { "tatk", "Trans. ataque", -1, 1, 0, 0.01f },  { "tsus", "Trans. sustain", -1, 1, 0, 0.01f } };

struct Layer
{
    Sample::Ptr sample;            // nullptr si el archivo no se encontro
    juce::String path;
    std::atomic<float> vol { 0 }, pitch { 0 };
    void copyFrom(const Layer& o) { sample = o.sample; path = o.path; vol = o.vol.load(); pitch = o.pitch.load(); }
};

struct Pad
{
    std::atomic<float> v[numSettings];
    Layer layers[maxLayers];       // protegido por Processor::lock
    int numLayers = 0, next = 0, last = -1;
    Pad() { reset(); }
    void reset() { for (int i = 0; i < numSettings; ++i) v[i] = settings[i].def; }
};

struct Voice
{
    Sample::Ptr sample;
    int pad = -1, layer = 0, delay = 0;
    double pos = 0;
    float velocity = 0, env = 0, pitchOffset = 0, panOffset = 0, startOffset = 0;
    bool releasing = false;
    float killStep = 0;   // > 0 cuando otro golpe corta la voz
    bool active() const { return pad >= 0; }
    void stop() { pad = -1; sample = nullptr; }  // la memoria la libera Processor::purge
};

// Cadena de efectos de un pad: distorsion > filtro > EQ > transient > compresor
struct PadFx
{
    struct Biquad
    {
        float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1[2] {}, z2[2] {};
        float tick(float x, int c)
        {
            const float y = b0 * x + z1[c];
            z1[c] = b1 * x - a1 * y + z2[c];
            z2[c] = b2 * x - a2 * y;
            return y;
        }
        void peak(double freq, double rate, float db)
        {
            const float A = std::pow(10.0f, db / 40.0f), w = 2.0f * pi * (float) juce::jmin(freq, rate * 0.45) / (float) rate;
            const float al = std::sin(w) / 1.8f, c = std::cos(w), a0 = 1.0f + al / A;
            b0 = (1.0f + al * A) / a0; b1 = a1 = -2.0f * c / a0; b2 = (1.0f - al * A) / a0; a2 = (1.0f - al / A) / a0;
        }
    };
    Biquad eq[4];
    float ic1[2] {}, ic2[2] {}, comp = 0, fast = 0, slow = 0, tail = 0;
    int remaining = 0;   // muestras de cola que faltan por procesar

    void reset() { *this = PadFx(); }

    static float coef(float ms, double rate) { return std::exp(-1.0f / (0.001f * ms * (float) rate)); }
    static void follow(float& env, float x, float up, float down) { env = x + (x > env ? up : down) * (env - x); }

    void process(const Pad& p, float* const* ch, int count, double rate)
    {
        const int dist = juce::roundToInt(p.v[DistType].load()), type = juce::roundToInt(p.v[FiltType].load());
        if (dist > 0)
        {
            const float drive = juce::Decibels::decibelsToGain(p.v[Drive].load()), out = 1.0f / std::sqrt(drive);
            for (int c = 0; c < 2; ++c)
                for (int n = 0; n < count; ++n)
                {
                    const float x = ch[c][n] * drive;
                    ch[c][n] = out * (dist == 1 ? std::tanh(x)                          // suave
                                    : dist == 2 ? juce::jlimit(-1.0f, 1.0f, x)          // dura
                                                : std::sin(x));                         // fold
                }
        }
        if (type > 0)
        {
            // filtro de estado variable (TPT)
            const float g = std::tan(pi * juce::jmin(p.v[Cutoff].load(), (float) rate * 0.45f) / (float) rate);
            const float k = 1.0f / p.v[Reso].load();
            const float a1 = 1.0f / (1.0f + g * (g + k)), a2 = g * a1, a3 = g * a2;
            for (int c = 0; c < 2; ++c)
                for (int n = 0; n < count; ++n)
                {
                    const float x = ch[c][n], v3 = x - ic2[c];
                    const float v1 = a1 * ic1[c] + a2 * v3, v2 = ic2[c] + a2 * ic1[c] + a3 * v3;
                    ic1[c] = 2.0f * v1 - ic1[c];
                    ic2[c] = 2.0f * v2 - ic2[c];
                    ch[c][n] = type == 1 ? v2 : type == 2 ? x - k * v1 - v2 : v1;
                }
        }
        static const double freqs[4] = { 100, 500, 2500, 8000 };
        for (int b = 0; b < 4; ++b)
        {
            const float db = p.v[EqLow + b].load();
            if (std::abs(db) < 0.05f) continue;
            eq[b].peak(freqs[b], rate, db);
            for (int c = 0; c < 2; ++c)
                for (int n = 0; n < count; ++n) ch[c][n] = eq[b].tick(ch[c][n], c);
        }
        const float ta = p.v[TransAtk].load(), ts = p.v[TransSus].load();
        if (ta != 0 || ts != 0)
        {
            const float quick = coef(1, rate), lazy = coef(30, rate), shortR = coef(50, rate), longR = coef(400, rate);
            for (int n = 0; n < count; ++n)
            {
                const float x = juce::jmax(std::abs(ch[0][n]), std::abs(ch[1][n])) + 1.0e-5f;
                follow(fast, x, quick, shortR);
                follow(slow, x, lazy, shortR);
                follow(tail, x, quick, longR);
                const float attack = juce::jlimit(0.0f, 12.0f, juce::Decibels::gainToDecibels(fast / juce::jmax(slow, 1.0e-5f)));
                const float sustain = juce::jlimit(0.0f, 12.0f, juce::Decibels::gainToDecibels(tail / juce::jmax(fast, 1.0e-5f)));
                const float gain = juce::Decibels::decibelsToGain(ta * attack + ts * sustain);
                ch[0][n] *= gain; ch[1][n] *= gain;
            }
        }
        const float thr = p.v[Thresh].load(), makeup = juce::Decibels::decibelsToGain(p.v[Makeup].load());
        if (thr < -0.05f || makeup > 1.001f)
        {
            const float up = coef(p.v[CompAtk].load(), rate), down = coef(p.v[CompRel].load(), rate);
            const float slope = 1.0f - 1.0f / p.v[Ratio].load();
            for (int n = 0; n < count; ++n)
            {
                const float level = juce::Decibels::gainToDecibels(juce::jmax(std::abs(ch[0][n]), std::abs(ch[1][n])));
                follow(comp, juce::jmax(0.0f, level - thr) * slope, up, down);   // reduccion en dB
                const float gain = juce::Decibels::decibelsToGain(-comp) * makeup;
                ch[0][n] *= gain; ch[1][n] *= gain;
            }
        }
    }
};

class Processor : public juce::AudioProcessor
{
public:
    Processor() : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true))
    {
        formats.registerBasicFormats();
    }

    Pad pads[numPads];
    std::atomic<juce::uint64> uiTriggers { 0 };
    std::atomic<float> master { 0.0f };
    juce::AudioFormatManager formats;
    juce::ChangeBroadcaster changed;

    void prepareToPlay(double sr, int) override
    {
        rate = sr;
        for (auto& v : voices) v.stop();
        for (auto& f : fx) f.reset();
    }
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout& l) const override
    {
        return l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
    }

    void processBlock(juce::AudioBuffer<float>& out, juce::MidiBuffer& midi) override
    {
        juce::ScopedNoDenormals noDenormals;
        out.clear();
        const juce::SpinLock::ScopedLockType sl(lock);   // la interfaz solo lo retiene un instante

        const auto clicks = uiTriggers.exchange(0);
        for (int i = 0; i < numPads; ++i)
            if (clicks & (juce::uint64(1) << i)) noteOn(i, 0.8f);

        int done = 0;
        for (const auto meta : midi)
        {
            const auto m = meta.getMessage();
            const int t = juce::jlimit(done, out.getNumSamples(), meta.samplePosition);
            render(out, done, t - done);
            done = t;
            const int pad = m.getNoteNumber() - firstNote;
            if (m.isAllSoundOff() || m.isAllNotesOff()) { for (auto& v : voices) v.stop(); }
            else if (pad >= 0 && pad < numPads)
            {
                if (m.isNoteOn()) noteOn(pad, m.getFloatVelocity());
                else if (m.isNoteOff() && pads[pad].v[Gate] > 0.5f)
                    for (auto& v : voices) if (v.pad == pad) v.releasing = true;
            }
        }
        render(out, done, out.getNumSamples() - done);
        out.applyGain(juce::Decibels::decibelsToGain(master.load()));
    }

    // --- Solo desde el hilo de interfaz ---
    // Agrega una capa al pad. Devuelve false si el pad esta lleno o el archivo no se puede leer.
    bool addSample(int pad, const juce::File& f)
    {
        if (pads[pad].numLayers >= maxLayers) return false;
        auto s = read(f);
        if (s == nullptr) return false;
        addLayer(pad, s, f.getFullPathName(), 0, 0);
        return true;
    }
    void removeLayer(int pad, int index)
    {
        {
            const juce::SpinLock::ScopedLockType sl(lock);
            auto& p = pads[pad];
            if (index < 0 || index >= p.numLayers) return;
            for (auto& v : voices) if (v.pad == pad) v.stop();
            for (int i = index; i < p.numLayers - 1; ++i) p.layers[i].copyFrom(p.layers[i + 1]);
            p.layers[--p.numLayers].sample = nullptr;
            p.next = 0; p.last = -1;
        }
        purge();
    }
    void clearPad(int pad)
    {
        while (pads[pad].numLayers > 0) removeLayer(pad, 0);
        pads[pad].reset();
        changed.sendChangeMessage();
    }

    void getStateInformation(juce::MemoryBlock& dest) override
    {
        juce::XmlElement xml("PadForge");
        xml.setAttribute("master", (double) master.load());
        const juce::SpinLock::ScopedLockType sl(lock);
        for (int i = 0; i < numPads; ++i)
        {
            auto* e = xml.createNewChildElement("pad");
            e->setAttribute("n", i);
            for (int k = 0; k < numSettings; ++k) e->setAttribute(settings[k].id, (double) pads[i].v[k].load());
            for (int j = 0; j < pads[i].numLayers; ++j)
            {
                auto* l = e->createNewChildElement("layer");
                l->setAttribute("file", pads[i].layers[j].path);
                l->setAttribute("vol", (double) pads[i].layers[j].vol.load());
                l->setAttribute("pitch", (double) pads[i].layers[j].pitch.load());
            }
        }
        copyXmlToBinary(xml, dest);
    }
    void setStateInformation(const void* data, int size) override
    {
        auto xml = getXmlFromBinary(data, size);
        if (xml == nullptr || ! xml->hasTagName("PadForge")) return;
        master = (float) juce::jlimit(-48.0, 12.0, xml->getDoubleAttribute("master"));
        for (int i = 0; i < numPads; ++i) clearPad(i);
        for (auto* e : xml->getChildIterator())
        {
            const int i = e->getIntAttribute("n", -1);
            if (i < 0 || i >= numPads) continue;
            for (int k = 0; k < numSettings; ++k)
                pads[i].v[k] = juce::jlimit(settings[k].min, settings[k].max,
                                            (float) e->getDoubleAttribute(settings[k].id, settings[k].def));
            for (auto* l : e->getChildIterator())
            {
                const auto path = l->getStringAttribute("file");
                if (pads[i].numLayers >= maxLayers || ! juce::File::isAbsolutePath(path)) continue;
                addLayer(i, read(juce::File(path)), path,
                         (float) l->getDoubleAttribute("vol"), (float) l->getDoubleAttribute("pitch"));
            }
        }
        changed.sendChangeMessage();
    }

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "PadForge"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 4.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

private:
    Voice voices[maxVoices];
    PadFx fx[numPads];
    juce::SpinLock lock;
    juce::ReferenceCountedArray<Sample> owned;
    juce::Random random;
    juce::AudioBuffer<float> scratch { 2, chunk };
    double rate = 44100.0;

    Sample::Ptr read(const juce::File& f)
    {
        std::unique_ptr<juce::AudioFormatReader> r(formats.createReaderFor(f));
        if (r == nullptr || r->lengthInSamples < 2 || r->sampleRate <= 0) return nullptr;
        const auto length = (int) juce::jmin<juce::int64>(r->lengthInSamples, (juce::int64) (r->sampleRate * 60));
        Sample::Ptr s = new Sample();
        s->data.setSize((int) juce::jlimit(1u, 2u, r->numChannels), length);
        if (! r->read(&s->data, 0, length, 0, true, true)) return nullptr;
        s->rate = r->sampleRate;
        return s;
    }
    void addLayer(int pad, Sample::Ptr s, const juce::String& path, float vol, float pitch)
    {
        if (s != nullptr) owned.add(s);
        {
            const juce::SpinLock::ScopedLockType sl(lock);
            auto& l = pads[pad].layers[pads[pad].numLayers];
            l.sample = s; l.path = path; l.vol = vol; l.pitch = pitch;
            ++pads[pad].numLayers;
        }
        changed.sendChangeMessage();
    }
    void purge()
    {
        for (int i = owned.size(); --i >= 0;)   // nadie mas lo usa
            if (owned.getObjectPointer(i)->getReferenceCount() == 1) owned.remove(i);
        changed.sendChangeMessage();
    }

    float bipolar() { return random.nextFloat() * 2.0f - 1.0f; }

    void noteOn(int pad, float velocity)
    {
        auto& p = pads[pad];
        int usable[maxLayers], n = 0;
        for (int i = 0; i < p.numLayers; ++i) if (p.layers[i].sample != nullptr) usable[n++] = i;
        if (n == 0) return;

        const int group = juce::roundToInt(p.v[Choke].load());
        for (auto& v : voices)
            if (v.active() && (v.pad == pad || (group > 0 && juce::roundToInt(pads[v.pad].v[Choke].load()) == group)))
                v.killStep = (float) (1.0 / (0.003 * rate));

        // la humanizacion se sortea una vez por golpe, igual para todas las capas
        const float vel = velocity * (1.0f - p.v[HumVel] * random.nextFloat() * 0.7f);
        const float pitch = p.v[HumPitch] * bipolar() * 2.0f;                 // +-2 semitonos
        const float pan = p.v[HumPan] * bipolar();
        const float start = p.v[HumStart] * random.nextFloat() * 0.1f;        // hasta 10 %
        const int delay = (int) (p.v[HumTime] * random.nextFloat() * 0.03 * rate);  // hasta 30 ms

        const auto play = [&](int layer)
        {
            Voice* slot = &voices[0];
            for (auto& v : voices) if (! v.active()) { slot = &v; break; }
            *slot = Voice();
            slot->sample = p.layers[layer].sample;
            slot->pad = pad;
            slot->layer = layer;
            slot->velocity = vel;
            slot->pitchOffset = pitch;
            slot->panOffset = pan;
            slot->startOffset = start;
            slot->delay = delay;
        };

        const int mode = juce::roundToInt(p.v[Mode].load());
        if (mode == 0)                       // All Tight: todas las capas a la vez
            for (int i = 0; i < n; ++i) play(usable[i]);
        else
        {
            int choice;
            if (mode == 1) choice = p.next++ % n;                      // Round Robin
            else
            {
                choice = random.nextInt(n);                            // Random, sin repetir seguida
                if (n > 1 && choice == p.last) choice = (choice + 1 + random.nextInt(n - 1)) % n;
            }
            p.next %= n;
            p.last = choice;
            play(usable[choice]);
        }
    }

    void render(juce::AudioBuffer<float>& out, int startSample, int count)
    {
        for (int offset = 0; offset < count; offset += chunk)
        {
            const int size = juce::jmin(chunk, count - offset);
            for (int pad = 0; pad < numPads; ++pad)
            {
                bool playing = false;
                for (const auto& v : voices) playing = playing || v.pad == pad;
                if (! playing && fx[pad].remaining <= 0) continue;

                scratch.clear();
                for (auto& v : voices) if (v.pad == pad) renderVoice(v, size);
                fx[pad].process(pads[pad], scratch.getArrayOfWritePointers(), size, rate);
                const float gain = juce::Decibels::decibelsToGain(pads[pad].v[Volume].load());
                for (int ch = 0; ch < 2; ++ch) out.addFrom(ch, startSample + offset, scratch, ch, 0, size, gain);

                if (playing) fx[pad].remaining = (int) (rate * 0.5);
                else if ((fx[pad].remaining -= size) <= 0) fx[pad].reset();
            }
        }
    }

    void renderVoice(Voice& v, int count)
    {
        const auto& p = pads[v.pad];
        const auto& data = v.sample->data;
        const int len = data.getNumSamples();
        const double regionStart = p.v[Start].load() * (len - 1);
        const double region = juce::jmax(0.0, (double) p.v[End].load() * (len - 1) - regionStart);
        const double skip = v.startOffset * region, span = region - skip;
        const bool reverse = p.v[Reverse] > 0.5f;
        const double first = reverse ? regionStart : regionStart + skip;
        const double step = std::pow(2.0, (p.v[Pitch].load() + p.layers[v.layer].pitch.load() + v.pitchOffset) / 12.0)
                            * v.sample->rate / rate;
        const float gain = juce::Decibels::decibelsToGain(p.layers[v.layer].vol.load()) * v.velocity;
        const float angle = (juce::jlimit(-1.0f, 1.0f, p.v[Pan].load() + v.panOffset) + 1.0f) * pi * 0.25f;
        const float panGain[2] = { std::cos(angle) * 1.41421356f, std::sin(angle) * 1.41421356f };
        const float attack = p.v[Attack].load(), release = p.v[Release].load();
        const float up = attack > 0 ? (float) (1.0 / (attack * rate)) : 1.0f;
        const float down = (float) (1.0 / (release * rate));

        for (int n = 0; n < count; ++n)
        {
            if (v.delay > 0)
            {
                if (v.killStep > 0 || v.releasing) { v.stop(); break; }
                --v.delay;
                continue;
            }
            if (v.pos >= span) { v.stop(); break; }
            if (v.releasing) v.env -= down;
            else v.env = juce::jmin(1.0f, v.env + up);
            if (v.env <= 0.0f && v.releasing) { v.stop(); break; }
            if (v.killStep > 0)
            {
                v.env -= v.killStep;
                if (v.env <= 0.0f) { v.stop(); break; }
            }
            // fundido corto al final de la region para evitar clics
            const float fade = (float) juce::jmin(1.0, (span - v.pos) / (64.0 * step));
            const double at = reverse ? first + span - v.pos : first + v.pos;
            const int i0 = juce::jlimit(0, len - 1, (int) at), i1 = juce::jmin(len - 1, i0 + 1);
            const float frac = (float) juce::jlimit(0.0, 1.0, at - i0);
            for (int ch = 0; ch < 2; ++ch)
            {
                const auto* src = data.getReadPointer(juce::jmin(ch, data.getNumChannels() - 1));
                const float x = src[i0] + frac * (src[i1] - src[i0]);
                scratch.addSample(ch, n, x * gain * panGain[ch] * v.env * fade);
            }
            v.pos += step;
        }
    }
};

// Pagina de perillas para un grupo de parametros del pad seleccionado
class KnobPage : public juce::Component
{
public:
    KnobPage(Processor& p, const int& selectedPad, std::initializer_list<int> ids, std::function<void()> onEdit)
        : proc(p), selected(selectedPad), params(ids)
    {
        for (int k : params)
        {
            const auto& s = settings[k];
            auto* knob = knobs.add(new juce::Slider(juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::TextBoxBelow));
            knob->setTextBoxStyle(juce::Slider::TextBoxBelow, false, 76, 18);
            juce::StringArray names;
            if (k == FiltType) names = { "Off", "Paso bajo", "Paso alto", "Banda" };
            if (k == DistType) names = { "Off", "Suave", "Dura", "Fold" };
            if (k == Gate || k == Reverse) names = { "No", "Si" };
            if (! names.isEmpty())
                knob->textFromValueFunction = [names](double v) { return names[juce::roundToInt(v)]; };
            knob->setRange(s.min, s.max, s.step);
            if (k == Cutoff || k == CompAtk || k == CompRel) knob->setSkewFactorFromMidPoint(std::sqrt(s.min * s.max));
            knob->setDoubleClickReturnValue(true, s.def);
            knob->onValueChange = [this, k, knob, onEdit]
            {
                auto& v = proc.pads[selected].v;
                v[k] = (float) knob->getValue();
                // evita que el paso alto o banda queden mudos con el corte al maximo
                if (k == FiltType && knob->getValue() > 1.5 && v[Cutoff] > 15000.0f)
                {
                    v[Cutoff] = knob->getValue() > 2.5 ? 1000.0f : 200.0f;
                    refresh();
                }
                onEdit();
            };
            addAndMakeVisible(knob);
            auto* label = labels.add(new juce::Label({}, s.label));
            label->setJustificationType(juce::Justification::centred);
            addAndMakeVisible(label);
        }
    }
    void refresh()
    {
        for (int i = 0; i < knobs.size(); ++i)
        {
            knobs[i]->setValue(proc.pads[selected].v[params[(size_t) i]].load(), juce::dontSendNotification);
            knobs[i]->updateText();
        }
    }
    void resized() override
    {
        const int columns = 5, w = getWidth() / columns, rows = (knobs.size() + columns - 1) / columns;
        const int h = juce::jmin(100, getHeight() / juce::jmax(1, rows));
        for (int i = 0; i < knobs.size(); ++i)
        {
            juce::Rectangle<int> cell((i % columns) * w, (i / columns) * h, w, h);
            labels[i]->setBounds(cell.removeFromTop(18));
            knobs[i]->setBounds(cell);
        }
    }

private:
    Processor& proc;
    const int& selected;
    std::vector<int> params;
    juce::OwnedArray<juce::Slider> knobs;
    juce::OwnedArray<juce::Label> labels;
};

class Editor : public juce::AudioProcessorEditor,
               public juce::FileDragAndDropTarget,
               private juce::ChangeListener
{
public:
    explicit Editor(Processor& p) : AudioProcessorEditor(p), proc(p),
        padPage(p, selected, { Volume, Pan, Pitch, Attack, Release, Start, End, Choke, Gate, Reverse }, [this] { repaint(); }),
        humanPage(p, selected, { HumVel, HumPitch, HumTime, HumPan, HumStart }, [] {}),
        fxPage(p, selected, { FiltType, Cutoff, Reso, DistType, Drive, EqLow, EqLowMid, EqHighMid, EqHigh, TransAtk,
                              TransSus, Thresh, Ratio, CompAtk, CompRel, Makeup }, [] {})
    {
        for (int i = 0; i < 4; ++i)
        {
            auto& b = banks[i];
            b.setButtonText("Banco " + juce::String::charToString((juce::juce_wchar) ('A' + i)));
            b.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff8a5a10));
            b.onClick = [this, i] { bank = i; select(i * padsPerBank + selected % padsPerBank); };
            addAndMakeVisible(b);
        }
        for (int i = 0; i < padsPerBank; ++i)
        {
            grid[i].onClick = [this, i]
            {
                select(bank * padsPerBank + i);
                proc.uiTriggers.fetch_or(juce::uint64(1) << selected);
            };
            addAndMakeVisible(grid[i]);
        }

        mode.addItemList({ "All Tight", "Round Robin", "Random" }, 1);
        mode.onChange = [this] { proc.pads[selected].v[Mode] = (float) mode.getSelectedItemIndex(); };
        layerBox.setTextWhenNothingSelected("Sin muestras");
        layerBox.onChange = [this] { layer = layerBox.getSelectedItemIndex(); refresh(); };
        add.onClick = [this]
        {
            chooser = std::make_unique<juce::FileChooser>("Agregar muestras", juce::File(), proc.formats.getWildcardForAllFormats());
            chooser->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles
                                     | juce::FileBrowserComponent::canSelectMultipleItems,
                [this, pad = selected](const juce::FileChooser& c)
                {
                    for (const auto& f : c.getResults()) proc.addSample(pad, f);
                });
        };
        remove.onClick = [this] { proc.removeLayer(selected, layer); };
        clear.onClick = [this] { proc.clearPad(selected); };
        for (auto* c : std::initializer_list<juce::Component*> { &mode, &layerBox, &add, &remove, &clear, &layerVol, &layerPitch, &master, &tabs })
            addAndMakeVisible(c);

        layerVol.setRange(-48, 12, 0.1);
        layerVol.setTextValueSuffix(" dB capa");
        layerVol.onValueChange = [this] { if (hasLayer()) proc.pads[selected].layers[layer].vol = (float) layerVol.getValue(); };
        layerPitch.setRange(-24, 24, 0.01);
        layerPitch.setTextValueSuffix(" st capa");
        layerPitch.onValueChange = [this] { if (hasLayer()) proc.pads[selected].layers[layer].pitch = (float) layerPitch.getValue(); };
        master.setRange(-48, 12, 0.1);
        master.setTextValueSuffix(" dB master");
        master.onValueChange = [this] { proc.master = (float) master.getValue(); };

        const auto bg = juce::Colour(0xff1d2026);
        tabs.addTab("Pad", bg, &padPage, false);
        tabs.addTab("Humanizar", bg, &humanPage, false);
        tabs.addTab("Efectos", bg, &fxPage, false);

        proc.changed.addChangeListener(this);
        setSize(960, 680);
        refresh();
    }
    ~Editor() override { proc.changed.removeChangeListener(this); }

    void showTab(int index) { tabs.setCurrentTabIndex(index); }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(0xff16181d));
        g.setColour(juce::Colour(0xff22252c));
        g.fillRect(wave);
        g.setColour(juce::Colours::white);
        if (! hasLayer())
        {
            g.drawText("Arrastra una o varias muestras aqui o sobre un pad", wave, juce::Justification::centred);
            return;
        }
        const auto& l = proc.pads[selected].layers[layer];
        if (l.sample == nullptr)
        {
            g.drawText("No se encontro: " + l.path, wave.reduced(6), juce::Justification::centred);
            return;
        }
        const auto& data = l.sample->data;
        const int len = data.getNumSamples();
        g.setColour(juce::Colour(0xffffa630));
        for (int x = 0; x < wave.getWidth(); ++x)
        {
            const int a = (int) ((juce::int64) x * len / wave.getWidth());
            const int n = juce::jmin(len - a, juce::jmax(1, len / wave.getWidth()));
            const auto r = data.findMinMax(0, a, n);
            const float mid = (float) wave.getCentreY(), h = wave.getHeight() * 0.48f;
            g.drawVerticalLine(wave.getX() + x, mid - r.getEnd() * h, mid - r.getStart() * h + 1.0f);
        }
        g.setColour(juce::Colours::black.withAlpha(0.6f));
        const auto from = proc.pads[selected].v[Start].load(), to = proc.pads[selected].v[End].load();
        g.fillRect(wave.withWidth(juce::roundToInt(from * wave.getWidth())));
        g.fillRect(wave.withTrimmedLeft(juce::roundToInt(to * wave.getWidth())));
        g.setColour(juce::Colours::white);
        g.drawText(juce::File(l.path).getFileName(), wave.reduced(6), juce::Justification::topLeft);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced(10);
        auto left = area.removeFromLeft(400);
        auto row = left.removeFromTop(30);
        for (auto& b : banks) b.setBounds(row.removeFromLeft(100).reduced(2));
        left.removeFromTop(8);
        for (int i = 0; i < padsPerBank; ++i)   // pad 1 abajo a la izquierda, estilo MPC
            grid[i].setBounds(juce::Rectangle<int>(left.getX() + (i % 4) * 100, left.getY() + (3 - i / 4) * 100, 100, 100).reduced(4));
        master.setBounds(left.withTrimmedTop(420).removeFromTop(30));
        area.removeFromLeft(12);
        wave = area.removeFromTop(140);
        auto buttons = area.removeFromTop(36);
        mode.setBounds(buttons.removeFromLeft(130).reduced(3));
        clear.setBounds(buttons.removeFromRight(90).reduced(3));
        remove.setBounds(buttons.removeFromRight(90).reduced(3));
        add.setBounds(buttons.removeFromRight(90).reduced(3));
        layerBox.setBounds(buttons.reduced(3));
        auto sliders = area.removeFromTop(32);
        layerVol.setBounds(sliders.removeFromLeft(sliders.getWidth() / 2).reduced(3));
        layerPitch.setBounds(sliders.reduced(3));
        area.removeFromTop(8);
        tabs.setBounds(area);
    }

    bool isInterestedInFileDrag(const juce::StringArray&) override { return true; }
    void filesDropped(const juce::StringArray& files, int x, int y) override
    {
        for (int i = 0; i < padsPerBank; ++i)
            if (grid[i].getBounds().contains(x, y)) select(bank * padsPerBank + i);
        for (const auto& f : files) proc.addSample(selected, juce::File(f));   // todas como capas del pad
    }

private:
    Processor& proc;
    int bank = 0, selected = 0, layer = 0;
    juce::TextButton banks[4], grid[padsPerBank], add { "Agregar" }, remove { "Quitar" }, clear { "Vaciar pad" };
    juce::ComboBox mode, layerBox;
    juce::Slider master { juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight },
                 layerVol { juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight },
                 layerPitch { juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight };
    KnobPage padPage, humanPage, fxPage;
    juce::TabbedComponent tabs { juce::TabbedButtonBar::TabsAtTop };
    juce::Rectangle<int> wave;
    std::unique_ptr<juce::FileChooser> chooser;

    bool hasLayer() const { return layer >= 0 && layer < proc.pads[selected].numLayers; }
    void select(int pad) { if (pad != selected) layer = 0; selected = pad; refresh(); }
    void changeListenerCallback(juce::ChangeBroadcaster*) override { refresh(); }

    void refresh()
    {
        for (int i = 0; i < 4; ++i) banks[i].setToggleState(i == bank, juce::dontSendNotification);
        for (int i = 0; i < padsPerBank; ++i)
        {
            const int pad = bank * padsPerBank + i;
            const auto& p = proc.pads[pad];
            auto text = juce::String(pad + 1) + "  " + juce::MidiMessage::getMidiNoteName(firstNote + pad, true, true, 3);
            if (p.numLayers > 0) text = juce::File(p.layers[0].path).getFileNameWithoutExtension();
            if (p.numLayers > 1) text << " +" << (p.numLayers - 1);
            grid[i].setButtonText(text);
            grid[i].setColour(juce::TextButton::buttonColourId,
                              juce::Colour(pad == selected ? 0xffb8741a : (p.numLayers > 0 ? 0xff3d4350 : 0xff272a31)));
        }
        const auto& p = proc.pads[selected];
        layer = juce::jlimit(0, juce::jmax(0, p.numLayers - 1), layer);
        layerBox.clear(juce::dontSendNotification);
        for (int j = 0; j < p.numLayers; ++j)
            layerBox.addItem(juce::String(j + 1) + ". " + juce::File(p.layers[j].path).getFileName(), j + 1);
        layerBox.setSelectedItemIndex(layer, juce::dontSendNotification);
        mode.setSelectedItemIndex(juce::roundToInt(p.v[Mode].load()), juce::dontSendNotification);
        layerVol.setValue(hasLayer() ? p.layers[layer].vol.load() : 0.0f, juce::dontSendNotification);
        layerPitch.setValue(hasLayer() ? p.layers[layer].pitch.load() : 0.0f, juce::dontSendNotification);
        master.setValue(proc.master.load(), juce::dontSendNotification);
        padPage.refresh();
        humanPage.refresh();
        fxPage.refresh();
        repaint();
    }
};

juce::AudioProcessorEditor* Processor::createEditor() { return new Editor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new Processor(); }
