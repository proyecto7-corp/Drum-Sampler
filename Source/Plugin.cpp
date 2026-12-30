// Sample Drum: sampler de percusion de 64 pads (VST3).
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_gui_extra/juce_gui_extra.h>
#include "Library.h"

constexpr int numPads = 64, padsPerBank = 16, firstNote = 36, maxVoices = 128, maxLayers = 16, chunk = 512;
constexpr float pi = juce::MathConstants<float>::pi;

struct Sample : public juce::ReferenceCountedObject
{
    using Ptr = juce::ReferenceCountedObjectPtr<Sample>;
    juce::AudioBuffer<float> data;
    double rate = 44100.0;
    juce::String path;
    juce::Time modified;
};

struct Setting { const char* id; const char* label; float min, max, def, step; };
enum {
    Volume, Pan, Pitch, Attack, Decay, Start, End, Choke, Gate, Reverse, Mode,
    HumVel, HumPitch, HumTime, HumPan, HumStart,
    FiltType, Cutoff, Reso, Slope, DistType, Drive,
    EqGain, EqFreq = EqGain + 6, EqQ = EqFreq + 6, EqEnd = EqQ + 5,
    Thresh, Ratio, CompAtk, CompRel, Makeup, TransAtk, TransSus,
    FxOn, FxGain = FxOn + 5,   // en el orden EQ, Transient, Filter, Distortion, Compressor
    Out = FxGain + 5,          // salida: 0 = Output 1 (principal)
    FormaOn, FxAllOn, HumOn,   // bypass de cada pestaña
    numSettings };
static const Setting settings[numSettings] = {
    { "vol", "Volumen", -48, 12, 0, 0.1f },   { "pan", "Paneo", -1, 1, 0, 0.01f },
    { "pitch", "Tono", -24, 24, 0, 0.01f },   { "atk", "Attack", 0, 2, 0, 0.001f },
    { "decay", "Decay", 0.005f, 8, 8, 0.001f }, { "start", "Inicio", 0, 1, 0, 0.001f },
    { "end", "Final", 0, 1, 1, 0.001f },           { "choke", "Choke", 0, 11, 0, 1 },
    { "gate", "Modo gate", 0, 1, 0, 1 },           { "rev", "Reverse", 0, 1, 0, 1 },
    { "mode", "Modo capas", 0, 2, 0, 1 },
    { "hvel", "Velocity", 0, 1, 0, 0.01f },        { "hpitch", "Pitch", 0, 1, 0, 0.01f },
    { "htime", "Time", 0, 1, 0, 0.01f },           { "hpan", "Pan", 0, 1, 0, 0.01f },
    { "hstart", "S Start", 0, 1, 0, 0.01f },
    { "ftype", "Filtro", 0, 3, 0, 1 },             { "cut", "Corte (Hz)", 40, 20000, 20000, 1 },
    { "res", "Resonancia", 0.5f, 8, 0.707f, 0.001f },
    { "slope", "Curva", 0, 1, 0, 0.01f },
    { "dtype", "Distorsion", 0, 3, 0, 1 },         { "drive", "Drive (dB)", 0, 36, 12, 0.1f },
    { "eq1", "EQ 1", -18, 18, 0, 0.1f },
    { "eq2", "EQ 2", -18, 18, 0, 0.1f },
    { "eq3", "EQ 3", -18, 18, 0, 0.1f },
    { "eq4", "EQ 4", -18, 18, 0, 0.1f },
    { "eq5", "EQ 5", -18, 18, 0, 0.1f },
    { "eq6", "EQ 6", -18, 18, 0, 0.1f },
    { "eqf1", "Frec 1", 20, 20000, 60, 1 },
    { "eqf2", "Frec 2", 20, 20000, 200, 1 },
    { "eqf3", "Frec 3", 20, 20000, 600, 1 },
    { "eqf4", "Frec 4", 20, 20000, 2000, 1 },
    { "eqf5", "Frec 5", 20, 20000, 6000, 1 },
    { "eqf6", "Frec 6", 20, 20000, 12000, 1 },
    { "eqq1", "Q 1", 0.3f, 10, 0.9f, 0.01f },
    { "eqq2", "Q 2", 0.3f, 10, 0.9f, 0.01f },
    { "eqq3", "Q 3", 0.3f, 10, 0.9f, 0.01f },
    { "eqq4", "Q 4", 0.3f, 10, 0.9f, 0.01f },
    { "eqq5", "Q 5", 0.3f, 10, 0.9f, 0.01f },
    { "eqq6", "Q 6", 0.3f, 10, 0.9f, 0.01f },
    { "thr", "Umbral (dB)", -48, 0, 0, 0.1f },     { "ratio", "Ratio", 1, 20, 4, 0.1f },
    { "catk", "Comp atk (ms)", 0.1f, 100, 10, 0.1f }, { "crel", "Comp rel (ms)", 10, 1000, 100, 1 },
    { "makeup", "Makeup (dB)", 0, 24, 0, 0.1f },
    { "tatk", "Attack", -1, 1, 0, 0.01f },        { "tsus", "Sustain", -1, 1, 0, 0.01f },
    { "on1", "EQ on", 0, 1, 1, 1 },                { "on2", "Transient on", 0, 1, 1, 1 },
    { "on3", "Filter on", 0, 1, 1, 1 },            { "on4", "Distortion on", 0, 1, 1, 1 },
    { "on5", "Compressor on", 0, 1, 1, 1 },
    { "gain1", "Gain", -12, 12, 0, 0.1f },         { "gain2", "Gain", -12, 12, 0, 0.1f },
    { "gain3", "Gain", -12, 12, 0, 0.1f },         { "gain4", "Gain", -12, 12, 0, 0.1f },
    { "gain5", "Gain", -12, 12, 0, 0.1f },
    { "out", "Salida", 0, 15, 0, 1 },
    { "forma", "Forma activa", 0, 1, 1, 1 },     { "fxall", "Efectos activos", 0, 1, 1, 1 },
    { "human", "Humanizar activo", 0, 1, 1, 1 }
};

struct Layer
{
    Sample::Ptr sample;            // nullptr si el archivo no se encontro
    juce::String path;
    std::atomic<float> vol { 0 }, pitch { 0 }, pan { 0 };
    std::atomic<bool> mono { false }, invert { false };
    std::atomic<int> velLo { 1 }, velHi { 127 };
    void copyFrom(const Layer& o) { sample = o.sample; path = o.path; vol = o.vol.load(); pitch = o.pitch.load(); pan = o.pan.load(); mono = o.mono.load(); invert = o.invert.load(); velLo = o.velLo.load(); velHi = o.velHi.load(); }
};

// Curva de volumen entre S y E: puntos libres (x, y en 0..1) y curvatura de cada tramo
struct Envelope
{
    static constexpr int maxPoints = 32;
    int n = 2;
    float x[maxPoints] { 0, 1 }, y[maxPoints] { 1, 1 }, c[maxPoints] {};
    float at(float u) const
    {
        int i = 0;
        while (i < n - 2 && u > x[i + 1]) ++i;
        const float width = x[i + 1] - x[i];
        float t = width > 1.0e-6f ? juce::jlimit(0.0f, 1.0f, (u - x[i]) / width) : 1.0f;
        if (std::abs(c[i]) > 0.001f) t = std::pow(t, std::pow(2.0f, c[i] * 3.0f));
        return y[i] + (y[i + 1] - y[i]) * t;
    }
    void insert(float px, float py)
    {
        if (n >= maxPoints) return;
        int i = 1;
        while (i < n - 1 && x[i] < px) ++i;
        for (int k = n; k > i; --k) { x[k] = x[k - 1]; y[k] = y[k - 1]; c[k] = c[k - 1]; }
        x[i] = px; y[i] = py; c[i] = 0; c[i - 1] = 0; ++n;
    }
    void remove(int i)
    {
        if (i <= 0 || i >= n - 1) return;   // los extremos no se borran
        for (int k = i; k < n - 1; ++k) { x[k] = x[k + 1]; y[k] = y[k + 1]; c[k] = c[k + 1]; }
        --n;
    }
};

struct Pad
{
    std::atomic<float> v[numSettings];
    Layer layers[maxLayers];       // protegido por Processor::lock
    int numLayers = 0, next = 0, last = -1;
    Envelope env;                        // protegido por Processor::lock
    juce::String name;                   // vacio = nombre de la muestra
    std::atomic<int> note { 0 };
    std::atomic<juce::uint32> colour { 0 };   // 0 = color por defecto
    Pad() { reset(); }
    void reset() { for (int i = 0; i < numSettings; ++i) v[i] = settings[i].def; env = Envelope(); }
};

struct Voice
{
    Sample::Ptr sample;
    int pad = -1, layer = 0, delay = 0;
    double pos = 0;
    float velocity = 0, env = 0, level = 1, pitchOffset = 0, panOffset = 0, startOffset = 0;
    bool releasing = false;
    juce::uint32 event = 0;   // golpe que la creo: los de la misma nota no se cortan entre si
    float killStep = 0, kill = 1;   // killStep > 0 cuando otro golpe corta la voz
    bool active() const { return pad >= 0; }
    void stop() { pad = -1; sample = nullptr; }  // la memoria la libera Processor::purge
};

// Cadena de efectos de un pad: EQ > filter > transient > distortion > compressor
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
        void shelf(double freq, double rate, float db, bool high)
        {
            const float A = std::pow(10.0f, db / 40.0f), w = 2.0f * pi * (float) juce::jmin(freq, rate * 0.45) / (float) rate;
            const float c = std::cos(w), k = 2.0f * std::sqrt(A) * std::sin(w) * 0.7071f, m = high ? -1.0f : 1.0f;
            const float a0 = (A + 1) + m * (A - 1) * c + k;
            b0 = A * ((A + 1) - m * (A - 1) * c + k) / a0;
            b1 = m * 2 * A * ((A - 1) - m * (A + 1) * c) / a0;
            b2 = A * ((A + 1) - m * (A - 1) * c - k) / a0;
            a1 = -m * 2 * ((A - 1) + m * (A + 1) * c) / a0;
            a2 = ((A + 1) + m * (A - 1) * c - k) / a0;
        }
        void peak(double freq, double rate, float db, float q)
        {
            const float A = std::pow(10.0f, db / 40.0f), w = 2.0f * pi * (float) juce::jmin(freq, rate * 0.45) / (float) rate;
            const float al = std::sin(w) / (2.0f * q), c = std::cos(w), a0 = 1.0f + al / A;
            b0 = (1.0f + al * A) / a0; b1 = a1 = -2.0f * c / a0; b2 = (1.0f - al * A) / a0; a2 = (1.0f - al / A) / a0;
        }
    };
    Biquad eq[6];
    float ic1[4][2] {}, ic2[4][2] {}, comp = 0, fast = 0, slow = 0, tail = 0;
    int remaining = 0;   // muestras de cola que faltan por procesar

    void reset() { *this = PadFx(); }

    static float coef(float ms, double rate) { return std::exp(-1.0f / (0.001f * ms * (float) rate)); }
    static void follow(float& env, float x, float up, float down) { env = x + (x > env ? up : down) * (env - x); }

    void process(const Pad& p, float* const* ch, int count, double rate)
    {
        const auto on = [&p](int i) { return p.v[FxAllOn].load() > 0.5f && p.v[FxOn + i].load() > 0.5f; };
        const auto gainStage = [&](int i)
        {
            const float db = p.v[FxGain + i].load();
            if (! on(i) || std::abs(db) < 0.05f) return;
            const float g = juce::Decibels::decibelsToGain(db);
            for (int c = 0; c < 2; ++c)
                for (int n = 0; n < count; ++n) ch[c][n] *= g;
        };
        const int dist = on(3) ? juce::roundToInt(p.v[DistType].load()) : 0;
        const int type = on(2) ? juce::roundToInt(p.v[FiltType].load()) : 0;
        for (int b = 0; on(0) && b < 6; ++b)
        {
            const float db = p.v[EqGain + b].load();
            if (std::abs(db) < 0.05f) continue;
            const float freq = p.v[EqFreq + b].load();
            if (b == 0 || b == 5) eq[b].shelf(freq, rate, db, b == 5);
            else eq[b].peak(freq, rate, db, p.v[EqQ + b].load());
            for (int c = 0; c < 2; ++c)
                for (int n = 0; n < count; ++n) ch[c][n] = eq[b].tick(ch[c][n], c);
        }
        if (type > 0)
        {
            // filtro de estado variable (TPT). "Curva" suma etapas: de 12 a 48 dB por octava
            const float g = std::tan(pi * juce::jmin(p.v[Cutoff].load(), (float) rate * 0.45f) / (float) rate);
            const float slope = p.v[Slope].load() * 3.0f;
            for (int stage = 0; stage < 4; ++stage)
            {
                const float mix = stage == 0 ? 1.0f : juce::jlimit(0.0f, 1.0f, slope - (float) (stage - 1));
                if (mix <= 0.0f) break;
                const float k = stage == 0 ? 1.0f / p.v[Reso].load() : 1.414f;
                const float a1 = 1.0f / (1.0f + g * (g + k)), a2 = g * a1, a3 = g * a2;
                for (int c = 0; c < 2; ++c)
                    for (int n = 0; n < count; ++n)
                    {
                        float &s1 = ic1[stage][c], &s2 = ic2[stage][c];
                        const float x = ch[c][n], v3 = x - s2;
                        const float v1 = a1 * s1 + a2 * v3, v2 = s2 + a2 * s1 + a3 * v3;
                        s1 = 2.0f * v1 - s1;
                        s2 = 2.0f * v2 - s2;
                        const float y = type == 1 ? v2 : type == 2 ? x - k * v1 - v2 : v1;
                        ch[c][n] = x + mix * (y - x);
                    }
            }
        }
        gainStage(2);
        const float ta = p.v[TransAtk].load(), ts = p.v[TransSus].load();
        if (on(1) && (ta != 0 || ts != 0))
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
        gainStage(1);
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
        gainStage(3);
        const float thr = p.v[Thresh].load();
        if (! on(4)) comp = 0;
        if (on(4) && thr < -0.05f)
        {
            const float up = coef(p.v[CompAtk].load(), rate), down = coef(p.v[CompRel].load(), rate);
            const float slope = 1.0f - 1.0f / p.v[Ratio].load();
            for (int n = 0; n < count; ++n)
            {
                const float level = juce::Decibels::gainToDecibels(juce::jmax(std::abs(ch[0][n]), std::abs(ch[1][n])));
                follow(comp, juce::jmax(0.0f, level - thr) * slope, up, down);   // reduccion en dB
                const float gain = juce::Decibels::decibelsToGain(-comp);
                ch[0][n] *= gain; ch[1][n] *= gain;
            }
        }
        gainStage(4);
    }
};

class Processor : public juce::AudioProcessor
{
public:
    static constexpr int numOutputs = 16;
    static BusesProperties buses()   // la principal mas 15 opcionales que activa el DAW
    {
        auto b = BusesProperties().withOutput("Stereo 1", juce::AudioChannelSet::stereo(), true);
        for (int i = 2; i <= numOutputs; ++i) b = b.withOutput("Stereo " + juce::String(i), juce::AudioChannelSet::stereo(), false);
        return b;
    }
    Processor() : AudioProcessor(buses())
    {
        formats.registerBasicFormats();
        for (int i = 0; i < numPads; ++i) pads[i].note = firstNote + i;
        const auto start = lib::defaultPreset();   // las instancias nuevas abren el preset Default
        juce::MemoryBlock data;
        if (start != juce::File() && start.loadFileAsData(data))
        {
            applyState(data.getData(), (int) data.getSize());
            if (getXmlFromBinary(data.getData(), (int) data.getSize()) != nullptr) { presetName = start.getFileNameWithoutExtension(); presetFile = start; }
        }
        applyMidiMap();   // las instancias nuevas usan el mapeo guardado
    }

    // --- Mapeo MIDI propio ---
    bool saveMidiMap() const
    {
        std::vector<int> notes;
        for (const auto& p : pads) notes.push_back(p.note.load());
        return lib::saveMidiMap(notes);
    }
    bool applyMidiMap()
    {
        std::vector<int> notes((size_t) numPads);
        if (! lib::loadMidiMap(notes)) return false;
        for (int i = 0; i < numPads; ++i) pads[i].note = notes[(size_t) i];
        changed.sendChangeMessage();
        return true;
    }
    void resetMidiMap()
    {
        lib::forgetMidiMap();
        for (int i = 0; i < numPads; ++i) pads[i].note = firstNote + i;
        changed.sendChangeMessage();
    }

    // --- Presets: el kit completo en un archivo ---
    juce::String presetName;
    juce::File presetFile;    // el archivo del que salio
    juce::File projectDir;    // carpeta del proyecto, donde se copian las muestras
    // Copia las muestras que usan los pads a <proyecto>/Sample Drum. Devuelve cuantas copio, o -1 si fallo.
    int collectSamples()
    {
        if (projectDir == juce::File() || ! projectDir.isDirectory()) return -1;
        const auto folder = projectDir.getChildFile("Sample Drum");
        int copied = 0;
        bool failed = false, moved = false;
        for (auto& p : pads)
            for (int i = 0; i < p.numLayers; ++i)
            {
                const juce::File source(p.layers[i].path);
                if (! source.existsAsFile() || source.getParentDirectory() == folder) continue;
                if (folder.createDirectory().failed()) return -1;
                auto target = folder.getChildFile(source.getFileName());
                for (int n = 2; target.existsAsFile() && ! target.hasIdenticalContentTo(source); ++n)   // otro audio con el mismo nombre
                    target = folder.getChildFile(source.getFileNameWithoutExtension() + " " + juce::String(n) + source.getFileExtension());
                if (! target.existsAsFile())
                {
                    if (! source.copyFileTo(target)) { failed = true; continue; }
                    ++copied;
                }
                const juce::SpinLock::ScopedLockType sl(lock);
                p.layers[i].path = target.getFullPathName();   // el proyecto pasa a usar la copia
                moved = true;
            }
        if (moved) changed.sendChangeMessage();
        return failed ? -1 : copied;
    }
    bool savePreset(const juce::File& file)
    {
        const auto before = presetName;
        const auto beforeFile = presetFile;
        presetName = file.getFileNameWithoutExtension();
        presetFile = file;
        juce::MemoryBlock data;
        writeState(data);
        file.getParentDirectory().createDirectory();
        if (! file.replaceWithData(data.getData(), data.getSize())) { presetName = before; presetFile = beforeFile; return false; }
        lib::addRecent(file);
        changed.sendChangeMessage();
        return true;
    }
    int loadPreset(const juce::File& file)   // muestras que faltan, o -1 si no es un preset
    {
        juce::MemoryBlock data;
        if (! file.loadFileAsData(data)) return -1;
        auto xml = getXmlFromBinary(data.getData(), (int) data.getSize());
        if (xml == nullptr || ! xml->hasTagName("PadForge")) return -1;
        int missing = 0;
        for (auto* e : xml->getChildIterator())
            for (auto* l : e->getChildWithTagNameIterator("layer"))
                if (! (juce::File::isAbsolutePath(l->getStringAttribute("file")) && juce::File(l->getStringAttribute("file")).existsAsFile())) ++missing;
        commit();
        applyState(data.getData(), (int) data.getSize());
        presetName = file.getFileNameWithoutExtension();
        presetFile = file;
        applyMidiMap();
        commit();
        lib::addRecent(file);
        changed.sendChangeMessage();
        return missing;
    }
    void autoRename()   // nombre corto segun la primera muestra de cada pad
    {
        for (auto& p : pads)
            if (p.numLayers > 0) p.name = lib::shortName(juce::File(p.layers[0].path).getFileNameWithoutExtension());
        changed.sendChangeMessage();
    }

    Pad pads[numPads];
    std::atomic<juce::uint64> uiTriggers { 0 }, hits { 0 };   // hits: para iluminar los pads
    static constexpr int chokeSelf = 11;                       // Choke: 0 Off, 1-10 grupos, 11 Self
    // escucha de capas sueltas desde la interfaz
    std::atomic<juce::uint32> previewLayers { 0 };
    std::atomic<int> previewPad { 0 };
    std::atomic<bool> previewCut { false };
    void preview(int pad, juce::uint32 layers, bool cut)
    {
        previewPad = pad;
        if (cut) previewCut = true;
        previewLayers.fetch_or(layers);
    }
    std::atomic<float> master { 0.0f };
    std::atomic<int> learnPad { -1 };   // pad que espera una nota MIDI
    std::atomic<juce::uint64> learnMask { 0 };   // otros pads seleccionados que la reciben
    juce::uint32 event = 0;
    std::atomic<float> uiVelocity { 0.8f };

    // senal del pad seleccionado, para que las graficas se muevan con el audio
    static constexpr int scopeSize = 8192;
    std::atomic<float> scopeIn[scopeSize] {}, scopeOut[scopeSize] {}, reduction { 0 };
    std::atomic<juce::uint32> scopeCount { 0 };
    std::atomic<int> scopePad { 0 };
    double sampleRate() const { return rate; }

    // --- Deshacer / rehacer (solo hilo de interfaz) ---
    struct Snapshot { juce::MemoryBlock state; juce::ReferenceCountedArray<Sample> samples; };
    void commit()   // guarda un paso si algo cambio
    {
        Snapshot now;
        writeState(now.state);
        for (auto& p : pads)   // solo las muestras en uso, para liberar las viejas
            for (int i = 0; i < p.numLayers; ++i)
                if (p.layers[i].sample != nullptr) now.samples.addIfNotAlreadyThere(p.layers[i].sample.get());
        if (seenGeneration != generation.load())   // el DAW cargo otro proyecto
        {
            seenGeneration = generation.load();
            past.clear(); future.clear(); current = now;
            return;
        }
        if (now.state == current.state) return;
        if (current.state.isEmpty()) { current = now; return; }   // el primer estado no es un paso
        past.push_back(current);
        if (past.size() > 100) past.erase(past.begin());
        future.clear();
        current = now;
    }
    void undo() { commit(); step(past, future); }
    void redo() { commit(); step(future, past); }
    int loadedSamples() const { return owned.size(); }
    bool canUndo() const { return ! past.empty(); }
    bool canRedo() const { return ! future.empty(); }

    void splitVelocity(int pad)   // reparte 1-127 entre las capas, en orden
    {
        auto& p = pads[pad];
        for (int i = 0; i < p.numLayers; ++i)
        {
            p.layers[i].velLo = 1 + i * 127 / p.numLayers;
            p.layers[i].velHi = (i + 1) * 127 / p.numLayers;
        }
        changed.sendChangeMessage();
    }

    // varios pads pueden compartir nota: suenan juntos
    void setNote(int pad, int note) { pads[pad].note = note; }
    void setEnvelope(int pad, const Envelope& e) { const juce::SpinLock::ScopedLockType sl(lock); pads[pad].env = e; }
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
        for (const auto& set : l.outputBuses)
            if (! set.isDisabled() && set != juce::AudioChannelSet::stereo()) return false;
        return l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
    }

    void processBlock(juce::AudioBuffer<float>& out, juce::MidiBuffer& midi) override
    {
        juce::ScopedNoDenormals noDenormals;
        out.clear();
        const juce::SpinLock::ScopedLockType sl(lock);   // la interfaz solo lo retiene un instante

        if (const auto wanted = previewLayers.exchange(0))
        {
            const int pad = previewPad.load();
            if (previewCut.exchange(false))
                for (auto& v : voices) if (v.pad == pad) v.killStep = (float) (1.0 / (0.003 * rate));
            ++event;
            noteOn(pad, uiVelocity.load(), wanted);
        }
        const auto clicks = uiTriggers.exchange(0);
        for (int i = 0; i < numPads; ++i)
            if (clicks & (juce::uint64(1) << i)) { ++event; noteOn(i, uiVelocity.load()); }

        int done = 0;
        for (const auto meta : midi)
        {
            const auto m = meta.getMessage();
            const int t = juce::jlimit(done, out.getNumSamples(), meta.samplePosition);
            render(out, done, t - done);
            done = t;
            if (m.isAllSoundOff() || m.isAllNotesOff()) { for (auto& v : voices) v.stop(); }
            else if (m.isNoteOnOrOff())
            {
                const int learn = learnPad.load();
                if (m.isNoteOn() && learn >= 0)
                {
                    const auto others = learnMask.load();
                    for (int i = 0; i < numPads; ++i) if (i == learn || (others & (juce::uint64(1) << i)) != 0) setNote(i, m.getNoteNumber());
                    learnPad = -1;
                }
                if (m.isNoteOn()) ++event;
                for (int pad = 0; pad < numPads; ++pad)
                {
                    if (pads[pad].note.load() != m.getNoteNumber()) continue;
                    if (m.isNoteOn()) noteOn(pad, m.getFloatVelocity());
                    else if (pads[pad].v[Gate] > 0.5f && pads[pad].v[FormaOn] > 0.5f)
                        for (auto& v : voices) if (v.pad == pad) v.releasing = true;
                }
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
    // Intercambia dos pads con sus muestras y ajustes. La nota MIDI se queda en su posicion.
    void swapPads(int a, int b)
    {
        if (a == b || a < 0 || b < 0 || a >= numPads || b >= numPads) return;
        {
            const juce::SpinLock::ScopedLockType sl(lock);
            for (auto& v : voices) if (v.pad == a || v.pad == b) v.stop();
            auto &x = pads[a], &y = pads[b];
            for (int k = 0; k < numSettings; ++k) { const float t = x.v[k]; x.v[k] = y.v[k].load(); y.v[k] = t; }
            for (int i = 0; i < juce::jmax(x.numLayers, y.numLayers); ++i)
            {
                Layer t;
                t.copyFrom(x.layers[i]); x.layers[i].copyFrom(y.layers[i]); y.layers[i].copyFrom(t);
            }
            std::swap(x.numLayers, y.numLayers);
            std::swap(x.env, y.env);
            std::swap(x.name, y.name);
            const auto c = x.colour.load(); x.colour = y.colour.load(); y.colour = c;
            x.next = y.next = 0; x.last = y.last = -1;
            fx[a].reset(); fx[b].reset();
        }
        changed.sendChangeMessage();
    }
    // Duplica el pad con muestras y ajustes. El destino conserva su nota MIDI.
    void copyPad(int from, int to)
    {
        if (from == to || from < 0 || to < 0 || from >= numPads || to >= numPads) return;
        {
            const juce::SpinLock::ScopedLockType sl(lock);
            for (auto& v : voices) if (v.pad == to) v.stop();
            auto &x = pads[from], &y = pads[to];
            for (int k = 0; k < numSettings; ++k) y.v[k] = x.v[k].load();
            for (int i = 0; i < juce::jmax(x.numLayers, y.numLayers); ++i)
            {
                if (i < x.numLayers) y.layers[i].copyFrom(x.layers[i]); else y.layers[i].sample = nullptr;
            }
            y.numLayers = x.numLayers;
            y.env = x.env;
            y.name = x.name;
            y.colour = x.colour.load();
            y.next = 0; y.last = -1;
            fx[to].reset();
        }
        purge();
        changed.sendChangeMessage();
    }
    // --- Copiar y pegar ajustes (no copia las muestras) ---
    struct Clipboard { juce::String what; std::vector<std::pair<int, float>> values; bool hasEnvelope = false; Envelope env; };
    Clipboard clipboard;
    void copySettings(int pad, const juce::String& what, const std::vector<int>& ids, bool withEnvelope = false)
    {
        clipboard = { what, {}, withEnvelope, pads[pad].env };
        for (int id : ids) clipboard.values.push_back({ id, pads[pad].v[id].load() });
    }
    void pasteSettings(int pad)
    {
        for (const auto& value : clipboard.values) pads[pad].v[value.first] = value.second;
        if (clipboard.hasEnvelope) setEnvelope(pad, clipboard.env);
        changed.sendChangeMessage();
    }
    void clearPad(int pad)
    {
        while (pads[pad].numLayers > 0) removeLayer(pad, 0);
        { const juce::SpinLock::ScopedLockType sl(lock); pads[pad].reset(); }
        pads[pad].name.clear();
        changed.sendChangeMessage();
    }

    void getStateInformation(juce::MemoryBlock& dest) override
    {
        if (projectDir != juce::File()) collectSamples();   // al guardar el proyecto en el DAW
        const juce::SpinLock::ScopedLockType sl(lock);
        writeState(dest, true);
    }
    void setStateInformation(const void* data, int size) override
    {
        if (auto xml = getXmlFromBinary(data, size); xml != nullptr && xml->hasTagName("PadForge"))
        {
            const auto folder = xml->getStringAttribute("project");
            projectDir = juce::File::isAbsolutePath(folder) ? juce::File(folder) : juce::File();
        }
        applyState(data, size);
        ++generation;
    }
    void applyState(const void* data, int size)
    {
        auto xml = getXmlFromBinary(data, size);
        if (xml == nullptr || ! xml->hasTagName("PadForge")) return;
        master = (float) juce::jlimit(-48.0, 12.0, xml->getDoubleAttribute("master"));
        presetName = xml->getStringAttribute("preset");
        const auto from = xml->getStringAttribute("presetFile");
        presetFile = juce::File::isAbsolutePath(from) ? juce::File(from) : juce::File();
        const bool oldChoke = xml->getIntAttribute("v", 1) < 2;   // antes Self era el 9
        for (int i = 0; i < numPads; ++i) { clearPad(i); pads[i].note = firstNote + i; pads[i].colour = 0; pads[i].name.clear(); }
        for (auto* e : xml->getChildIterator())
        {
            const int i = e->getIntAttribute("n", -1);
            if (i < 0 || i >= numPads) continue;
            for (int k = 0; k < numSettings; ++k)
                pads[i].v[k] = juce::jlimit(settings[k].min, settings[k].max,
                                            (float) e->getDoubleAttribute(settings[k].id, settings[k].def));
            if (oldChoke && juce::roundToInt(pads[i].v[Choke].load()) == 9) pads[i].v[Choke] = (float) chokeSelf;
            pads[i].note = juce::jlimit(0, 127, e->getIntAttribute("note", firstNote + i));
            pads[i].name = e->getStringAttribute("name");
            pads[i].colour = (juce::uint32) e->getStringAttribute("colour").getHexValue32();
            Envelope env;
            int points = 0;
            for (auto* l : e->getChildIterator())
            {
                if (l->hasTagName("point"))
                {
                    if (points >= Envelope::maxPoints) continue;
                    env.x[points] = juce::jlimit(0.0f, 1.0f, (float) l->getDoubleAttribute("x"));
                    env.y[points] = juce::jlimit(0.0f, 1.0f, (float) l->getDoubleAttribute("y"));
                    env.c[points] = juce::jlimit(-1.0f, 1.0f, (float) l->getDoubleAttribute("c"));
                    ++points;
                    continue;
                }
                const auto path = l->getStringAttribute("file");
                if (pads[i].numLayers >= maxLayers || ! juce::File::isAbsolutePath(path)) continue;
                addLayer(i, read(juce::File(path)), path,
                         (float) l->getDoubleAttribute("vol"), (float) l->getDoubleAttribute("pitch"));
                auto& layer = pads[i].layers[pads[i].numLayers - 1];
                layer.pan = juce::jlimit(-1.0f, 1.0f, (float) l->getDoubleAttribute("pan"));
                layer.mono = l->getIntAttribute("mono") != 0;
                layer.invert = l->getIntAttribute("inv") != 0;
                layer.velLo = juce::jlimit(1, 127, l->getIntAttribute("lo", 1));
                layer.velHi = juce::jlimit(1, 127, l->getIntAttribute("hi", 127));
            }
            if (points >= 2) { env.n = points; setEnvelope(i, env); }
        }
        changed.sendChangeMessage();
    }

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Sample Drum"; }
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
    std::atomic<int> generation { 0 };
    int seenGeneration = -1;
    Snapshot current;
    std::vector<Snapshot> past, future;

    void step(std::vector<Snapshot>& from, std::vector<Snapshot>& to)
    {
        if (from.empty()) return;
        to.push_back(current);
        current = from.back();
        from.pop_back();
        applyState(current.state.getData(), (int) current.state.getSize());
        purge();
    }
    void writeState(juce::MemoryBlock& dest, bool forHost = false)
    {
        juce::XmlElement xml("PadForge");
        xml.setAttribute("master", (double) master.load());
        xml.setAttribute("preset", presetName);
        xml.setAttribute("presetFile", presetFile.getFullPathName());
        xml.setAttribute("v", 2);
        if (forHost && projectDir != juce::File()) xml.setAttribute("project", projectDir.getFullPathName());
        for (int i = 0; i < numPads; ++i)
        {
            auto* e = xml.createNewChildElement("pad");
            e->setAttribute("n", i);
            e->setAttribute("name", pads[i].name);
            e->setAttribute("note", pads[i].note.load());
            e->setAttribute("colour", juce::String::toHexString((int) pads[i].colour.load()));
            const auto& env = pads[i].env;
            for (int k = 0; k < env.n; ++k)
            {
                auto* pt = e->createNewChildElement("point");
                pt->setAttribute("x", (double) env.x[k]);
                pt->setAttribute("y", (double) env.y[k]);
                pt->setAttribute("c", (double) env.c[k]);
            }
            for (int k = 0; k < numSettings; ++k) e->setAttribute(settings[k].id, (double) pads[i].v[k].load());
            for (int j = 0; j < pads[i].numLayers; ++j)
            {
                auto* l = e->createNewChildElement("layer");
                l->setAttribute("file", pads[i].layers[j].path);
                l->setAttribute("vol", (double) pads[i].layers[j].vol.load());
                l->setAttribute("pitch", (double) pads[i].layers[j].pitch.load());
                l->setAttribute("pan", (double) pads[i].layers[j].pan.load());
                l->setAttribute("mono", (int) pads[i].layers[j].mono.load());
                l->setAttribute("inv", (int) pads[i].layers[j].invert.load());
                l->setAttribute("lo", pads[i].layers[j].velLo.load());
                l->setAttribute("hi", pads[i].layers[j].velHi.load());
            }
        }
        copyXmlToBinary(xml, dest);
    }

    Sample::Ptr read(const juce::File& f)
    {
        for (auto* known : owned)   // ya en memoria: no se vuelve a leer
            if (known->path == f.getFullPathName() && (! f.existsAsFile() || known->modified == f.getLastModificationTime()))
                return known;
        std::unique_ptr<juce::AudioFormatReader> r(formats.createReaderFor(f));
        if (r == nullptr || r->lengthInSamples < 2 || r->sampleRate <= 0) return nullptr;
        const auto length = (int) juce::jmin<juce::int64>(r->lengthInSamples, (juce::int64) (r->sampleRate * 60));
        Sample::Ptr s = new Sample();
        s->data.setSize((int) juce::jlimit(1u, 2u, r->numChannels), length);
        if (! r->read(&s->data, 0, length, 0, true, true)) return nullptr;
        s->rate = r->sampleRate;
        s->path = f.getFullPathName();
        s->modified = f.getLastModificationTime();
        return s;
    }
    void addLayer(int pad, Sample::Ptr s, const juce::String& path, float vol, float pitch)
    {
        if (s != nullptr) owned.addIfNotAlreadyThere(s.get());
        {
            const juce::SpinLock::ScopedLockType sl(lock);
            auto& l = pads[pad].layers[pads[pad].numLayers];
            l.sample = s; l.path = path; l.vol = vol; l.pitch = pitch; l.mono = false; l.invert = false; l.velLo = 1; l.velHi = 127;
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

    // only: capas concretas (escucha), sin mirar velocidad ni modo
    void noteOn(int pad, float velocity, juce::uint32 only = 0)
    {
        auto& p = pads[pad];
        int usable[maxLayers], n = 0;
        const int midiVel = juce::jlimit(1, 127, juce::roundToInt(velocity * 127.0f));
        for (int i = 0; i < p.numLayers; ++i)
            if (p.layers[i].sample != nullptr && (only != 0 ? (only & (1u << i)) != 0
                                                   : midiVel >= p.layers[i].velLo && midiVel <= p.layers[i].velHi)) usable[n++] = i;
        if (n == 0) return;
        hits.fetch_or(juce::uint64(1) << pad);

        const int group = juce::roundToInt(p.v[Choke].load());
        for (auto& v : voices)
            if (v.active() && v.event != event && group > 0 && ! (only != 0 && v.pad == pad)
                && (group == chokeSelf ? v.pad == pad : juce::roundToInt(pads[v.pad].v[Choke].load()) == group))
                v.killStep = (float) (1.0 / (0.003 * rate));

        // la humanizacion se sortea una vez por golpe, igual para todas las capas
        const float human = p.v[HumOn] > 0.5f ? 1.0f : 0.0f;
        const float vel = velocity * (1.0f - human * p.v[HumVel] * random.nextFloat() * 0.7f);
        const float pitch = human * p.v[HumPitch] * bipolar() * 2.0f;                 // +-2 semitonos
        const float pan = human * p.v[HumPan] * bipolar();
        const float start = human * p.v[HumStart] * random.nextFloat() * 0.1f;        // hasta 10 %
        const int delay = (int) (human * p.v[HumTime] * random.nextFloat() * 0.03 * rate);  // hasta 30 ms

        const auto play = [&](int layer)
        {
            Voice* slot = &voices[0];
            for (auto& v : voices) if (! v.active()) { slot = &v; break; }
            *slot = Voice();
            slot->event = event;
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
        if (mode == 0 || only != 0)          // All Tight: todas las capas a la vez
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
                const bool watched = pad == scopePad.load();
                const auto position = scopeCount.load();
                const auto capture = [&](std::atomic<float>* target)
                {
                    for (int n = 0; n < size; ++n)
                        target[(position + (juce::uint32) n) % scopeSize] = 0.5f * (scratch.getSample(0, n) + scratch.getSample(1, n));
                };
                if (watched) capture(scopeIn);
                fx[pad].process(pads[pad], scratch.getArrayOfWritePointers(), size, rate);
                if (watched)
                {
                    capture(scopeOut);
                    reduction = fx[pad].comp;
                    scopeCount = position + (juce::uint32) size;
                }
                const float gain = juce::Decibels::decibelsToGain(pads[pad].v[Volume].load());
                // si el DAW no tiene activada esa salida, el pad suena por la principal
                int bus = juce::roundToInt(pads[pad].v[Out].load());
                if (bus >= getBusCount(false) || getChannelCountOfBus(false, bus) != 2) bus = 0;
                auto target = getBusBuffer(out, false, bus);
                for (int ch = 0; ch < 2; ++ch) target.addFrom(ch, startSample + offset, scratch, ch, 0, size, gain);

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
        const bool forma = p.v[FormaOn] > 0.5f;   // en bypass: sin attack, decay, reverse ni gate
        const bool reverse = forma && p.v[Reverse] > 0.5f;
        const double first = reverse ? regionStart : regionStart + skip;
        const double step = std::pow(2.0, (p.v[Pitch].load() + p.layers[v.layer].pitch.load() + v.pitchOffset) / 12.0)
                            * v.sample->rate / rate;
        const auto& layer = p.layers[v.layer];
        const bool mono = layer.mono.load() && data.getNumChannels() > 1;
        const float gain = juce::Decibels::decibelsToGain(layer.vol.load()) * v.velocity * (layer.invert.load() ? -1.0f : 1.0f);
        const float angle = (juce::jlimit(-1.0f, 1.0f, p.v[Pan].load() + p.layers[v.layer].pan.load() + v.panOffset) + 1.0f) * pi * 0.25f;
        const float panGain[2] = { std::cos(angle) * 1.41421356f, std::sin(angle) * 1.41421356f };
        const float attack = forma ? p.v[Attack].load() : 0.0f, decay = forma ? p.v[Decay].load() : 8.0f;
        const float fall = decay < 7.999f ? (float) std::exp(std::log(0.001) / (decay * rate)) : 1.0f;
        const float up = attack > 0 ? (float) (1.0 / (attack * rate)) : 1.0f;
        const float down = (float) (1.0 / (0.05 * rate));   // soltar en modo gate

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
            if (v.env >= 1.0f || attack <= 0 || v.releasing) v.level *= fall;
            if (v.level < 0.001f) { v.stop(); break; }
            if (v.killStep > 0)
            {
                v.kill -= v.killStep;
                if (v.kill <= 0.0f) { v.stop(); break; }
            }
            // fundido corto al final de la region para evitar clics
            const float fade = (float) juce::jmin(1.0, (span - v.pos) / (64.0 * step));
            const double at = reverse ? first + span - v.pos : first + v.pos;
            const int i0 = juce::jlimit(0, len - 1, (int) at), i1 = juce::jmin(len - 1, i0 + 1);
            const float frac = (float) juce::jlimit(0.0, 1.0, at - i0);
            const float shape = gain * v.level * p.env.at((float) ((v.pos + skip) / region));
            for (int ch = 0; ch < 2; ++ch)
            {
                const auto* src = data.getReadPointer(juce::jmin(ch, data.getNumChannels() - 1));
                float x = src[i0] + frac * (src[i1] - src[i0]);
                if (mono)
                {
                    const auto* a = data.getReadPointer(0);
                    const auto* b = data.getReadPointer(1);
                    x = 0.5f * (a[i0] + b[i0] + frac * (a[i1] - a[i0] + b[i1] - b[i0]));
                }
                scratch.addSample(ch, n, x * shape * panGain[ch] * v.env * v.kill * fade);
            }
            v.pos += step;
        }
    }
};

#include "Editor.h"

juce::AudioProcessorEditor* Processor::createEditor() { return new Editor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new Processor(); }
