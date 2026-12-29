// Archivos del usuario: presets, recientes, carpetas, mapeo MIDI, atajos y nombres automaticos.
#pragma once

namespace lib
{
inline juce::File dataDir()
{
    return juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory).getChildFile("Sample Drum");
}
inline juce::File presetsDir()
{
    return juce::File::getSpecialLocation(juce::File::userDocumentsDirectory).getChildFile("Sample Drum").getChildFile("Presets");
}
constexpr const char* presetExt = ".sdpreset";

inline juce::StringArray readLines(const char* name)
{
    juce::StringArray lines;
    dataDir().getChildFile(name).readLines(lines);
    lines.removeEmptyStrings();
    return lines;
}
inline void writeLines(const char* name, const juce::StringArray& lines)
{
    dataDir().createDirectory();
    dataDir().getChildFile(name).replaceWithText(lines.joinIntoString("\n"));
}

// --- Usados recientemente ---
inline juce::Array<juce::File> recents()
{
    juce::Array<juce::File> files;
    for (const auto& line : readLines("recientes.txt"))
        if (juce::File::isAbsolutePath(line) && juce::File(line).existsAsFile()) files.add(juce::File(line));
    return files;
}
inline void addRecent(const juce::File& f)
{
    auto lines = readLines("recientes.txt");
    lines.removeString(f.getFullPathName());
    lines.insert(0, f.getFullPathName());
    while (lines.size() > 10) lines.remove(lines.size() - 1);
    writeLines("recientes.txt", lines);
}
inline void removeRecent(const juce::File& f)
{
    auto lines = readLines("recientes.txt");
    lines.removeString(f.getFullPathName());
    writeLines("recientes.txt", lines);
}
inline void clearRecents() { writeLines("recientes.txt", {}); }

// --- Carpetas: las de "Presets" mas las agregadas; "quitar" solo las saca de la lista ---
inline juce::Array<juce::File> folders()
{
    presetsDir().getChildFile("Artistas").createDirectory();
    const auto hidden = readLines("carpetas_ocultas.txt");
    auto list = presetsDir().findChildFiles(juce::File::findDirectories, false);
    for (const auto& line : readLines("carpetas.txt"))
        if (juce::File::isAbsolutePath(line) && juce::File(line).isDirectory()) list.addIfNotAlreadyThere(juce::File(line));
    for (int i = list.size(); --i >= 0;)
        if (hidden.contains(list[i].getFullPathName())) list.remove(i);
    list.sort();
    return list;
}
inline void addFolder(const juce::File& f)
{
    auto hidden = readLines("carpetas_ocultas.txt");
    hidden.removeString(f.getFullPathName());
    writeLines("carpetas_ocultas.txt", hidden);
    if (f.getParentDirectory() != presetsDir())
    {
        auto added = readLines("carpetas.txt");
        added.addIfNotAlreadyThere(f.getFullPathName());
        writeLines("carpetas.txt", added);
    }
}
inline void removeFolder(const juce::File& f)   // no borra nada del disco
{
    auto added = readLines("carpetas.txt");
    added.removeString(f.getFullPathName());
    writeLines("carpetas.txt", added);
    if (f.getParentDirectory() == presetsDir())
    {
        auto hidden = readLines("carpetas_ocultas.txt");
        hidden.addIfNotAlreadyThere(f.getFullPathName());
        writeLines("carpetas_ocultas.txt", hidden);
    }
}

// --- Mapeo MIDI ---
inline bool loadMidiMap(std::vector<int>& notes)
{
    const auto parts = juce::StringArray::fromTokens(dataDir().getChildFile("midi.txt").loadFileAsString(), " \n", "");
    if (parts.size() < (int) notes.size()) return false;
    for (size_t i = 0; i < notes.size(); ++i) notes[i] = juce::jlimit(0, 127, parts[(int) i].getIntValue());
    return true;
}
inline bool saveMidiMap(const std::vector<int>& notes)
{
    juce::StringArray parts;
    for (int n : notes) parts.add(juce::String(n));
    dataDir().createDirectory();
    return dataDir().getChildFile("midi.txt").replaceWithText(parts.joinIntoString(" "));
}
inline void forgetMidiMap() { dataDir().getChildFile("midi.txt").deleteFile(); }

// --- Atajos de teclado ---
struct Action { const char* id; const char* label; const char* def; };
enum ActionId
{
    actLayer1 = 0,
    actClear = 9, actUndo, actRedo, actSave, actLoad, actRename, actPlay, actPrevPad, actNextPad,
    actForma, actEfectos, actHumanizar, actBankA, actBankB, actBankC, actBankD, actDual,
    actName, actColour, actLearn, actReverse, actGate, actMono, actInvert, actCurve, actAdd, actRemove,
    numActions
};
static const Action actions[numActions] = {
    { "capa1", "Tocar muestra 1", "1" }, { "capa2", "Tocar muestra 2", "2" }, { "capa3", "Tocar muestra 3", "3" },
    { "capa4", "Tocar muestra 4", "4" }, { "capa5", "Tocar muestra 5", "5" }, { "capa6", "Tocar muestra 6", "6" },
    { "capa7", "Tocar muestra 7", "7" }, { "capa8", "Tocar muestra 8", "8" }, { "capa9", "Tocar muestra 9", "9" },
    { "vaciar", "Vaciar pad", "delete" }, { "deshacer", "Deshacer", "ctrl + Z" }, { "rehacer", "Rehacer", "ctrl + Y" },
    { "guardar", "Guardar preset", "" }, { "cargar", "Cargar preset", "" }, { "renombrar", "Renombrar automaticamente", "" },
    { "tocar", "Tocar el pad", "" }, { "anterior", "Pad anterior", "" }, { "siguiente", "Pad siguiente", "" },
    { "forma", "Ver Forma", "" }, { "efectos", "Ver Efectos", "" }, { "humanizar", "Ver Humanizar", "" },
    { "bancoa", "Banco A", "" }, { "bancob", "Banco B", "" }, { "bancoc", "Banco C", "" }, { "bancod", "Banco D", "" },
    { "dosbancos", "Ver dos bancos", "" }, { "nombre", "Escribir nombre del pad", "" }, { "color", "Color del pad", "" },
    { "midi", "Detectar MIDI", "" }, { "reverse", "Reverse", "" }, { "gate", "Gate", "" }, { "mono", "Mono", "" },
    { "fase", "Invertir fase", "" }, { "curva", "Restablecer curva", "" }, { "agregar", "Agregar muestra", "" },
    { "quitar", "Quitar capa", "" }
};

inline juce::KeyPress defaultKey(int a)
{
    const juce::String d(actions[a].def);
    if (d.isEmpty()) return {};
    if (d.startsWith("ctrl + ")) return juce::KeyPress(d.getLastCharacter(), juce::ModifierKeys::commandModifier, 0);
    return juce::KeyPress::createFromDescription(d);
}
inline bool sameKey(const juce::KeyPress& a, const juce::KeyPress& b)
{
    const auto code = [](const juce::KeyPress& k)
    {
        const int c = k.getKeyCode();
        return c > 0 && c < 256 ? (int) juce::CharacterFunctions::toUpperCase((juce::juce_wchar) c) : c;
    };
    const int mods = juce::ModifierKeys::commandModifier | juce::ModifierKeys::ctrlModifier
                   | juce::ModifierKeys::shiftModifier | juce::ModifierKeys::altModifier;
    return a.isValid() && b.isValid() && code(a) == code(b)
        && (a.getModifiers().getRawFlags() & mods) == (b.getModifiers().getRawFlags() & mods);
}

struct Shortcuts
{
    juce::KeyPress keys[numActions];
    void reset() { for (int i = 0; i < numActions; ++i) keys[i] = defaultKey(i); }
    void load()
    {
        reset();
        for (const auto& line : readLines("atajos.txt"))
            for (int i = 0; i < numActions; ++i)
                if (line.upToFirstOccurrenceOf("=", false, false) == actions[i].id)
                {
                    const auto parts = juce::StringArray::fromTokens(line.fromFirstOccurrenceOf("=", false, false), " ", "");
                    keys[i] = parts.size() == 2 && parts[0].getIntValue() != 0
                            ? juce::KeyPress(parts[0].getIntValue(), juce::ModifierKeys(parts[1].getIntValue()), 0) : juce::KeyPress();
                }
    }
    void save() const
    {
        juce::StringArray lines;
        for (int i = 0; i < numActions; ++i)
            lines.add(juce::String(actions[i].id) + "=" + juce::String(keys[i].getKeyCode()) + " "
                      + juce::String(keys[i].getModifiers().getRawFlags()));
        writeLines("atajos.txt", lines);
    }
    void assign(int a, const juce::KeyPress& k)   // una tecla solo sirve para una funcion
    {
        for (auto& other : keys) if (sameKey(other, k)) other = {};
        keys[a] = k;
        save();
    }
    int find(const juce::KeyPress& k) const
    {
        for (int i = 0; i < numActions; ++i) if (sameKey(keys[i], k)) return i;
        // equivalentes de fabrica: teclado numerico, Retroceso y Ctrl+Shift+Z
        const int code = k.getKeyCode();
        const bool plain = ! k.getModifiers().isAnyModifierKeyDown();
        const auto isDefault = [this](int a) { return sameKey(keys[a], defaultKey(a)); };
        for (int i = 0; i < 9; ++i)
            if (plain && code == juce::KeyPress::numberPad1 + i && isDefault(i)) return i;
        if (plain && code == juce::KeyPress::backspaceKey && isDefault(actClear)) return actClear;
        if (sameKey(k, juce::KeyPress('Z', juce::ModifierKeys::commandModifier | juce::ModifierKeys::shiftModifier, 0))
            && isDefault(actRedo)) return actRedo;
        return -1;
    }
    juce::String text(int a) const
    {
        return keys[a].isValid() ? keys[a].getTextDescription() : juce::String("-");
    }
};

// --- Nombre corto a partir del archivo: "01_HiHat-Closed.wav" -> "Hat Closed" ---
inline juce::String shortName(const juce::String& file)
{
    juce::String spaced;
    juce::juce_wchar last = 0;
    for (auto p = file.getCharPointer(); ! p.isEmpty();)
    {
        auto c = p.getAndAdvance();
        const bool boundary = (juce::CharacterFunctions::isUpperCase(c) && juce::CharacterFunctions::isLowerCase(last))
                           || (juce::CharacterFunctions::isDigit(c) && juce::CharacterFunctions::isLetter(last))
                           || (juce::CharacterFunctions::isLetter(c) && juce::CharacterFunctions::isDigit(last));
        if (boundary) spaced << ' ';
        // las vocales con tilde tambien son letras, sea cual sea el idioma del sistema
        spaced << juce::String::charToString(juce::CharacterFunctions::isLetterOrDigit(c) || (c >= 0xc0 && c <= 0xff) ? c : (juce::juce_wchar) ' ');
        last = c;
    }
    const auto original = juce::StringArray::fromTokens(spaced, " ", "");
    auto low = spaced.toLowerCase();
    for (const auto& pair : { std::pair<int, char> { 0xe1, 'a' }, { 0xe9, 'e' }, { 0xed, 'i' }, { 0xf3, 'o' }, { 0xfa, 'u' }, { 0xfc, 'u' },
                              { 0xc1, 'a' }, { 0xc9, 'e' }, { 0xcd, 'i' }, { 0xd3, 'o' }, { 0xda, 'u' }, { 0xdc, 'u' } })
        low = low.replaceCharacter((juce::juce_wchar) pair.first, (juce::juce_wchar) pair.second);
    auto words = juce::StringArray::fromTokens(low, " ", "");
    words.removeEmptyStrings();
    const auto has = [&words](const char* list)
    {
        for (const auto& w : juce::StringArray::fromTokens(list, " ", ""))
            if (words.contains(w)) return true;
        return false;
    };
    const auto all = " " + words.joinIntoString(" ") + " ";
    const auto pair = [&all](const char* two) { return all.contains(" " + juce::String(two) + " "); };

    juce::String name;
    const bool hat = has("hat hats hihat hihats hh chh ohh phh charles contratiempo") || pair("hi hat");
    if (hat) name = "Hat";
    else if (has("rim rimshot rims sidestick aro") || pair("side stick")) name = "Rim";
    else if (has("snare snares snr sd sn caja redoblante tarola")) name = "Snare";
    else if (has("kick kicks kik kck kk bd bombo kickdrum bassdrum") || pair("bass drum")) name = "Kick";
    else if (has("clap claps clp palma palmas")) name = "Clap";
    else if (has("snap snaps chasquido")) name = "Snap";
    else if (has("timbal timbales timbale paila")) name = "Timbal";
    else if (has("conga congas tumba tumbadora quinto")) name = "Conga";
    else if (has("bongo bongos bongoe")) name = "Bongo";
    else if (has("crash")) name = "Crash";
    else if (has("ride")) name = "Ride";
    else if (has("splash")) name = "Splash";
    else if (has("china")) name = "China";
    else if (has("cowbell campana cencerro bell campanas") || pair("cow bell")) name = "Campana";
    else if (has("cymbal cymbals cym platillo platillos")) name = "Platillo";
    else if (has("tom toms")) name = "Tom";
    else if (has("shaker shakers shk")) name = "Shaker";
    else if (has("tambourine tamb tambo pandereta")) name = "Pandereta";
    else if (has("clave claves")) name = "Clave";
    else if (has("cabasa")) name = "Cabasa";
    else if (has("maraca maracas")) name = "Maraca";
    else if (has("guiro")) name = "Guiro";
    else if (has("block woodblock blocks")) name = "Block";
    else if (has("cajon")) name = "Cajon";
    else if (has("triangle triangulo")) name = "Triangulo";
    else if (has("agogo")) name = "Agogo";
    else if (has("perc percussion percusion")) name = "Perc";
    else if (has("808")) name = "808";
    else if (has("bass bajo sub")) name = "Bass";
    else if (has("vox vocal vocals voz")) name = "Vox";
    else if (has("fx sfx riser impact sweep")) name = "FX";

    if (name.isEmpty())   // sin instrumento reconocible: las dos primeras palabras
    {
        juce::StringArray kept;
        for (const auto& w : original)
            if (w.isNotEmpty() && ! w.containsOnly("0123456789") && kept.size() < 2) kept.add(w.substring(0, 1).toUpperCase() + w.substring(1));
        return kept.isEmpty() ? file.substring(0, 12) : kept.joinIntoString(" ").substring(0, 12).trim();
    }
    if (name != "Kick" && name != "Snare" && name != "808" && name != "Bass" && name != "Vox" && name != "FX")
    {
        const bool hiHatPair = pair("hi hat");
        const bool hi = has("high alto alta agudo aguda quinto") || (words.contains("hi") && ! hiHatPair)
                     || (hiHatPair && words.indexOf("hi", false, words.indexOf("hi") + 1) >= 0);
        if (hat)
        {
            if (has("open opened abierto abierta op ohh")) name << " Open";
            else if (has("pedal foot phh")) name << " Pedal";
            else if (has("closed close cerrado cerrada cl chh clsd")) name << " Closed";
        }
        else
        {
            if (hi) name << " Hi";
            else if (has("mid medio middle")) name << " Mid";
            else if (has("lo low bajo baja grave floor tumba")) name << " Lo";
            if (has("open opened abierto abierta")) name << " Open";
            else if (has("slap")) name << " Slap";
            else if (has("mute muted tapado closed cerrado cerrada")) name << " Mute";
            else if (name.startsWith("Ride") && has("bell campana")) name << " Bell";
        }
    }
    return name;
}
}
