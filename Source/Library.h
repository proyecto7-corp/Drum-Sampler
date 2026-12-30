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

// --- Preset Default: el que se abre en cada instancia nueva ---
inline juce::File defaultPreset()
{
    const auto lines = readLines("default.txt");
    if (! lines.isEmpty())
    {
        if (lines[0] == "-") return {};
        if (juce::File::isAbsolutePath(lines[0]) && juce::File(lines[0]).existsAsFile()) return juce::File(lines[0]);
    }
    const auto named = presetsDir().getChildFile("Artistas").getChildFile(juce::String("Default") + presetExt);
    return named.existsAsFile() ? named : juce::File();
}
inline void setDefaultPreset(const juce::File& f)
{
    writeLines("default.txt", juce::StringArray(f == juce::File() ? juce::String("-") : f.getFullPathName()));
}

// --- Colores: nueve fijos (teclas 1-9) mas los que agregue el usuario ---
static const juce::uint32 padColours[9] = { 0xffe4636f, 0xffee8a4a, 0xffe8c04a, 0xff86c95a, 0xff3ccfa8,
                                            0xff46b4e6, 0xff6b86f0, 0xffa676e8, 0xffe56fb4 };
inline juce::Array<juce::uint32> customColours()
{
    juce::Array<juce::uint32> list;
    for (const auto& line : readLines("colores.txt")) list.addIfNotAlreadyThere((juce::uint32) line.getHexValue32());
    return list;
}
inline void saveCustomColours(const juce::Array<juce::uint32>& list)
{
    juce::StringArray lines;
    for (auto c : list) lines.add(juce::String::toHexString((int) c));
    writeLines("colores.txt", lines);
}

inline juce::File findPreset(const juce::String& name)
{
    if (name.isEmpty()) return {};
    auto roots = juce::Array<juce::File>(presetsDir());
    for (const auto& line : readLines("carpetas.txt"))
        if (juce::File::isAbsolutePath(line)) roots.add(juce::File(line));
    for (const auto& root : roots)
        for (const auto& f : root.findChildFiles(juce::File::findFiles, true, juce::String("*") + presetExt))
            if (f.getFileNameWithoutExtension() == name) return f;
    return {};
}
// Cambia el nombre del archivo original y lo actualiza en recientes y en Default
inline juce::File renamePreset(const juce::File& from, const juce::String& name)
{
    const auto to = from.getSiblingFile(name + presetExt);
    if (to.getFileName() == from.getFileName()) return from;
    if (to.getFileName().equalsIgnoreCase(from.getFileName()))   // solo cambian mayusculas
    {
        const auto temp = from.getSiblingFile(name + ".tmp-rename");
        if (! from.moveFileTo(temp) || ! temp.moveFileTo(to)) return {};
    }
    else if (to.existsAsFile() || ! from.moveFileTo(to)) return {};
    for (const char* list : { "recientes.txt", "default.txt" })
    {
        auto lines = readLines(list);
        for (auto& line : lines) if (line == from.getFullPathName()) line = to.getFullPathName();
        if (! lines.isEmpty()) writeLines(list, lines);
    }
    return to;
}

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
    actColor1, actNoColour = actColor1 + 9, actPad1, actLayer10 = actPad1 + 16, actCompact = actLayer10 + 7, actChoke0, actChokeSelf = actChoke0 + 11,
    actOnForma, actOnFx, actOnHum, actSplit, actCollect, numActions
};
static const Action actions[numActions] = {
    { "capa1", "Tocar muestra 1", "" }, { "capa2", "Tocar muestra 2", "" }, { "capa3", "Tocar muestra 3", "" },
    { "capa4", "Tocar muestra 4", "" }, { "capa5", "Tocar muestra 5", "" }, { "capa6", "Tocar muestra 6", "" },
    { "capa7", "Tocar muestra 7", "" }, { "capa8", "Tocar muestra 8", "" }, { "capa9", "Tocar muestra 9", "" },
    { "vaciar", "Vaciar pad", "delete" }, { "deshacer", "Deshacer", "ctrl + Z" }, { "rehacer", "Rehacer", "ctrl + Y" },
    { "guardar", "Guardar preset", "" }, { "cargar", "Cargar preset", "" }, { "renombrar", "Renombrar", "" },
    { "tocar", "Tocar el pad", "" }, { "anterior", "Pad anterior", "" }, { "siguiente", "Pad siguiente", "" },
    { "forma", "Ver Forma", "" }, { "efectos", "Ver Efectos", "" }, { "humanizar", "Ver Humanizar", "" },
    { "bancoa", "Banco A", "" }, { "bancob", "Banco B", "" }, { "bancoc", "Banco C", "" }, { "bancod", "Banco D", "" },
    { "dosbancos", "Juntar bancos", "" }, { "nombre", "Nombrar", "" }, { "color", "Abrir / cerrar ventana de color", "" },
    { "midi", "Detectar MIDI", "" }, { "reverse", "Reverse", "" }, { "gate", "Gate", "" }, { "mono", "Activar / desactivar Mono", "" },
    { "fase", "Activar / desactivar Inv. fase", "" }, { "curva", "Restablecer curva", "" }, { "agregar", "Agregar muestra", "" },
    { "quitar", "Quitar capa", "" },
    { "color1", "Color 1", "1" },
    { "color2", "Color 2", "2" },
    { "color3", "Color 3", "3" },
    { "color4", "Color 4", "4" },
    { "color5", "Color 5", "5" },
    { "color6", "Color 6", "6" },
    { "color7", "Color 7", "7" },
    { "color8", "Color 8", "8" },
    { "color9", "Color 9", "9" },
    { "color0", "Sin color", "0" },
    { "pad1", "Tocar Pad 1", "" },
    { "pad2", "Tocar Pad 2", "" },
    { "pad3", "Tocar Pad 3", "" },
    { "pad4", "Tocar Pad 4", "" },
    { "pad5", "Tocar Pad 5", "" },
    { "pad6", "Tocar Pad 6", "" },
    { "pad7", "Tocar Pad 7", "" },
    { "pad8", "Tocar Pad 8", "" },
    { "pad9", "Tocar Pad 9", "" },
    { "pad10", "Tocar Pad 10", "" },
    { "pad11", "Tocar Pad 11", "" },
    { "pad12", "Tocar Pad 12", "" },
    { "pad13", "Tocar Pad 13", "" },
    { "pad14", "Tocar Pad 14", "" },
    { "pad15", "Tocar Pad 15", "" },
    { "pad16", "Tocar Pad 16", "" },
    { "capa10", "Tocar muestra 10", "" },
    { "capa11", "Tocar muestra 11", "" },
    { "capa12", "Tocar muestra 12", "" },
    { "capa13", "Tocar muestra 13", "" },
    { "capa14", "Tocar muestra 14", "" },
    { "capa15", "Tocar muestra 15", "" },
    { "capa16", "Tocar muestra 16", "" },
    { "ocultar", "Ocultar edici\xc3\xb3n", "" },
    { "choke0", "Choke Off", "" },
    { "choke1", "Choke 1", "" },
    { "choke2", "Choke 2", "" },
    { "choke3", "Choke 3", "" },
    { "choke4", "Choke 4", "" },
    { "choke5", "Choke 5", "" },
    { "choke6", "Choke 6", "" },
    { "choke7", "Choke 7", "" },
    { "choke8", "Choke 8", "" },
    { "choke9", "Choke 9", "" },
    { "choke10", "Choke 10", "" },
    { "choke11", "Choke Self", "" },
    { "onforma", "Activar / desactivar Forma", "" }, { "onfx", "Activar / desactivar Efectos", "" },
    { "onhum", "Activar / desactivar Humanizar", "" }, { "repartir", "Activar Repartir", "" },
    { "copiar", "Copiar archivos originales", "ctrl + S" }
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
        const auto lines = readLines("atajos.txt");
        bool recent = lines.isEmpty();   // los archivos anteriores no tenian los colores
        for (const auto& line : lines) recent = recent || line.startsWith("color1=");
        bool stored[numActions] {};
        for (const auto& line : lines)
            for (int i = 0; i < numActions; ++i)
                if (line.upToFirstOccurrenceOf("=", false, false) == actions[i].id)
                {
                    const auto parts = juce::StringArray::fromTokens(line.fromFirstOccurrenceOf("=", false, false), " ", "");
                    const int code = parts.size() == 2 ? parts[0].getIntValue() : 0;
                    if (! recent && i < 9 && code == '1' + i) continue;   // los numeros pasan a ser colores
                    keys[i] = code != 0 ? juce::KeyPress(code, juce::ModifierKeys(parts[1].getIntValue()), 0) : juce::KeyPress();
                    stored[i] = true;
                }
        for (int i = 0; i < numActions; ++i)   // una tecla elegida por el usuario gana a la de fabrica
            for (int k = 0; ! stored[i] && k < numActions; ++k)
                if (stored[k] && sameKey(keys[k], keys[i])) keys[i] = {};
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
        // equivalentes de fabrica: teclado numerico, Retroceso, Ctrl+Shift+Z y numeros con Shift o Ctrl
        const int code = k.getKeyCode();
        const bool plain = ! k.getModifiers().isAnyModifierKeyDown();
        const auto isDefault = [this](int a) { return sameKey(keys[a], defaultKey(a)); };
        for (int n = 0; n <= 9; ++n)
        {
            const int a = n == 0 ? (int) actNoColour : actColor1 + n - 1;
            if ((code == juce::KeyPress::numberPad0 + n || code == '0' + n) && isDefault(a)) return a;
        }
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
