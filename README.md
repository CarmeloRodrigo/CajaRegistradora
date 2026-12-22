# Mi supermercado

Firmware de una caja de juguete con Waveshare ESP32-C6-Touch-LCD-1.9, 15 interruptores mecánicos. Interfaz en horizontal. El MAX98357A reproduce las voces y sonidos desde la memoria flash de la ESP32 mediante I2S.

## Prueba de juego

- F (frutas), P (panadería), L (lácteos), C (cereales): cada pulsación añade un producto y pasa al siguiente de la categoría.
- 0–9: introduce un precio entero en euros, de hasta cinco cifras. Por ejemplo, 2 y luego F añade una fruta por 2 €. Si no introduces precio, se usa el precio ilustrativo. Los importes se muestran sin decimales.
- T (TOTAL): suma cualquier precio pendiente, anuncia el importe exacto en euros y después dice «Compra terminada» en el idioma seleccionado. Muestra la celebración y la siguiente tecla comienza una compra.
- Tocar el precio mientras se introduce lo borra. VOL abre el ajuste de volumen; tocar VOL de nuevo vuelve a la compra.
- DEMO inicia una compra de demostración que muestra los catorce productos, la introducción de un precio y el cobro. Pulsa PARAR para volver a la compra anterior.
- TECLAS abre el teclado táctil con los mismos quince pulsadores. Tras elegir una tecla, se muestra el resultado de la compra.
- JUEGOS abre los tres juegos educativos.
- Puedes enviar esas mismas letras y números por el monitor serie USB a 115200 para probar el programa sin teclado. D activa o para la demo, K abre o cierra el teclado táctil, G abre o cierra los juegos, V abre o cierra el volumen y A abre o cierra Ajustes.
- La pantalla horizontal está girada 180 grados respecto a la primera versión y el táctil sigue la misma orientación.
- La configuración `LcdInverted` de `include/board.h` corrige los colores del panel. Se ha comprobado visualmente que la manzana es roja, los números son verde oscuro y el fondo es crema.
- La interfaz y las animaciones se componen en un búfer RGB565 de 320 × 170 píxeles antes de transferirse a la pantalla. Los fotogramas de movimiento solo actualizan la franja gráfica y evitan mostrar el borrado del icono.

## Ahorro de energía

- Tras **60 segundos** sin pulsaciones ni toques se apaga la retroiluminación.
- A los **3 minutos** totales de inactividad se pone el controlador LCD en reposo y el ESP32 entra en suspensión ligera cuando se alimenta sin un ordenador conectado por USB.
- El ESP32 comprueba periódicamente el teclado y el táctil. El primer toque o pulsación reactiva la pantalla y conserva la compra. La demo y las animaciones se reanudan al despertar.
- Los tiempos iniciales se definen en `include/board.h` y pueden modificarse desde Ajustes. Por USB con datos se mantiene disponible el monitor serie. Para probar rápidamente los estados, O apaga la pantalla y S fuerza la suspensión.

## Juegos educativos

Cada juego dura cinco aciertos. Una respuesta incorrecta permite volver a intentarlo sin perder puntos. Al terminar aparecen una felicitación y las opciones de repetir o regresar al menú.

- Busca producto: identifica la categoría del alimento ilustrado y pulsa su tecla de color.
- Números: selecciona el número que aparece en grande.
- Paga con monedas: elige el importe correcto en euros, entre 1 y 3.

Los juegos se pueden manejar con el teclado físico o sus opciones táctiles. La tecla TOTAL vuelve al menú de juegos y CAJA regresa a la compra.

## Ajustes ocultos e idiomas

Toca la esquina inferior izquierda y después la inferior derecha en menos de 4 segundos para abrir Ajustes (también funciona en el orden inverso). El controlador táctil admite un solo punto simultáneo. Dentro de Ajustes, las esquinas quedan libres para el selector de idioma; usa SALIR para regresar.

- Pantalla: tiempo hasta apagar la luz (pasos de 30 segundos).
- Suspender: tiempo total hasta la suspensión (pasos de un minuto).
- Volumen: de 0 a 15.
- Idioma: ES (español), CA (catalán), EN (inglés).

Los valores se guardan automáticamente en la memoria NVS y se recuperan al reiniciar. Desde el teclado, 7/9, 4/6 y 1/3 ajustan los tres primeros valores, 0 cambia el idioma y TOTAL sale de Ajustes.

El diccionario de la interfaz y los nombres de productos está en `include/language.h`; el audio utiliza el mismo número de pista en español, más 1000 para catalán y más 2000 para inglés. Hay 240 pistas en `audio/MP3`, incluidas 144 locuciones nuevas de cobro. El vocabulario de importes está en `audio/cobro.json`. Las voces ES y EN se generan con `audio/generar.ps1`; la voz catalana utiliza [Piper ca_ES-upc_ona-medium](https://huggingface.co/rhasspy/piper-voices/tree/main/ca/ca_ES/upc_ona/medium) con `audio/generar_catalan.py`. Después de regenerar los MP3, ejecuta `.\.venv\Scripts\python.exe tools/prepare_audio.py` para actualizar `audio/tracks.bin` y `include/audio_tracks.h`, y compila y carga el firmware. Los audios se convierten a G.711 μ-law de 16 kHz y se incluyen en el firmware; no requieren una tarjeta microSD. La aplicación usa la tabla de particiones `max_app_8MB.csv`, con espacio para todas las locuciones.

## Verificación en la placa

El firmware fue compilado y cargado en la ESP32-C6 de 8 MB mediante COM3. La prueba por USB detectó correctamente el expansor y sumó una manzana (1 €), un plátano (1,50 €) y leche con un precio manual de 3 €, obtuvo 5,50 €, cobró y reinició la compra. La comprobación de los pulsadores físicos requiere completar su montaje.

La versión con DEMO también fue compilada y cargada: mostró los doce productos, una entrada manual de 4 € y el cobro de 27,50 €. Al salir de la demostración recuperó la compra previa.

Los estados de pantalla apagada y suspensión del LCD se han probado por USB conservando una compra de 2,50 € al despertar. La suspensión ligera del procesador se activa cuando se alimenta sin conexión de datos USB.

Se han comprobado por USB los tres juegos, las respuestas correctas e incorrectas, los cinco aciertos y los cambios de idioma, volumen y tiempos. Los valores modificados se recuperaron correctamente tras reiniciar la placa. Las pistas de sonido se han validado mediante decodificación.

## Productos e ilustraciones

Las ilustraciones representan piezas de supermercado de juguete con colores y formas inspirados en la fotografía de referencia, especialmente los envases de leche, zumo, cereales y café.

- [Vista previa de los iconos](referencias/Iconos-productos.png)
- [Generador de las imágenes RGB565](tools/generate_icons.py)

El catálogo está definido en `include/products.h`. Para actualizar las ilustraciones, ejecuta `python tools/generate_icons.py` con Pillow instalado y vuelve a compilar el firmware.

## VS Code

Abre esta carpeta en VS Code (Archivo > Abrir carpeta). El proyecto emplea Arduino C++ y Arduino_GFX para esta primera interfaz.

Esta carpeta incluye el entorno local de PlatformIO y tres tareas en VS Code:

1. Ctrl+Mayús+B para compilar.
2. Conecta la placa por USB y ejecuta la tarea **Caja: cargar por USB** desde la paleta de comandos.
3. Ejecuta **Caja: monitor serie** para probar el teclado con el ordenador.

También puedes usar la extensión PioArduino IDE si prefieres sus botones de Build, Upload y Monitor. Si por primera vez no se detecta la placa, mantén pulsado BOOT, pulsa RESET, suelta RESET y finalmente BOOT.

En un ordenador nuevo, crea el entorno local antes de usar las tareas:

```powershell
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install platformio imageio-ffmpeg
```

En Windows, los paquetes de Espressif pueden contener rutas superiores a 260 caracteres. El entorno de esta carpeta utiliza una pequeña corrección local del instalador de PlatformIO para descomprimir y trasladar esos paquetes. En otro equipo puedes habilitar el soporte de rutas largas de Windows o usar una carpeta de trabajo de ruta corta.

## Cableado propuesto

[Guía completa de conexiones en PDF](output/pdf/Guia-conexiones-CajaRegistradora.pdf) · [Esquema del teclado](referencias/Esquema-teclado-matriz.png)

La numeración de J3 y J4 se cuenta desde el lado del USB-C, mirando la placa por detrás con el USB-C a la izquierda. J3 es la fila superior y J4 la inferior.

Desconecta la alimentación mientras realizas las conexiones. Los interruptores son contactos secos.

| Fila | EXIO | Pin |
|---|---|---|
| F1: 1 2 3 cereales | EXIO0 | J4-10 |
| F2: 4 5 6 fruta | EXIO1 | J4-12 |
| F3: 7 8 9 panadería | EXIO2 | J4-14 |
| F4: 0 vacío TOTAL leche | EXIO3 | J4-15 |

| Columna | EXIO | Pin |
|---|---|---|
| C1: 1 4 7 0 | EXIO4 | J4-16 |
| C2: 2 5 8 vacío | EXIO5 | J4-17 |
| C3: 3 6 9 TOTAL | EXIO6 | J4-19 |
| C4: cuatro categorías | EXIO7 | J4-20 |

Cada columna lleva una resistencia de 10 kΩ a **3V3 (J4-5)**. Cablea cada interruptor en serie con un diodo 1N4148: ánodo hacia la columna, cátodo (banda) hacia la fila. El escaneo activa una sola fila a nivel bajo y deja las restantes como entradas.

La tabla refleja el cableado de las teclas numéricas, TOTAL y las categorías identificado por USB. La tecla de leche corresponde a F4 C4 según el orden real del teclado, pero todavía debe verificarse su contacto físico. Las pulsaciones registradas se muestran como `TeclaFisica F1 C1 = 1` en el monitor serie.

### MAX98357A

| MAX98357A | Waveshare / altavoz |
|---|---|
| VIN | J4-2 (VSYS) |
| GND | J4-3 (GND) |
| BCLK | J3-20 (GPIO21) |
| LRC / LRCLK | J4-7 (GPIO22) |
| DIN | J4-9 (GPIO23) |
| SPK+ | Altavoz + |
| SPK- | Altavoz - |

Conecta un altavoz de 4 Ω y 3 W únicamente entre SPK+ y SPK-. Ninguna salida del altavoz se conecta a GND. En un módulo con configuración de fábrica, verifica que SD esté habilitado y GAIN tenga el ajuste por defecto antes de dejar esos pines libres. VSYS alimenta el módulo con batería o durante la carga.

El controlador I2S está en `src/register_audio.cpp`. Usa las conexiones anteriores y aplica el volumen de Ajustes a los audios. La reproducción se detiene cuando la pantalla entra en reposo.

### Batería y alimentación externa

| Origen | Destino |
|---|---|
| Batería 1S, positivo | J1-1 (VBAT) |
| Batería 1S, negativo | J1-2 (GND) |
| Fuente externa regulada de 5 V, positivo | J4-1 (VBUS / USB_5V) |
| Fuente externa, negativo | J4-3 (GND) |

Usa batería protegida de litio de 3,7 V nominal / 4,2 V de carga y 3.000 mAh. Verifica la polaridad del conector de batería MX1.25 de dos pines. La entrada externa y el USB-C del ordenador comparten VBUS: conecta solamente una fuente a la vez. La placa dispone de cargador ETA6098.

R7 de fábrica (82 kΩ) configura una corriente de carga de 2 A. Confirma la corriente máxima de carga de la batería antes de conectarla. R7 de 180 kΩ corresponde a 1 A, 220 kΩ a 0,8 A y 360 kΩ a 0,5 A. Con R7 de 180 kΩ y una batería que admita 1 A, la entrada puede usar una fuente regulada de 5 V / 2 A.

## Referencias

- [Waveshare](https://www.waveshare.com/wiki/ESP32-C6-LCD-1.9)
- [Esquema de la placa táctil](referencias/ESP32-C6-Touch-LCD-1.9-Schematic.pdf)
- [Pinout](referencias/Waveshare-pinout.png)
- [MAX98357A (Analog Devices)](https://www.analog.com/en/products/MAX98357A.html)
- [Pines del módulo MAX98357A (Adafruit)](https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/pinouts)
