# Sample Drum 1.0: sampler de percusión VST3 (64 pads)

## Cómo obtener el plugin para Windows o Mac sin instalar nada

1. Crea una cuenta gratis en https://github.com y un repositorio nuevo.
2. Sube **el contenido** de la carpeta PadForge (CMakeLists.txt debe quedar en la raíz).
   La carpeta `.github` está oculta en Mac y a veces no se sube. Si falta, usa
   "Add file > Create new file", escribe `.github/workflows/build.yml` y pega su contenido.
3. Abre la pestaña **Actions**, elige "Compilar VST3" y pulsa "Run workflow".
4. Cuando termine en verde, descarga `SampleDrum-Windows` o `SampleDrum-macOS` (sección Artifacts).

## Compilar en tu PC

Necesitas CMake, Git y Visual Studio 2022 con "Desarrollo para el escritorio con C++" (en Mac, Xcode).

    cmake -B build
    cmake --build build --config Release

El plugin queda en `build/PadForge_artefacts/Release/VST3/`.

## Instalar

- Windows: copia `Sample Drum.vst3` a `C:\Program Files\Common Files\VST3\`
- Mac: cópialo a `~/Library/Audio/Plug-Ins/VST3/`. Al no estar notarizado, si macOS lo
  bloquea, ejecuta: `xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/VST3/Sample Drum.vst3`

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
- **Choke**: los pads con el mismo número (1 a 8) se cortan entre sí (hi-hats); con número, el pad también
  se corta a sí mismo. En 0 los golpes se superponen.
- Doble clic en una perilla la restablece.

## Curva, EQ, MIDI, color y velocity

- **Curva de volumen** (sobre la onda, entre S y E): doble clic crea un punto, se arrastra para moverlo,
  clic derecho lo borra. El círculo hueco curva el tramo. "Reiniciar curva" la deja plana.
- **Mono** e **Inv. fase** se aplican a la capa elegida.
- **EQ**: arrastra los 6 puntos; la rueda cambia el ancho (puntos 2 a 5); doble clic reinicia.
- **Filtro, perilla Curva**: pendiente del corte, de suave (0) a muy pronunciada (1).
- **Color**, **Nota** y **Detectar MIDI**: color libre y cualquier nota por pad. Al detectar, toca la nota
  en tu controlador. Si otro pad ya la usaba, intercambian las notas.
- **Velocity por capa**: fija el rango de cada capa o pulsa "Repartir". Un golpe solo dispara las capas
  cuyo rango lo incluye. Al hacer clic en un pad, más arriba suena más fuerte.

## Novedades de Sample Drum 1.0

- Clic derecho en un pad > **Nombre**, o clic en el nombre bajo las perillas.
- Bajo el nombre: color, detectar MIDI y nota (iconos; el nombre sale al pasar el mouse).
- **Forma**: Attack y Decay (en "Max" no decae), con Gate y Reverse debajo.
- Curva de volumen: un clic crea un punto, clic derecho lo borra. **Ctrl + doble clic** sobre la onda
  restablece la curva y los marcadores S y E.
- Efectos, en el orden en que procesan: EQ, Filter, Transient, Distortion, Compressor.
  Las gráficas se mueven con el audio del pad seleccionado.
- **Ctrl+Z** deshace y **Ctrl+Y** (o Ctrl+Shift+Z) rehace. Si el DAW se queda con esas teclas,
  usa Ajustes > Deshacer / Rehacer.

## Efectos, capas y exportar

- Un segundo clic en el nombre del efecto seleccionado lo desactiva o activa sin perder sus ajustes.
- Transient, Filter, Distortion y Compressor tienen **Gain** (-12 a +12 dB).
- Clic derecho en un número de capa: aparece una **×**; un clic sobre ella elimina la muestra.
- Arrastra un pad (o un número de capa) **fuera de la ventana** para llevar el archivo al DAW o al
  escritorio. Se copia el archivo original, sin efectos ni recortes.

## Selección múltiple, bancos y colores

- **Ctrl + clic** (Cmd en Mac) agrega o quita; **Shift + clic** selecciona en cadena; arrastrar con Ctrl o
  Shift selecciona en barrido. Funciona con pads, con los números de capa y con las fichas de efectos.
- Con varios pads: perillas, efectos y curva se aplican a todos conservando sus diferencias; renombrar,
  color, nota MIDI y vaciar (clic derecho) afectan a todos.
- Con varios efectos elegidos, un clic sobre uno de ellos los apaga o enciende a la vez.
- **Tab** mientras renombras o eliges color pasa al pad siguiente (Shift + Tab, al anterior).
- Varios pads pueden tener la **misma nota MIDI**: suenan juntos.
- **Ajustes** (clic derecho en "Sample Drum"): skins, Midi, atajos, renombrar, dos bancos, deshacer y número de compilación.

## Choke y escucha de capas

- **Choke**: Off, Grupo 1-8 (los pads del mismo grupo se cortan entre sí y a sí mismos) o **Self** (el pad
  solo corta su propio golpe anterior).
- Clic en un número de capa: suena solo esa muestra. Con varias elegidas suenan juntas.
- Teclas **1-9**: suena la capa correspondiente del pad seleccionado (si es parte de una selección, suenan todas).

## Salidas, borrado y curva

- **16 salidas estéreo**: el cuarto botón bajo el nombre elige la salida Stereo 1-16 del pad (o de todos los
  seleccionados). Activa las salidas extra en tu DAW; si una no está activada, el pad suena por la 1.
- **Supr** vacía el pad o pads seleccionados; **Ctrl+Z** los recupera.
- **Doble clic** sobre un punto de la curva lo quita.
- Cada capa tiene **Vol, Pan y Tono** propios.

## Bypass y ajuste fino

- Un segundo clic en **Forma**, **Efectos** o **Humanizar** pone en bypass todo su contenido sin perder
  los valores; otro clic lo activa.
- Volumen, Paneo y Tono del pad, y Vol, Pan y Ton de cada muestra, avanzan de 1 en 1. Con **Shift**
  se ajustan los decimales. El paneo va de L10 a R10, con C en el centro.
- En las muestras, **Ctrl + clic** restablece el valor.

## Presets, colores, mapeo y atajos

- **Guardar** (icono de disquete): nombre, carpeta (o una nueva) y cuál es el preset **Default**, el que se abre en cada instancia nueva. "Solo Default" lo cambia sin guardar.
- **Cargar** (icono de carpeta): el Default y los presets sueltos, tus carpetas, "Recientes" (la X quita de la lista) y la carpeta de presets.
- **Doble clic en el nombre del preset** lo renombra (también el archivo). Clic derecho: abrir ubicación.
- El preset recuerda dónde están las muestras, no las copia: si mueves o borras los archivos, no sonarán.
- **Teclas 1 a 9** pintan los pads elegidos (también con el teclado numérico); **0** quita el color.
- En "Cambiar color" están los mismos nueve colores; **+** agrega el actual y clic derecho elimina los agregados.
- **Ctrl + arrastrar** un pad lo duplica en otro (conserva la nota MIDI del destino). Shift + arrastrar selecciona varios.
- **Ajustes > Midi**: guardar, aplicar o restablecer tu mapeo.
- **Ajustes > Atajos**: colores, Pad 1 a 16 y las demás funciones. "Tocar muestra 1 a 16" no tiene tecla de fábrica.
- **Juntar bancos** muestra A+B o C+D a la vez. **Ocultar edición** deja solo los pads y sus perillas. Ambas están en Ajustes y en Atajos.
- **Renombrar**: nombra los pads de A, B, C y D según su primera muestra.

## Copiar archivos originales

Copia las muestras que usan los pads a `<tu proyecto>/Sample Drum`. La primera vez eliges la carpeta del proyecto (el plugin no puede saberla por sí solo). Desde entonces, cada vez que el DAW guarda el proyecto, o con **Ctrl+S**, se copian las nuevas. Si haces "Guardar como" en otra carpeta, vuelve a elegirla en Ajustes.

En la ventana de color, marca **Mantener** para que no se cierre al elegir. Con la ventana de color o el nombre abiertos, **Tab + flechas** cambia de pad.

## Limitaciones de esta versión

- El proyecto guarda las **rutas** de las muestras, no el audio: no muevas los archivos.
- Las perillas no se pueden automatizar desde el DAW.
- Cada muestra se limita a 60 segundos.
- Sin secuenciador, slicer, delay/reverb ni salidas múltiples.

## Licencia

Usa el framework JUCE (https://juce.com), que tiene su propia licencia (AGPLv3 o comercial).
Revísala antes de distribuir o vender el plugin.
