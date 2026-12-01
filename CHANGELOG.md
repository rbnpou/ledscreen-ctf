# Registro de versiones — ledscreen-ctf

## v0.1.8 (2026-11-30)
README bilingüe (firmware idéntico a v0.1.7):

- Selector de idioma arriba: **Español / English**, con anclas.
- Contenido completo en español y su traducción al inglés, incluyendo tablas,
  rutas HTTP, premios, panel, personalización, solución de problemas y los
  spoilers plegables de los cuatro retos.
- Nota en ambos idiomas indicando que `REELS.md` está en español.
- Sin cambios en el firmware; se copió la v0.1.7 según la convención.

## v0.1.7 (2026-11-30)
Documentación para GitHub y difusión (firmware idéntico a v0.1.6):

- `README.md` reescrito como presentación atractiva: invite a probar el
  sistema y a mandar Issues/PRs, tabla de rutas, hardware, premios, panel,
  personalización, solución de problemas y resoluciones completas de los
  cuatro retos dentro de un bloque plegable *Spoilers*.
- `REELS.md` nuevo: siete ideas de Reels con guion por tiempo, texto en
  pantalla, voz, efectos, CTA, hashtags y notas de grabación.
- Sin cambios en el firmware; se copió la v0.1.6 según la convención.

## v0.1.6 (2026-11-30)
Escala de potencia simplificada:

- Cinco paradas en vez de 42: `0.0 / 5.0 / 10.0 / 15.0 / 20.5 dBm`
  (`POTENCIAS_WIFI` en `CtfManager`).
- Valor por defecto bajado a la parada del medio (`10.0 dBm`).
- El byte EEPROM pasa a guardar un índice 0..4 y el magic cambia a `0xF2`
  para migrar EEPROMs con la escala anterior de v0.1.5.
- `/admin` muestra el deslizador con 5 posiciones y la etiqueta en dBm;
  `/savewifi` recibe el índice y aplica `getWifiPowerDbm()`.
- README actualizado con la tabla de paradas.

## v0.1.5 (2026-11-30)
Control de potencia WiFi desde el panel:

- `CtfManager` persiste la potencia en EEPROM (`1525`, magic `0xF1` en
  `1524`) en pasos de 0.5 dBm: 0 = 0.0 dBm (ahorro), 41 = 20.5 dBm (máximo).
- `/admin` incluye el bloque **Potencia WiFi** con deslizador, etiqueta en dBm
  y botón *Guardar potencia WiFi*; la ruta protegida `/savewifi` guarda y
  aplica `WiFi.setOutputPower()` en caliente.
- `/getdata` incluye `wifiPower` para cargar el deslizante.
- `WebManager::begin()` usa la potencia guardada en vez del valor fijo.
- README y solución de problemas actualizados.

## v0.1.4 (2026-11-30)
Contraseña de administrador editable desde el panel:

- `CtfManager` persiste la clave en EEPROM (`1492…1523`, magic `0xE7` en
  `1491`), con `getPassword()`, `setPassword()` y `resetPassword()`.
- `/admin` incluye el bloque *Clave de administrador* con campo de nueva
  contraseña y confirmación; la ruta protegida `/changepassword` valida que
  coincidan y que no esté vacía.
- `requireAuth()` usa la clave guardada en vez de la constante.
- Recuperación: comando `RESET_PASS` por Monitor Serial (115200 baud) restaura
  la clave por defecto sin regrabar.
- `ADMIN_PASSWORD` en `CtfManager.cpp` queda como valor de primera ejecución.
- README y solución de problemas actualizados.

## v0.1.3 (2026-11-30)
Textos de premios editables desde el panel:

- `CtfManager` guarda ambos textos en EEPROM (`1235…1490`, magic `0xD3` en
  `1234`) y los expone con `getPremio()` / `getPremioInicio()`.
- `/admin` incluye el bloque *Textos de premios* con dos campos (máx. 120
  caracteres) y el botón *Guardar textos de premios*; la ruta protegida
  `/savetextos` persiste los cambios sin recompilar.
- `/getdata` incluye `premio` y `premioInicio` para cargar el formulario.
- `/check` entrega los textos guardados en lugar de las constantes del código.
- Las constantes `PREMIO` y `PREMIO_INICIO` de `CtfManager.cpp` quedan como
  valores por defecto de primera ejecución. README actualizado.

## v0.1.2 (2026-11-30)
Botón de copiado y premio por el primer acierto:

- Botón **📋 Copiar flag** junto a los decodificadores Base64 y ROT13: deja el
  resultado en el campo de envío y lo copia al portapapeles cuando el
  navegador lo permite.
- **Premio de inicio**: con la primera flag correcta (`n=1`) se muestra una
  tarjeta con `PREMIO_INICIO`, código de 5 cifras y campo para mostrar un
  mensaje en la matriz. También se reenvía en respuestas `dup` con `n=1`.
- `CtfManager::tokenInicioPara()` (FNV-1a con sal `"inicio"`) complementa al
  token final de 6 cifras; `/win` acepta ambos.
- README y solución de problemas actualizados.

## v0.1.1 (2026-11-30)
Adaptación para resolver los cuatro retos completamente desde un celular:

- `/source` devuelve el HTML del portal en texto plano, para reemplazar
  *Ver código fuente* (Ctrl+U no está disponible en Android/iOS).
- Las rutas `/getdata`, `/robots.txt`, `/legacy` y `/firmware.txt` ahora son
  enlaces tocables dentro de las tarjetas de los desafíos.
- Nueva tarjeta *Herramientas* con decodificador Base64 (UTF-8) y conversor
  ROT13 en JavaScript local, sin internet ni librerías externas.
- Textos de los retos y pistas actualizados para indicar los enlaces y las
  herramientas. README y solución de problemas actualizados.

## v0.1.0 (2026-11-30)

Primer fork de `ledscreen_v1.2.6`, con el portal cautivo convertido en CTF.

- **CtfManager.h/.cpp** (nuevo): cuatro flags estáticas editables, validación,
  ranking de hasta 10 participantes, contador global de conexiones, token de
  premio FNV-1a y serialización de `/score`.
- **WebManager**: `/` es el portal del CTF (retos con pistas, envío de flags,
  marcador y tarjeta de premio); `/admin` es el panel original con Basic Auth
  (`admin` / `ctf-admin-2026`). `/getdata` público con campo `pista`.
  Rutas nuevas: `/visit`, `/robots.txt`, `/legacy`, `/firmware.txt`, `/score`,
  `/check`, `/win`, `/resetcontador`, `/resetranking`.
- **DisplayManager**: EEPROM de 1024 → 2048 bytes y método `showMessage()` para
  el mensaje de premio en la matriz (15 s, sin sobrescribir frases).
- **.ino**: SSID `LED-CTF-Reto`, inicialización del CtfManager y potencia WiFi
  en 20.5 dBm (antes 0.0) para que la red se encuentre fácilmente.
- **Ranking**: 4/4 arriba, después 3/4, 2/4 y 1/4; desempate por orden de
  llegada (no hay RTC).
- **Nick**: se pide recién tras el primer acierto y se guarda en `sessionStorage`.
- **Premio**: flag maestra, código y mensaje «reclamá tu premio» editable para
  canjear adhesivos y/o ezine en persona.
- **README.md**: documentación completa del fork.

### Convención

Igual que el proyecto base: cada ronda se hace copiando la versión anterior,
con carpeta y `.ino` del mismo nombre. `PATCH` = corrección, `MINOR` = nueva
función, `MAJOR` = cambio incompatible.

### Sin verificar en esta entrega

- No había `arduino-cli` en el PATH de la máquina de desarrollo, así que la
  compilación no se ejecutó.
- El comportamiento de la matriz requiere prueba física con el ESP8266.
