# Teleprompter VST3

Plugin VST3 que muestra tu guion con scroll automático. No toca el audio.
<img width="899" height="700" alt="{7AB6F0A7-B313-4BB6-9ACE-32109CA13B1B}" src="https://github.com/user-attachments/assets/c860b1bb-4110-456a-8f9a-85dbd40e9458" />

## Funciones
- Pega tu guion con "Editar guion" (se guarda dentro del proyecto de tu DAW).
- Velocidad fija en líneas por minuto (slider) y tamaño de letra (slider).
- "Resaltar línea actual": si lo activas, la línea que toca leer se ve brillante y el resto atenuado. Si lo desactivas, todo el texto se ve igual y simplemente va pasando.
- Botones Reproducir/Pausa e Inicio. También puedes pulsar sobre el texto para pausar o reanudar, y usar la rueda del ratón para moverte.

## Compilar sin instalar nada (GitHub Actions)
1. Crea un repositorio en GitHub y sube esta carpeta tal cual.
2. En la pestaña Actions espera a que termine "Build VST3 (Windows)".
3. Descarga el artefacto "Teleprompter-VST3". Dentro está `Teleprompter.vst3`.

## Compilar en tu PC (Windows)
1. Instala Visual Studio 2022 (Community, con "Desarrollo para el escritorio con C++") y CMake.
2. En una terminal, dentro de esta carpeta:
   ```
   cmake -B build -G "Visual Studio 17 2022" -A x64
   cmake --build build --config Release --target Teleprompter_VST3
   ```
3. El plugin queda en `build/Teleprompter_artefacts/Release/VST3/Teleprompter.vst3`.
   (También puedes compilar el target `Teleprompter_Standalone` para probarlo como programa independiente.)

## Instalar
Copia `Teleprompter.vst3` a `C:\Program Files\Common Files\VST3\` (pide permisos de administrador), reinicia o reescanea plugins en tu DAW y añádelo como efecto en una pista.

## Uso en la DAW
Abre la ventana del plugin y colócala en una pantalla o zona que veas al grabar. Pon el plugin en una pista que no grabes, para no cambiar tu audio.
