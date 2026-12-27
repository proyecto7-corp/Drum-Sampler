# PadForge 0.1: sampler de percusión VST3 (64 pads)

## Cómo obtener el plugin para Windows o Mac sin instalar nada

1. Crea una cuenta gratis en https://github.com y un repositorio nuevo.
2. Sube **el contenido** de la carpeta PadForge (CMakeLists.txt debe quedar en la raíz).
   La carpeta `.github` está oculta en Mac y a veces no se sube. Si falta, usa
   "Add file > Create new file", escribe `.github/workflows/build.yml` y pega su contenido.
3. Abre la pestaña **Actions**, elige "Compilar VST3" y pulsa "Run workflow".
4. Cuando termine en verde, descarga `PadForge-Windows` o `PadForge-macOS` (sección Artifacts).

## Compilar en tu PC

Necesitas CMake, Git y Visual Studio 2022 con "Desarrollo para el escritorio con C++" (en Mac, Xcode).

    cmake -B build
    cmake --build build --config Release

El plugin queda en `build/PadForge_artefacts/Release/VST3/`.

## Instalar

- Windows: copia `PadForge.vst3` a `C:\Program Files\Common Files\VST3\`
- Mac: cópialo a `~/Library/Audio/Plug-Ins/VST3/`. Al no estar notarizado, si macOS lo
  bloquea, ejecuta: `xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/VST3/PadForge.vst3`

Después reescanea los plugins en tu DAW.

## Uso

- Arrastra una o varias muestras sobre un pad: se agregan como capas (máximo 16).
  "Quitar capa" elimina la elegida (los botones 1, 2, 3... eligen capa).
  Clic derecho en un pad: agregar muestras o vaciarlo.
- Arrastra los marcadores **S** y **E** sobre la onda para fijar inicio y final.
- Modo de capas: **All Tight** (suenan todas a la vez), **Round Robin** (una por golpe, en orden)
  o **Random** (al azar, sin repetir la anterior).
- Cada capa tiene volumen y tono propios. Inicio, final y envolvente son comunes al pad.
- Pestaña **Humanizar**: Velocity, Pitch (±2 st), Time (retraso hasta 30 ms), Pan y
  S Start (desplaza el inicio hasta 10 %). En 0 no hay variación.
- Pestaña **Efectos**, por pad y en este orden fijo: distorsión, filtro, EQ de 6 bandas,
  transient y compresor. El compresor actúa al bajar el Umbral o subir el Makeup.
- **Curva de volumen** (sobre la onda, entre S y E): doble clic crea un punto, se arrastra,
  clic derecho lo borra y los círculos huecos curvan cada tramo. "Reiniciar curva" la deja plana.
- **Mono** e **Inv. fase** se aplican a la capa elegida.
- **EQ** de 6 bandas (1 y 6 son shelf): arrastra los puntos, rueda del mouse para el ancho
  (bandas 2 a 5) y doble clic para reiniciar. El fondo muestra el espectro de la primera capa.
- **Color**: elige cualquier color para el pad.
- **Nota MIDI**: elígela en la lista, o pulsa "Detectar MIDI" y toca la nota en tu controlador.
  Si otro pad la usaba, los dos intercambian notas. Por defecto van de 36 a 99.
- Grupo corte: los pads con el mismo número (1 a 8) se cortan entre sí (hi-hats).
- Doble clic en una perilla la restablece.

## Limitaciones de esta versión

- El proyecto guarda las **rutas** de las muestras, no el audio: no muevas los archivos.
- Las perillas no se pueden automatizar desde el DAW.
- Cada muestra se limita a 60 segundos.
- Sin secuenciador, slicer, capas por velocidad, delay/reverb ni salidas múltiples.

## Licencia

Usa el framework JUCE (https://juce.com), que tiene su propia licencia (AGPLv3 o comercial).
Revísala antes de distribuir o vender el plugin.
