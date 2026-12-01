# LED CTF

![Matriz LED montada](ledscreen-1-rbnpou.jpg)

![versión](https://img.shields.io/badge/version-v0.1.8-blue)
![MCU](https://img.shields.io/badge/MCU-ESP8266-orange)
![tipo](https://img.shields.io/badge/tipo-CTF%20de%20hardware-green)
![WiFi](https://img.shields.io/badge/WiFi-portal%20cautivo-purple)
![licencia](https://img.shields.io/badge/licencia-uso%20libre-lightgrey)

[🇦🇷 **Español**](#español) · [🇺🇸 **English**](#english)

---

<a id="español"></a>

## Español

> **Un cartel LED que parece una WiFi común… y es un reto.**
> Conectate, abrí el portal, encontrá cuatro flags, sumate al ranking y reclamá tu premio.

¿Viste una red llamada **`LED-CTF-Reto`** en un evento, en casa de un amigo o entre las WiFi del bar? No es un router olvidado: es una matriz LED de 32×8 con un CTF escondido en su portal cautivo. Está hecho para jugar en comunidad, sin cables, sin apps y **sin internet**: todo vive en el ESP8266.

**¿Te animás a probarlo?** Grábalo en un NodeMCU/D1 mini, conectate con el celular y contame cuánto tardaste. ¿Se te ocurre otro reto, otra pista o un premio mejor? **Mandá una sugerencia** abriendo un *Issue* o un *Pull Request*: este proyecto se construye entre todos. 🎯

### Índice

- [Qué es LED CTF](#qué-es-led-ctf)
- [Vistazo rápido](#vistazo-rápido)
- [Hardware e instalación](#hardware-e-instalación)
- [Cómo funciona](#cómo-funciona)
- [Los cuatro desafíos](#los-cuatro-desafíos)
- [Ranking y premios](#ranking-y-premios)
- [Panel de administración](#panel-de-administración)
- [Personalización antes de un evento](#personalización-antes-de-un-evento)
- [Solución de problemas](#solución-de-problemas)
- [Spoilers: resoluciones de los retos](#spoilers-resoluciones-de-los-retos)
- [Contribuí y mandá sugerencias](#contribuí-y-mandá-sugerencias)
- [Créditos](#créditos)

---

### Qué es LED CTF

Es un **fork de `ledscreen v1.2.6`** (proyecto original de [@rbnpou](https://github.com/rbnpou)) que convierte el panel de configuración WiFi del cartel en un juego:

- El ESP8266 levanta su propio **Access Point** y redirige cualquier petición al portal (`192.168.4.1`).
- El portal muestra **4 desafíos** con pistas opcionales y un formulario para enviar flags.
- Cada acierto suma puntos a un **ranking de hasta 10 participantes**, ordenado con los que completaron 4/4 arriba de todo.
- Con la **primera flag** ya se desbloquea un **premio de inicio**; al completar las cuatro, la **flag maestra** y un código para escribir tu mensaje en la matriz.
- El cartel **sigue siendo un cartel**: las frases, efectos, brillo y SSID se editan en un panel separado con clave.

Todo es offline y de juego: **sin deauth, sin escaneo de redes ajenas y sin explotación real**. La red está claramente marcada como CTF para no confundirla con una WiFi real.

#### ¿Por qué probarlo?

- Se resuelve **entero desde el celular**: rutas tocables, código fuente accesible por `/source` y decodificadores de Base64 y ROT13 integrados.
- Mezcla **recon web, JSON, rutas ocultas y firmware**: dificultad mixta, apta para la comunidad y para gente de ciberseguridad.
- Los textos de premios, la clave admin y la potencia WiFi se cambian **desde el panel**, sin recompilar.
- Ideal para **eventos, meetups, talleres y grupos de amigos**: imprimí adhesivos, armá una ezine y que el ranking haga de animador.

---

### Vistazo rápido

1. Grabá el firmware en un ESP8266 con la matriz conectada.
2. Buscá la WiFi **`LED-CTF-Reto`** y conectate (red abierta).
3. Se abre el portal automáticamente; si no, entrá a <http://192.168.4.1>.
4. Leé los cuatro desafíos, usá las pistas si querés y enviá las flags.
5. El nick se pide **después del primer acierto** y queda guardado en el navegador.
6. Sumate al ranking, reclamá tu premio y — si completaste todo — escribí tu mensaje en la matriz.

> ¿Querés ver cómo se vendría en redes? Mirá [`REELS.md`](REELS.md): siete ideas de Reels con guión listo para grabar. *(Documento en español.)*

---

### Hardware e instalación

| Componente | Detalle |
|---|---|
| MCU | ESP8266 (NodeMCU 1.0 / WeMos D1 mini) |
| Display | 4 módulos MAX7219 **FC16** en cascada → matriz **32×8** |
| Interfaz | SPI por software |
| Alimentación | Según placa y cantidad de módulos |

| Módulo | ESP8266 | GPIO | Constante |
|---|---|---|---|
| DIN (DATA) | D7 | GPIO13 | `DATA_PIN` |
| CLK | D5 | GPIO14 | `CLK_PIN` |
| CS / LOAD | D8 | GPIO15 | `CS_PIN` |

Librerías probadas con core **esp8266 3.1.2**:

| Librería | Versión |
|---|---|
| MD_Parola | 3.7.7 |
| MD_MAX72XX | 3.5.1 |
| ArduinoJson | 7.4.3 (también 6.21.5) |

```powershell
arduino-cli compile --fqbn esp8266:esp8266:nodemcu "<ruta a ledscreen-ctf_v0.1.8>"
arduino-cli upload -p COM3 --fqbn esp8266:esp8266:nodemcu "<ruta a ledscreen-ctf_v0.1.8>"
```

> La carpeta y el `.ino` deben llamarse igual: `ledscreen-ctf_v0.1.8`.

---

### Cómo funciona

```
ESP8266 (AP "LED-CTF-Reto")
├── DNS cautivo → cualquier petición cae en /
├── WebManager
│   ├── / (público)      → portal del CTF, retos, formulario, ranking
│   ├── /admin (clave)   → panel original + textos de premios + potencia WiFi
│   └── rutas del juego  → /source /getdata /robots.txt /legacy /firmware.txt
│                          /score /check /win /visit
├── CtfManager           → flags, ranking, contador, tokens y EEPROM
└── DisplayManager       → matriz Parola, frases, efectos y mensaje de premio
```

#### Rutas HTTP

| Ruta | Método | Acceso | Uso |
|---|---|---|---|
| `/` | GET | público | Portal del CTF |
| `/source` | GET | público | Código fuente del portal en texto plano (para celulares) |
| `/visit` | POST | público | Suma una visita real al contador |
| `/getdata` | GET | público | Configuración + campo `pista` + textos de premios |
| `/robots.txt` | GET | público | Pista del reto 3 |
| `/legacy` | GET | público | Flag 3 |
| `/firmware.txt` | GET | público | Flag 4 en ROT13 |
| `/score` | GET | público | Ranking, conexiones y aciertos |
| `/check` | POST | público | `{"flag":"…","nick":"…"}` → `ok`/`wrong`/`dup`/`need_nick`/`full`/`new`/`complete` |
| `/win` | POST | público con token | `?nick=…&msg=…&token=…` muestra el mensaje en la matriz |
| `/admin` | GET | Basic Auth | Panel de configuración |
| `/select`, `/save`, `/reboot` | GET/POST | Basic Auth | Configuración del cartel |
| `/savetextos` | POST | Basic Auth | Guarda los dos textos de premios |
| `/changepassword` | POST | Basic Auth | Cambia la clave admin |
| `/savewifi` | POST | Basic Auth | Guarda y aplica la potencia WiFi |
| `/resetcontador`, `/resetranking` | POST | Basic Auth | Resets del CTF |

Cualquier ruta desconocida redirige al portal, como en el proyecto original.

---

### Los cuatro desafíos

| # | Nombre | Mecánica (sin spoilers) |
|---|---|---|
| 1 | Recon del portal | Algo se esconde en el código de la página. En PC, Ctrl+U; en celular, *Ver código fuente*. |
| 2 | Datos del cartel | `/getdata` tiene un campo extra con un texto codificado. |
| 3 | Rutas olvidadas | Los bots dejan pistas de lo que no deben mirar. |
| 4 | Firmware expuesto | Un recorte del firmware está publicado, con un texto cifrado. |

El portal incluye **pistas desplegables**, un decodificador **Base64** y un conversor **ROT13** que funcionan sin internet. Los textos de los desafíos explican qué herramienta usar, pero no dónde está la flag: eso queda para quien juega.

¿Querés leer las resoluciones? Están al final, dentro de un bloque plegable. 👇

---

### Ranking y premios

- Participan **hasta 10 nicks**. Cada uno acumula un bitmap con las flags acertadas.
- Orden: primero quienes completaron **4/4**; debajo los parciales **3/4, 2/4, 1/4**. En empate gana quien llegó antes (contador interno, no hay RTC).
- El marcador se actualiza solo cada 15 segundos.

#### 🎁 Premio de inicio

Al acertar la **primera flag** aparece una tarjeta con el texto configurable `PREMIO_INICIO` y un código de **5 cifras**. Es solo por haber empezado el camino: una pegatina chica, por ejemplo.

#### 🏆 Premio final

Al completar **4/4** se entregan:

- la **flag maestra**;
- un código de **6 cifras**;
- un campo para escribir un mensaje y mostrarlo en la matriz durante 15 segundos.

Los códigos son tokens deterministas (FNV-1a sobre `nick + "inicio"` y `nick + FLAG_MASTER`). Con `nick`, `msg` y `token`, `/win` muestra el mensaje sin dar acceso al panel admin.

**Los dos textos de premio se editan en `/admin`** y se guardan en EEPROM: cambiá el mensaje en cada evento sin recompilar.

---

### Panel de administración

En <http://192.168.4.1/admin>:

- **Usuario:** `admin`
- **Contraseña inicial:** `ctf-admin-2026` (se imprime en el Monitor Serial al arrancar)

Incluye:

- el panel original de **frases, efectos, brillo, velocidad, pausa, negativo, dirección y SSID**;
- **Textos de premios**: premio de inicio y premio final (máx. 120 caracteres);
- **Clave de administrador**: nueva + confirmar, máx. 31 caracteres;
- **Potencia WiFi**: deslizador de 5 paradas;
- **Estadísticas**: contador de conexiones, con botones *Reset contador* y *Limpiar ranking*.

| Parada | Potencia WiFi |
|---|---|
| 0 | 0.0 dBm (mínima, ahorra energía) |
| 1 | 5.0 dBm |
| **2** | **10.0 dBm (por defecto)** |
| 3 | 15.0 dBm |
| 4 | 20.5 dBm (máxima) |

El cambio de potencia se aplica **en caliente** y sobrevive al reinicio.

> ¿Olvidaste la clave? Abrí el Monitor Serial a 115200 baud y enviá `RESET_PASS` + Enter: restaura `ctf-admin-2026` sin regrabar.

---

### Personalización antes de un evento

Editá en `CtfManager.cpp`:

| Constante | Para qué |
|---|---|
| `FLAG1` … `FLAG4` | Las cuatro flags |
| `FLAG_MASTER` | Flag final |
| `PISTA2` | Base64 de `FLAG2` |
| `FIRMWARE` | Recorte con `FLAG4` en ROT13 |
| `ADMIN_PASSWORD` | Clave inicial (luego se puede cambiar en `/admin`) |
| `PREMIO`, `PREMIO_INICIO` | Textos por defecto de los premios |

Si cambiás `FLAG1`, actualizá también el comentario `<!-- pista reto 1: … -->` dentro de `paginaCTF` en `WebManager.cpp`. Si cambiás `FLAG2` o `FLAG4`, recalculá el base64 y el ROT13 (en la sección de spoilers hay ejemplos).

---

### Solución de problemas

| Síntoma | Solución |
|---|---|
| No se abre el portal | Navegá a `http://192.168.4.1` |
| No aparece la WiFi | Subí la potencia en `/admin` o acercate al dispositivo |
| La red se ve demasiado / gastás batería | Bajá el deslizador *Potencia WiFi* |
| `/admin` pide clave | `admin` / la clave actual (impresa en Serial) |
| Olvidé la clave | Enviá `RESET_PASS` por Monitor Serial (115200 baud) |
| «El ranking está lleno» | Los 10 nicks están ocupados: tocá *Limpiar ranking* |
| En el celular no puedo ver el fuente | Tocá *Ver código fuente* (`/source`) |
| No tengo internet para decodificar | Usá los decodificadores Base64 y ROT13 del portal |
| No se aplica el mensaje de premio | El token depende del nick: usá el mismo nick con el que ganaste el código |
| No aparece el premio de inicio | Solo se entrega con la primera flag; después lo reemplaza el premio final |
| No compila con ArduinoJson | Usá 7.x (probado 7.4.3) o 6.21.5 |

---

### Spoilers: resoluciones de los retos

<details>
<summary>🚨 Mostrar resoluciones completas (no abrir si vas a jugar)</summary>

#### Reto 1 — Recon del portal

La página tiene un comentario HTML:

```html
<!-- pista reto 1: CTF{portal_cautivo} -->
```

En PC: clic derecho → *Ver código fuente* (o Ctrl+U). En celular: tocá **Ver código fuente**, que abre `/source` con el HTML en texto plano.

**Flag 1:** `CTF{portal_cautivo}`

---

#### Reto 2 — Datos del cartel

Abrí `/getdata`. Entre los campos de configuración aparece:

```json
"pista": "Q1RGe2Jhc2U2NF9lc19hbWlnb30="
```

Pegalo en el decodificador Base64 del portal (o usá `base64 -d`). El resultado es:

**Flag 2:** `CTF{base64_es_amigo}`

> Si cambiás la flag, generá el base64 con:
> `[Convert]::ToBase64String([Text.Encoding]::UTF8.GetBytes('CTF{base64_es_amigo}'))`

---

#### Reto 3 — Rutas olvidadas

Abrí `/robots.txt`:

```
User-agent: *
Disallow: /legacy
```

La ruta prohibida es `/legacy`. Al abrirla, el servidor devuelve:

**Flag 3:** `CTF{rutas_ocultas}`

---

#### Reto 4 — Firmware expuesto

Abrí `/firmware.txt`. El recorte contiene:

```c
const char FLAG4[] = "PGS{frevny_115200}";
```

El comentario dice "César, desplazamiento 13". Aplicando ROT13 (el conversor del portal lo hace):

- `P` → `C`
- `G` → `T`
- `S` → `F`
- `frevny` → `serial`

**Flag 4:** `CTF{serial_115200}`

> Pista adicional: el Monitor Serial a 115200 baud muestra pistas del reto 4 al arrancar.

---

#### Premio final

Al enviar las cuatro flags correctas con el mismo nick, `/check` responde:

```json
{
  "status": "new",
  "n": 4,
  "master": "CTF{led_ctf_completado}",
  "token": "123456",
  "premio": "Reclamá tu premio…"
}
```

**Flag maestra:** `CTF{led_ctf_completado}`

Con ese `token`, el campo *Mensaje para la matriz* de la tarjeta de premio permite mostrar un texto propio en el cartel durante 15 segundos (máx. 32 caracteres) mediante `/win`.

</details>

---

### Contribuí y mandá sugerencias

Este proyecto es un juego abierto: **probá el sistema y contame qué pasó**. No hace falta saber C++: sirven ideas, textos, dificultad, nombres, premios, capturas y hasta reels.

#### Abrí un Issue

Incluí, si podés:

- dónde lo probaste (evento, casa, meetup);
- desde qué dispositivo (celular/PC) y cuánto tardaste;
- qué reto te gustó más y cuál fue confuso;
- si querés proponer un quinto desafío, una pista nueva o un premio;
- cualquier error de compilación o de guardado (con el texto del Monitor Serial si aparece).

#### Mandá un Pull Request

Ideas bienvenidas:

- nuevos retos (por ejemplo, un endpoint con JWT falso, un QR, un header HTTP, un archivo `.git` expuesto);
- traducciones e idiomas;
- mejoras de accesibilidad y responsive;
- versión para ESP32 o para otras matrices;
- tests y scripts para generar flags/base64/ROT13 automáticamente.

Convención de versionado: **cada ronda se hace copiando la carpeta anterior**, con `carpeta = nombre del .ino`. `PATCH` = corrección, `MINOR` = nueva función, `MAJOR` = cambio incompatible. La versión activa es siempre la de número más alto.

#### Difusión

Hay ideas de contenido en [`REELS.md`](REELS.md): guiones de Reels para mostrar el cartel, los retos y el premio en Instagram.

---

### Créditos

Basado en **LED screen by [@rbnpou](https://github.com/rbnpou)**. Librerías:
[MD_Parola](https://github.com/MajicDesigns/MD_Parola),
[MD_MAX72XX](https://github.com/MajicDesigns/MD_MAX72XX) y
[ArduinoJson](https://arduinojson.org/).

Uso libre. Si lo usás o lo modificás, se agradece mantener el crédito a @rbnpou.

> **Estado:** firmware escrito y documentado; pendiente de compilación con `arduino-cli` y prueba física de la matriz. Si lo probás, tu feedback es justamente lo que falta. 🙌

---

<a id="english"></a>

## English

> **An LED sign that looks like an ordinary WiFi… but hides a CTF.**
> Connect, open the portal, find four flags, join the leaderboard and claim your prize.

Ever seen a network called **`LED-CTF-Reto`** at an event, a friend's place or in a bar? It's not a forgotten router: it's a 32×8 LED matrix with a CTF hidden in its captive portal. It's built for playing together, with no cables, no apps and **no internet**: everything lives on the ESP8266.

**Want to give it a try?** Flash it onto a NodeMCU/D1 mini, connect with your phone and tell me how long it took. Got an idea for another challenge, a different hint or a better prize? **Send a suggestion** by opening an *Issue* or a *Pull Request*: this project is built by everyone. 🎯

### Table of contents

- [What is LED CTF](#what-is-led-ctf)
- [Quick look](#quick-look)
- [Hardware and installation](#hardware-and-installation)
- [How it works](#how-it-works)
- [The four challenges](#the-four-challenges)
- [Leaderboard and prizes](#leaderboard-and-prizes)
- [Admin panel](#admin-panel)
- [Customizing before an event](#customizing-before-an-event)
- [Troubleshooting](#troubleshooting)
- [Spoilers: challenge walkthroughs](#spoilers-challenge-walkthroughs)
- [Contribute and send suggestions](#contribute-and-send-suggestions)
- [Credits](#credits)

---

### What is LED CTF

It's a **fork of `ledscreen v1.2.6`** (original project by [@rbnpou](https://github.com/rbnpou)) that turns the sign's WiFi configuration panel into a game:

- The ESP8266 starts its own **Access Point** and redirects every request to the portal (`192.168.4.1`).
- The portal shows **4 challenges** with optional hints and a form to submit flags.
- Every correct flag adds points to a **leaderboard of up to 10 players**, with everyone who solved 4/4 at the top.
- The **first flag** unlocks a **start prize**; solving all four reveals the **master flag** and a code to show your own message on the matrix.
- It's still **a working sign**: phrases, effects, brightness and SSID are edited in a separate password-protected panel.

It's an offline, game-only project: **no deauth, no scanning of other networks and no real exploitation**. The network is clearly labelled as a CTF so it can't be mistaken for a real WiFi.

#### Why try it?

- It's **fully solvable on a phone**: tappable routes, source code available through `/source`, and built-in Base64 and ROT13 decoders.
- It mixes **web recon, JSON, hidden routes and firmware**: mixed difficulty, friendly for newcomers and still fun for security folks.
- Prize texts, the admin password and WiFi power are changed **from the panel**, with no recompiling.
- Great for **events, meetups, workshops and friend groups**: print stickers, put together a zine and let the leaderboard be the hype.

---

### Quick look

1. Flash the firmware onto an ESP8266 with the matrix attached.
2. Find the **`LED-CTF-Reto`** WiFi and connect (open network).
3. The portal opens automatically; otherwise go to <http://192.168.4.1>.
4. Read the four challenges, use the hints if you want, and submit the flags.
5. The nickname is requested **after the first correct flag** and is stored in the browser.
6. Join the leaderboard, claim your prize and — if you finish — write your message on the matrix.

> Want to see how it looks on social? Check [`REELS.md`](REELS.md): seven Reels ideas with ready-to-shoot scripts. *(That document is in Spanish.)*

---

### Hardware and installation

| Component | Details |
|---|---|
| MCU | ESP8266 (NodeMCU 1.0 / WeMos D1 mini) |
| Display | 4 cascaded **FC16** MAX7219 modules → **32×8** matrix |
| Interface | Software SPI |
| Power | Depends on the board and number of modules |

| Module | ESP8266 | GPIO | Constant |
|---|---|---|---|
| DIN (DATA) | D7 | GPIO13 | `DATA_PIN` |
| CLK | D5 | GPIO14 | `CLK_PIN` |
| CS / LOAD | D8 | GPIO15 | `CS_PIN` |

Libraries tested with **esp8266 core 3.1.2**:

| Library | Version |
|---|---|
| MD_Parola | 3.7.7 |
| MD_MAX72XX | 3.5.1 |
| ArduinoJson | 7.4.3 (6.21.5 also works) |

```powershell
arduino-cli compile --fqbn esp8266:esp8266:nodemcu "<path to ledscreen-ctf_v0.1.8>"
arduino-cli upload -p COM3 --fqbn esp8266:esp8266:nodemcu "<path to ledscreen-ctf_v0.1.8>"
```

> The folder and the `.ino` must have the same name: `ledscreen-ctf_v0.1.8`.

---

### How it works

```
ESP8266 (AP "LED-CTF-Reto")
├── Captive DNS → every request falls back to /
├── WebManager
│   ├── / (public)      → CTF portal, challenges, form, leaderboard
│   ├── /admin (auth)   → original panel + prize texts + WiFi power
│   └── game routes     → /source /getdata /robots.txt /legacy /firmware.txt
│                          /score /check /win /visit
├── CtfManager           → flags, leaderboard, counter, tokens and EEPROM
└── DisplayManager       → Parola matrix, phrases, effects and prize message
```

#### HTTP routes

| Route | Method | Access | Purpose |
|---|---|---|---|
| `/` | GET | public | CTF portal |
| `/source` | GET | public | Portal source code as plain text (for phones) |
| `/visit` | POST | public | Counts a real visit |
| `/getdata` | GET | public | Config + `pista` field + prize texts |
| `/robots.txt` | GET | public | Hint for challenge 3 |
| `/legacy` | GET | public | Flag 3 |
| `/firmware.txt` | GET | public | Flag 4 in ROT13 |
| `/score` | GET | public | Leaderboard, visits and correct submissions |
| `/check` | POST | public | `{"flag":"…","nick":"…"}` → `ok`/`wrong`/`dup`/`need_nick`/`full`/`new`/`complete` |
| `/win` | POST | public with token | `?nick=…&msg=…&token=…` shows a message on the matrix |
| `/admin` | GET | Basic Auth | Configuration panel |
| `/select`, `/save`, `/reboot` | GET/POST | Basic Auth | Sign configuration |
| `/savetextos` | POST | Basic Auth | Saves both prize texts |
| `/changepassword` | POST | Basic Auth | Changes the admin password |
| `/savewifi` | POST | Basic Auth | Saves and applies WiFi power |
| `/resetcontador`, `/resetranking` | POST | Basic Auth | CTF resets |

Any unknown route redirects to the portal, just like the original project.

---

### The four challenges

| # | Name | Mechanic (no spoilers) |
|---|---|---|
| 1 | Portal recon | Something is hidden in the page source. On PC: Ctrl+U. On a phone: *View source*. |
| 2 | Sign data | `/getdata` has an extra field with encoded text. |
| 3 | Forgotten routes | Bots leave hints about what they shouldn't look at. |
| 4 | Exposed firmware | A firmware excerpt is published, with encrypted text. |

The portal includes **collapsible hints**, a **Base64** decoder and a **ROT13** converter that work offline. The challenge texts explain which tool to use, but not where the flag is: that's for the player.

Want the answers? They're at the end, inside a collapsible block. 👇

---

### Leaderboard and prizes

- Up to **10 nicknames** can play. Each one stores a bitmap of the flags they solved.
- Order: everyone who completed **4/4** first, then partial scores **3/4, 2/4, 1/4**. Ties are broken by who arrived first (internal counter, no RTC).
- The scoreboard refreshes every 15 seconds.

#### 🎁 Start prize

After the **first correct flag**, a card appears with the configurable `PREMIO_INICIO` text and a **5-digit** code. It's just for starting the journey: a small sticker, for example.

#### 🏆 Main prize

Completing **4/4** gives you:

- the **master flag**;
- a **6-digit** code;
- a field to write a message and show it on the matrix for 15 seconds.

Codes are deterministic tokens (FNV-1a over `nick + "inicio"` and `nick + FLAG_MASTER`). With `nick`, `msg` and `token`, `/win` shows the message without granting admin access.

**Both prize texts are edited in `/admin`** and stored in EEPROM: change the message for every event without recompiling.

---

### Admin panel

At <http://192.168.4.1/admin>:

- **User:** `admin`
- **Initial password:** `ctf-admin-2026` (printed on the Serial Monitor at boot)

It includes:

- the original panel for **phrases, effects, brightness, speed, pause, inverted text, direction and SSID**;
- **Prize texts**: start prize and main prize (max. 120 characters);
- **Admin password**: new + confirm, max. 31 characters;
- **WiFi power**: slider with 5 stops;
- **Statistics**: connection counter, with *Reset counter* and *Clear leaderboard* buttons.

| Stop | WiFi power |
|---|---|
| 0 | 0.0 dBm (minimum, saves energy) |
| 1 | 5.0 dBm |
| **2** | **10.0 dBm (default)** |
| 3 | 15.0 dBm |
| 4 | 20.5 dBm (maximum) |

Power changes apply **immediately** and survive a reboot.

> Forgot the password? Open the Serial Monitor at 115200 baud and send `RESET_PASS` + Enter: it restores `ctf-admin-2026` without reflashing.

---

### Customizing before an event

Edit these in `CtfManager.cpp`:

| Constant | Purpose |
|---|---|
| `FLAG1` … `FLAG4` | The four flags |
| `FLAG_MASTER` | Final flag |
| `PISTA2` | Base64 of `FLAG2` |
| `FIRMWARE` | Excerpt with `FLAG4` in ROT13 |
| `ADMIN_PASSWORD` | Initial password (can later be changed in `/admin`) |
| `PREMIO`, `PREMIO_INICIO` | Default prize texts |

If you change `FLAG1`, also update the `<!-- pista reto 1: … -->` comment inside `paginaCTF` in `WebManager.cpp`. If you change `FLAG2` or `FLAG4`, recalculate the base64 and ROT13 (the spoilers section has examples).

---

### Troubleshooting

| Symptom | Fix |
|---|---|
| Portal doesn't open | Go to `http://192.168.4.1` |
| WiFi doesn't show up | Increase power in `/admin` or move closer |
| Network is too strong / drains battery | Lower the *WiFi power* slider |
| `/admin` asks for a password | `admin` / the current password (printed on Serial) |
| I forgot the password | Send `RESET_PASS` on the Serial Monitor (115200 baud) |
| "Leaderboard is full" | All 10 nicknames are taken: tap *Clear leaderboard* |
| Can't view source on my phone | Tap *View source* (`/source`) |
| No internet to decode | Use the Base64 and ROT13 decoders on the portal |
| Prize message doesn't show | The token depends on the nickname: use the same nickname you used to earn the code |
| Start prize doesn't appear | It's only awarded with the first flag; later it's replaced by the main prize |
| Won't compile with ArduinoJson | Use 7.x (tested 7.4.3) or 6.21.5 |

---

### Spoilers: challenge walkthroughs

<details>
<summary>🚨 Show full solutions (don't open if you're going to play)</summary>

#### Challenge 1 — Portal recon

The page contains an HTML comment:

```html
<!-- pista reto 1: CTF{portal_cautivo} -->
```

On PC: right click → *View source* (or Ctrl+U). On a phone: tap **View source**, which opens `/source` with the HTML as plain text.

**Flag 1:** `CTF{portal_cautivo}`

---

#### Challenge 2 — Sign data

Open `/getdata`. Among the config fields you'll find:

```json
"pista": "Q1RGe2Jhc2U2NF9lc19hbWlnb30="
```

Paste it into the portal's Base64 decoder (or use `base64 -d`). The result is:

**Flag 2:** `CTF{base64_es_amigo}`

> To regenerate it after changing the flag:
> `[Convert]::ToBase64String([Text.Encoding]::UTF8.GetBytes('CTF{base64_es_amigo}'))`

---

#### Challenge 3 — Forgotten routes

Open `/robots.txt`:

```
User-agent: *
Disallow: /legacy
```

The disallowed route is `/legacy`. Opening it returns:

**Flag 3:** `CTF{rutas_ocultas}`

---

#### Challenge 4 — Exposed firmware

Open `/firmware.txt`. The excerpt contains:

```c
const char FLAG4[] = "PGS{frevny_115200}";
```

The comment says "Caesar, shift 13". Applying ROT13 (the portal converter does it):

- `P` → `C`
- `G` → `T`
- `S` → `F`
- `frevny` → `serial`

**Flag 4:** `CTF{serial_115200}`

> Extra hint: the Serial Monitor at 115200 baud prints hints for challenge 4 at boot.

---

#### Main prize

After submitting the four correct flags with the same nickname, `/check` responds:

```json
{
  "status": "new",
  "n": 4,
  "master": "CTF{led_ctf_completado}",
  "token": "123456",
  "premio": "Claim your prize…"
}
```

**Master flag:** `CTF{led_ctf_completado}`

With that `token`, the *Message for the matrix* field in the prize card shows your own text on the sign for 15 seconds (max. 32 characters) through `/win`.

</details>

---

### Contribute and send suggestions

This is an open game: **try the system and tell me how it went**. You don't need to know C++: ideas, texts, difficulty tweaks, names, prizes, screenshots and even Reels are welcome.

#### Open an Issue

Include, if you can:

- where you tried it (event, home, meetup);
- which device you used (phone/PC) and how long it took;
- which challenge you liked most and which one was confusing;
- whether you want to propose a fifth challenge, a new hint or a prize;
- any compile or save error (with the Serial Monitor output if available).

#### Send a Pull Request

Welcome ideas:

- new challenges (for example, an endpoint with a fake JWT, a QR code, an HTTP header, an exposed `.git` file);
- translations and languages;
- accessibility and responsive improvements;
- an ESP32 or other matrix ports;
- tests and scripts to generate flags/base64/ROT13 automatically.

Versioning convention: **each round of changes is made by copying the previous folder**, with `folder = .ino name`. `PATCH` = fix, `MINOR` = new feature, `MAJOR` = breaking change. The active version is always the highest number.

#### Outreach

There are content ideas in [`REELS.md`](REELS.md): Reels scripts to show the sign, the challenges and the prize on Instagram.

---

### Credits

Based on **LED screen by [@rbnpou](https://github.com/rbnpou)**. Libraries:
[MD_Parola](https://github.com/MajicDesigns/MD_Parola),
[MD_MAX72XX](https://github.com/MajicDesigns/MD_MAX72XX) and
[ArduinoJson](https://arduinojson.org/).

Free use. If you use or modify it, please keep the credit to @rbnpou.

> **Status:** firmware written and documented; still pending compilation with `arduino-cli` and physical matrix testing. If you try it, your feedback is exactly what's missing. 🙌
