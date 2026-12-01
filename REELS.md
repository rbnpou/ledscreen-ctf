# Reels para LED CTF — 7 ideas con guión

Formato: **9:16 vertical**, 15–45 s, subtítulos siempre activos (mucha gente mira sin sonido). El **gancho va en los primeros 1,5 s**: si no enganchás ahí, no hay segundo reel.

Convención de guion:

- **[PLANO]** qué se ve
- **[TEXTO]** lo que aparece en pantalla
- **[VOZ]** narración o texto hablado
- **[SFX]** música/efectos

> Regla general: no muestres las flags en los reels de "invitación". Guardá las resoluciones para el reel tutorial o para after del evento. Las flags están en el [README](README.md#spoilers-resoluciones-de-los-retos).

---

## 1. «Esto no es una WiFi» — el gancho

**Duración:** 20 s · **Objetivo:** que alguien se anime a conectarse.

| Tiempo | Guion |
|---|---|
| 0–2 s | **[PLANO]** Celular buscando redes; el dedo se detiene en `LED-CTF-Reto`. **[TEXTO]** «Esto NO es una WiFi cualquiera 👀» **[SFX]** beacon/scan beep. |
| 2–6 s | **[PLANO]** Se conecta y salta el portal oscuro con el título LED CTF. **[TEXTO]** «Te conectás y te sale un reto» **[VOZ]** «Che, ¿viste esta red rara? Es un cartel LED con un CTF adentro.» |
| 6–12 s | **[PLANO]** Scroll rápido por los 4 desafíos, sin abrir ninguno. **[TEXTO]** «4 retos · 0 apps · 0 internet» **[SFX]** whoosh por cada tarjeta. |
| 12–17 s | **[PLANO]** Corte a la matriz desplazando «LED CTF by @rbnpou». **[TEXTO]** «Sí, es un cartel. Y también un juego.» |
| 17–20 s | **[TEXTO]** «Probá el repo en el link de la bio 🧵» **[VOZ]** «Mandame tu nick y tu tiempo.¿Quién lo resuelve más rápido?» |

**CTA:** link al repo + «¿Te animás?».
**Hashtags:** `#CTF #ESP8266 #Arduino #CyberSecurity #Hardware #Retos #Wizardry`

**Notas:** grabá el escaneo de WiFi real en el lugar (mejor si hay ruido de fondo de evento). El contraste del portal oscuro contra la matriz encendida es lo más atractivo del reel.

---

## 2. «4 retos, 60 segundos, cero internet»

**Duración:** 35 s · **Objetivo:** show del recorrido sin spoilers.

| Tiempo | Guion |
|---|---|
| 0–2 s | **[TEXTO]** «Resolé un CTF… sin internet 📵» **[PLANO]** Portal cargando. |
| 2–10 s | **[PLANO]** Tocar *Ver código fuente* → aparece el HTML en texto. **[TEXTO]** «Reto 1: mirá el código» **[VOZ]** «En el celular también se puede: hay un botón que te muestra el fuente.» |
| 10–18 s | **[PLANO]** Tocar `/getdata` → JSON; luego el decodificador Base64. **[TEXTO]** «Reto 2: datos + base64» **[SFX]** tic-tac suave. |
| 18–26 s | **[PLANO]** Tocar `/robots.txt` y `/legacy`. **[TEXTO]** «Reto 3: las rutas que nadie mira» |
| 26–32 s | **[PLANO]** Tocar `/firmware.txt` y el conversor ROT13. **[TEXTO]** «Reto 4: el firmware filtrado» |
| 32–35 s | **[TEXTO]** «¿Cuál resolvés primero? 👇» **[VOZ]** «Todo está en el cartel. Probá y contame.» |

**CTA:** comentario con el número del reto favorito.
**Hashtags:** `#CTF #HackingEtico #ESP32 #ESP8266 #Maker #OpenSource`

**Notas:** usá velocidad 1,5× en las transiciones. No reveles ninguna flag: la gracia es que el viewer quiera probar.

---

## 3. «El premio que nadie esperaba» (sin spoilers de flags)

**Duración:** 25 s · **Objetivo:** mostrar incentivo y ranking.

| Tiempo | Guion |
|---|---|
| 0–2 s | **[PLANO]** Pantalla del ranking con nicks y progresos. **[TEXTO]** «Hay un ranking, ¿ves? 🏆» |
| 2–8 s | **[PLANO]** Primer acierto → aparece la tarjeta *Premio de inicio*. **[TEXTO]** «Con la primera flag ya ganás algo» **[VOZ]** «Por arrancar el camino ya tenés premio: una pegatina.» |
| 8–15 s | **[PLANO]** Tarjeta *Reto completado*, flag maestra tapada con emoji, código de 6 cifras. **[TEXTO]** «4/4 = premio mayor + ezine» |
| 15–21 s | **[PLANO]** Escribir «GRACIAS COMUNIDAD» y verlo desfilar en la matriz. **[TEXTO]** «Y tu mensaje en el cartel ✨» **[SFX]** sonido de matrix scrolling. |
| 21–25 s | **[VOZ]** «Los textos de los premios se cambian desde el panel, sin recompilar.» **[TEXTO]** «Personalizable para tu evento 🎁» |

**CTA:** «¿Qué premio pondrías vos?».
**Hashtags:** `#Maker #CTF #Comunidad #EventosTech #Adhesivos #Zine`

**Notas:** si mostrás la flag maestra, hacelo solo en un reel *after* del evento. Acá mejor taparla.

---

## 4. «Armando la bestia» — ASMR de hardware

**Duración:** 30 s · **Objetivo:** atraer al público maker/hardware.

| Tiempo | Guion |
|---|---|
| 0–2 s | **[PLANO]** Primer plano de los 4 módulos MAX7219 sin carcasa. **[TEXTO]** «32×8 LEDs. 4 módulos. 1 ESP8266.» **[SFX]** click de encendido. |
| 2–8 s | **[PLANO]** Conectar DIN/CLK/CS con pinzas, sin música, solo sonido ambiente. **[TEXTO]** «D7 · D5 · D8» |
| 8–15 s | **[PLANO]** Alimentar y arrancar: aparece «LED CTF by @rbnpou». **[TEXTO]** «Portal cautivo + matriz en una sola placa» |
| 15–23 s | **[PLANO]** Pan de la placa al celular con la WiFi conectada. **[VOZ]** «Se alimenta, levanta la red y ya está jugando.» |
| 23–30 s | **[TEXTO]** «¿Lo armás para tu próximo meetup? 👇» **[VOZ]** «Es un ladrillo, pero con objetivos.» |

**CTA:** «¿Querés el esquema de conexiones? Está en el README.»
**Hashtags:** #Arduino #ESP8266 #Electrónica #Maker #MAX7219 #Proyectos

**Notas:** grabá con luz lateral para que se vean los LEDs. El plano de la matriz desfilando texto es el gancho visual más fuerte.

---

## 5. «Cambié la clave y la potencia sin compilar»

**Duración:** 22 s · **Objetivo:** mostrar utilidad real para organizadores.

| Tiempo | Guion |
|---|---|
| 0–2 s | **[TEXTO]** «Configurar un evento en 20 segundos ⏱️» **[PLANO]** Login de `/admin`. |
| 2–8 s | **[PLANO]** Escribir nueva clave + confirmar → *Guardar*. **[TEXTO]** «Nueva clave, sin recompilar» **[VOZ]** «Cambio la clave del panel y ni tengo que abrir el IDE.» |
| 8–14 s | **[PLANO]** Deslizar potencia WiFi de 10.0 a 20.5 dBm → *Guardar potencia*. **[TEXTO]** «5 paradas: 0 → 20.5 dBm» |
| 14–18 s | **[PLANO]** Editar premio de inicio y premio final. **[TEXTO]** «Textos editables en EEPROM» |
| 18–22 s | **[TEXTO]** «Olvidaste la clave? RESET_PASS por Serial 😉» **[VOZ]** «Y si te olvidás, hay rescate por Serial.» |

**CTA:** «¿Qué opción sumarías al panel?».
**Hashtags:** #ESP8266 #AdminPanel #Wizardry #IoT #OpenSource

**Notas:** grabá la pantalla del celular en vertical con el navegador en modo escritorio si hace falta. Los campos de texto se ven mejor con zoom 100 %.

---

## 6. «Me olvidé la clave… y la recuperé» (comedia)

**Duración:** 18 s · **Objetivo:** mostrar que el proyecto es amigable y tener un reel distinto.

| Tiempo | Guion |
|---|---|
| 0–2 s | **[PLANO]** Portal pidiendo usuario/clave, cara de confusión (afuera de cámara). **[TEXTO]** «Cuando cambiaste la clave y la olvidaste 😭» |
| 2–7 s | **[PLANO]** Abrir Monitor Serial a 115200. **[TEXTO]** «No regrabes nada todavía» **[SFX]** tecleo. |
| 7–12 s | **[PLANO]** Escribir `RESET_PASS` + Enter → mensaje «clave admin restaurada». **[TEXTO]** «RESET_PASS y listo ✅» |
| 12–18 s | **[PLANO]** Volver al `/admin` y entrar. **[TEXTO]** «Vuelta a empezar, sin soldador» **[VOZ]** «A veces el mejor debugging es no hacer nada.» |

**CTA:** «Guardá este truco para tu próximo evento.»
**Hashtags:** #Programación #Debugging #ESP8266 #DevHumor #Maker

**Notas:** el gag funciona mejor con efecto de sonido de "tecleo frenético" y un corte seco al mensaje del Serial.

---

## 7. «Del spoiler al aplauso» — tutorial (⚠️ con resolución)

**Duración:** 40 s · **Objetivo:** enseñar una resolución; **publicar solo después del evento**.

| Tiempo | Guion |
|---|---|
| 0–2 s | **[TEXTO]** «Te muestro cómo se resuelve el reto del base64 🧠» |
| 2–10 s | **[PLANO]** Abrir `/getdata`, resaltar `"pista"`. **[VOZ]** «Acá está el campo pista, codificado en base64.» |
| 10–20 s | **[PLANO]** Pegar en el decodificador del portal → aparece la flag. **[TEXTO]** «Sin internet, todo en la página» |
| 20–28 s | **[PLANO]** Copiar con 📋 y enviar en el formulario. **[TEXTO]** «1/4 ✅ + premio de inicio» |
| 28–36 s | **[PLANO]** Mostrar tarjeta de premio y mensaje en la matriz. **[VOZ]** «Y con la primera flag ya tenés premio.» |
| 36–40 s | **[TEXTO]** «Los otros 3 retos están en el README 👇» |

**CTA:** «¿Querés que haga tutorial de los otros tres?».
**Hashtags:** #Tutorial #CTF #Base64 #Ciberseguridad #AprendeHaciendo

**Notas:** este reel **sí spoilea** una flag. Si lo usás para promocionar un evento, publicalo recién después de que termine, o poné "SPOILER" en la portada.

---

## Bonus: checklist antes de publicar

- [ ] Primeros 1,5 s con gancho claro y texto grande.
- [ ] Subtítulos activos (sin sonido también se entiende).
- [ ] Vertical 9:16 y luz suficiente sobre la matriz.
- [ ] Sin flags visibles en los reels de invitación.
- [ ] CTA concreto: link al repo, comentario con tu tiempo o sugerencia.
- [ ] Etiquetá a @rbnpou y a tu comunidad/colectivo.
- [ ] Guardá el reel como *destacado* tipo «CTF», «Hardware» y «Premios».
