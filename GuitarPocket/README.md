# Guitar Pocket 0.1.0 (Etapa 1)

## Aviso sobre la conexión directa
Un adaptador simple 6,35→3,5 mm en el jack combinado (TRRS) **normalmente no funciona**: el enchufe
cortocircuita el contacto del micrófono con masa, y además ocupa el hueco de los audífonos.
Necesitas un separador TRRS → micrófono + audífonos, y conectar la guitarra (con su adaptador) en la
toma de micrófono. Aun así es experimental: la baja impedancia quita nivel y agudos, hay tensión de
polarización y Windows puede no detectarla. Mejor: interfaz USB o adaptador TRRS para guitarra con buffer.
No conectes salidas de amplificador ni señales de línea fuertes a esa entrada. Empieza con volumen bajo.

## Arquitectura
C++20 + JUCE en un solo proceso (sin Python): menos memoria, sin comunicación entre procesos,
ASIO/WASAPI nativos y convolución para IR. Adecuado para un i5-3470.

    src/Main.cpp        arranque y ventana                 (hecho)
    src/ui/             interfaz                           (hecho: Inicio, Configuración)
    src/devices/        diagnóstico y recomendaciones      (hecho)
    src/audio/          motor en tiempo real               (Etapas 2-3)
    src/dsp/            efectos, amplificadores, IR, pedalera (4-6)
    src/storage/        presets y perfiles JSON            (7)
    src/automation/     MIDI/OSC                           (7)

Regla para el hilo de audio: sin memoria dinámica, bloqueos ni archivos; parámetros con `std::atomic`.

## Compilar en Windows 10/11
Instala Visual Studio 2022 ("Desarrollo para el escritorio con C++"), CMake 3.22+ y Git. Con Internet
solo para descargar JUCE:

    cmake -B build -A x64
    cmake --build build --config Release
    ctest --test-dir build -C Release

Ejecutable: `build\GuitarPocket_artefacts\Release\Guitar Pocket.exe`.
Sin instalar nada: sube la carpeta a un repositorio de GitHub; la acción `windows` genera el .exe.

## Prueba manual de la Etapa 1
1. Abre la app: Inicio muestra entrada, motor, salida y latencia informada (no medida).
2. Configuración: aparecen controladores y dispositivos; cambia entrada, frecuencia y buffer.
3. Conecta/desconecta un dispositivo y pulsa "Volver a detectar".
4. Desactiva el permiso de micrófono de Windows y comprueba el comportamiento.
Todavía no suena: la captura y reproducción son la Etapa 2.

## Pendiente
Audio, medidores, efectos, amplificadores, pedalera, presets, guardado de configuración, modo claro,
instalador y manual completo. ASIO solo aparece si hay un controlador instalado (p. ej. ASIO4ALL).
Revisa las licencias de JUCE y ASIO antes de distribuir la app.
