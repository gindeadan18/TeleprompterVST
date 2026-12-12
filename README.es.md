<div align="center">

# Teleprompter VST3

**Un teleprompter dentro de tu DAW.** Lee tu guion mientras grabas, sin otra aplicación ni otra pantalla.

[English](README.md) · **Español** · [Русский](README.ru.md)

[![Descargar](https://img.shields.io/github/v/release/gindeadan18/TeleprompterVST?label=descargar&style=for-the-badge)](https://github.com/gindeadan18/TeleprompterVST/releases/latest)
![Plataforma](https://img.shields.io/badge/plataforma-Windows%20x64-blue?style=for-the-badge)
[![Licencia](https://img.shields.io/github/license/gindeadan18/TeleprompterVST?label=licencia&style=for-the-badge)](LICENSE)

<img width="899" alt="Ventana de Teleprompter VST3 dentro de una DAW, con el guion desplazándose y la línea actual resaltada" src="https://github.com/user-attachments/assets/e0ed4235-d95b-49de-b024-9685e285a552" />

</div>

## Para qué sirve

Si grabas locuciones, pódcast, audiolibros o narración para YouTube en una DAW, lo normal es ir saltando entre la DAW y una app de teleprompter aparte, o tener el guion impreso. Este plugin pone el guion en una ventana del propio plugin, al lado de tus pistas. No procesa el audio: deja pasar la señal tal cual.

## Funciones

- **Pega tu guion** con "Editar guion". Se guarda dentro del proyecto de la DAW y vuelve a aparecer al abrir la sesión.
- **Scroll automático a velocidad fija**, de 5 a 200 líneas por minuto.
- **Tamaño de letra ajustable** de 20 a 140 px. La ventana se puede redimensionar hasta 2400×1600.
- **Resaltar línea actual** (opcional): la línea que toca leer se ve brillante y el resto atenuado.
- **Botones Reproducir/Pausa e Inicio.** Pulsa sobre el texto para pausar o reanudar, y usa la rueda del ratón para moverte.
- **Parámetros automatizables:** velocidad, tamaño y resaltado aparecen como parámetros normales del plugin, así que puedes automatizarlos desde la DAW.
- **Cero impacto en el audio**: sin procesamiento y sin latencia añadida.

## Descarga e instalación

1. Descarga el `.zip` más reciente desde **[Releases](https://github.com/gindeadan18/TeleprompterVST/releases/latest)**.
2. Descomprímelo y copia la carpeta `Teleprompter.vst3` a:
   ```
   C:\Program Files\Common Files\VST3\
   ```
   Windows te pedirá permisos de administrador.
3. Abre tu DAW, reescanea los plugins y añade **Teleprompter** como efecto en una pista.

**Consejo:** ponlo en una pista que no vayas a grabar (o en una vacía) y arrastra la ventana del plugin a donde mires mientras grabas.

## DAWs probadas

| DAW | Estado |
|---|---|
| Fender Studio Pro (antes Studio One) | ✅ Funciona |
| REAPER | ✅ Funciona |
| FL Studio | ✅ Funciona |
| Ableton Live, Cubase, Bitwig y otras | Sin probar todavía. Se agradece feedback |

Si lo pruebas en otra DAW, [abre un issue](https://github.com/gindeadan18/TeleprompterVST/issues) y cuéntame si funciona.

## Problemas frecuentes

- **La DAW no muestra el plugin:** comprueba que copiaste la carpeta `Teleprompter.vst3` entera (no solo un archivo de dentro) y fuerza un reescaneo de plugins.
- **Windows bloqueó los archivos:** antes de descomprimir, clic derecho en el `.zip` → *Propiedades* → marca *Desbloquear* → *Aceptar*.
- **Aviso del antivirus:** el plugin todavía no está firmado digitalmente. Si lo prefieres, puedes compilarlo tú mismo desde el código (ver abajo).

## Próximamente

- [ ] Interfaz rediseñada
- [ ] Soporte para macOS (VST3 / AU)

Ideas y errores, en [Issues](https://github.com/gindeadan18/TeleprompterVST/issues).

## Compilar desde el código

Hecho con [JUCE 8](https://juce.com/) y CMake. JUCE se descarga automáticamente al configurar.

**Requisitos:** Windows, Visual Studio 2022 (con "Desarrollo para el escritorio con C++") y CMake 3.22 o superior.

```bash
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target Teleprompter_VST3
```

El plugin queda en `build/Teleprompter_artefacts/Release/VST3/Teleprompter.vst3`.
Compila el target `Teleprompter_Standalone` para usarlo como programa independiente.

GitHub Actions compila cada push. Al subir un tag `v*` (por ejemplo `v1.0.0`) se publica una Release con el `.zip` adjunto.

## Licencia

[GNU AGPLv3](LICENSE). Puedes usarlo, modificarlo y compartirlo libremente. Si distribuyes una versión modificada, tiene que seguir siendo de código abierto con la misma licencia.

VST es una marca registrada de Steinberg Media Technologies GmbH.
