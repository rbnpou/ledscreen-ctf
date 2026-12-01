#include "WebManager.h"

// ---------------------------------------------------------------------------
// Portal del CTF (lo ve quien se conecta a la WiFi)
// ---------------------------------------------------------------------------
const char paginaCTF[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>LED CTF — by @rbnpou</title>
    <style>
        body { font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif; background:#0d1117; color:#e6edf3; padding:15px; max-width:520px; margin:auto; line-height:1.45; }
        .card { background:#161b22; border:1px solid #30363d; padding:18px; border-radius:12px; margin-bottom:16px; }
        h1 { color:#58a6ff; text-align:center; margin:0 0 4px 0; font-size:26px; }
        h2 { color:#79c0ff; font-size:18px; margin-top:0; border-bottom:1px solid #30363d; padding-bottom:6px; }
        h3 { color:#7ee787; font-size:15px; margin:14px 0 6px 0; }
        .sub { text-align:center; color:#8b949e; font-size:13px; margin-top:0; }
        .counter { text-align:center; color:#d2a8ff; font-size:14px; background:#1f1b2e; padding:8px; border-radius:8px; }
        details { background:#0d1117; border:1px solid #30363d; border-radius:8px; padding:9px 11px; margin-bottom:8px; }
        summary { cursor:pointer; font-weight:bold; color:#ffa657; }
        details p { color:#9ba6b2; font-size:13px; margin:8px 0 0 0; }
        input[type="text"] { width:100%; padding:10px; margin:6px 0 10px 0; border:1px solid #30363d; border-radius:6px; font-size:15px; box-sizing:border-box; background:#0d1117; color:#e6edf3; }
        button { background:#238636; color:white; border:none; padding:11px 14px; border-radius:8px; cursor:pointer; font-size:15px; font-weight:bold; width:100%; }
        button:hover { background:#2ea043; }
        .btn-premio { background:#8957e5; } .btn-premio:hover { background:#a371f7; }
        .btn-copiar { background:#30363d; color:#58a6ff; width:auto; padding:5px 10px; font-size:12px; margin-top:0; }
        .btn-copiar:hover { background:#484f58; }
        #estado { text-align:center; font-weight:bold; min-height:20px; }
        #nickBox { background:#1f1b2e; border:1px solid #8957e5; padding:10px; border-radius:8px; margin:8px 0; }
        code { background:#0d1117; border:1px solid #30363d; padding:2px 6px; border-radius:4px; color:#a5d6ff; word-break:break-all; }
        .muted { color:#8b949e; font-size:13px; }
        a { color:#58a6ff; }
        .admin { text-align:center; font-size:12px; margin-top:16px; }
        .admin a { color:#6e7681; }
        ol, ul { padding-left:22px; margin:6px 0; }
        li { margin-bottom:4px; }
    </style>
</head>
<body>
    <!-- pista reto 1: CTF{portal_cautivo} -->
    <div class="card">
        <h1>LED CTF</h1>
        <p class="sub">Matriz LED 32×8 · un reto de @rbnpou</p>
        <p class="counter">Conexiones al equipo: <b id="conexiones">…</b></p>
        <p>Hay <b>4 flags</b> escondidas entre este portal, sus datos y el firmware del cartel. Enviá cada flag para sumar puntos. Podés volver cuando quieras.</p>
    </div>

    <div class="card">
        <h2>Los 4 desafíos</h2>
        <details><summary>1 · Recon del portal</summary>
            <p>Algo se esconde en el código de esta misma página. En PC mirá el fuente (Ctrl+U); en el celular tocá <a href="/source">Ver código fuente</a>.</p>
            <details><summary>Pista</summary><p>Buscá un comentario HTML.</p></details>
        </details>
        <details><summary>2 · Datos del cartel</summary>
            <p>Tocá <a href="/getdata">/getdata</a>: entrega la configuración y tiene un campo extra. Pegá su contenido en el decodificador Base64 de abajo.</p>
            <details><summary>Pista</summary><p>El campo se llama <code>pista</code>. Base64 termina en <code>=</code>.</p></details>
        </details>
        <details><summary>3 · Rutas olvidadas</summary>
            <p>Tocá <a href="/robots.txt">/robots.txt</a>: los bots dejan pistas de lo que no deben mirar.</p>
            <details><summary>Pista</summary><p>La ruta prohibida es <a href="/legacy">/legacy</a>.</p></details>
        </details>
        <details><summary>4 · Firmware expuesto</summary>
            <p>Tocá <a href="/firmware.txt">/firmware.txt</a>. La cuarta flag está cifrada con César, desplazamiento 13; usá el conversor ROT13 de abajo.</p>
            <details><summary>Pista</summary><p>ROT13: la A es N y la C es P.</p></details>
        </details>
    </div>

    <div class="card">
        <h2>Herramientas (sin internet)</h2>
        <p class="muted">Pegá lo que encontraste y convertilo acá mismo, desde el celular.</p>
        <label>Base64 → texto</label>
        <input type="text" id="b64in" placeholder="Pegá el base64" autocomplete="off" spellcheck="false">
        <button onclick="decodificarBase64()">Decodificar Base64</button>
        <p><code id="b64out"></code> <button class="btn-copiar" onclick="copiarFlag('b64out')">📋 Copiar flag</button></p>
        <label>ROT13 → texto</label>
        <input type="text" id="rotin" placeholder="Pegá el texto cifrado" autocomplete="off" spellcheck="false">
        <button onclick="decodificarRot13()">Aplicar ROT13</button>
        <p><code id="rotout"></code> <button class="btn-copiar" onclick="copiarFlag('rotout')">📋 Copiar flag</button></p>
    </div>

    <div class="card">
        <h2>Enviar flag</h2>
        <input type="text" id="flag" placeholder="CTF{...}" autocomplete="off" spellcheck="false">
        <div id="nickBox" hidden>
            <b style="color:#d2a8ff;">¡Correcto! ¿Con qué nombre querés aparecer en el ranking?</b>
            <input type="text" id="nick" maxlength="12" placeholder="Tu nick (máx. 12)" autocomplete="off">
        </div>
        <button id="btnEnviar" onclick="enviarFlag()">Enviar flag</button>
        <p id="estado"></p>
    </div>

    <div class="card" id="premioInicio" hidden>
        <h2>🎁 Premio de inicio</h2>
        <p id="premioInicioTexto"></p>
        <p>Tu código: <code id="codigoInicio"></code></p>
        <input type="text" id="msgInicio" maxlength="32" placeholder="Mensaje para la matriz (máx. 32)">
        <button class="btn-premio" onclick="mostrarEnMatrizInicio()">Mostrar mensaje en la matriz</button>
    </div>

    <div class="card" id="premio" hidden>
        <h2>🎉 ¡Reto completado!</h2>
        <p>Flag maestra: <code id="master"></code></p>
        <p id="premioTexto"></p>
        <p>Tu código: <code id="codigo"></code></p>
        <input type="text" id="msg" maxlength="32" placeholder="Mensaje para la matriz (máx. 32)">
        <button class="btn-premio" onclick="mostrarEnMatriz()">Mostrar mensaje en la matriz</button>
    </div>

    <div class="card">
        <h2>Marcador</h2>
        <div id="score">Cargando…</div>
    </div>

    <p class="admin"><a href="/admin">Acceso administrador</a></p>

<script>
    let nick = sessionStorage.getItem('ctfNick') || '';
    let tokenActual = '';

    function esc(s) {
        return String(s).replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
    }
    function estado(txt, color) {
        const el = document.getElementById('estado');
        el.textContent = txt; el.style.color = color || '#e6edf3';
    }
    function tomarNick() {
        const box = document.getElementById('nickBox');
        if (!box.hidden) {
            const v = document.getElementById('nick').value.trim();
            if (v) { nick = v; sessionStorage.setItem('ctfNick', v); }
        }
    }
    async function enviarFlag() {
        tomarNick();
        const flag = document.getElementById('flag').value.trim();
        if (!flag) { estado('Escribí una flag primero.', '#ff7b72'); return; }
        const payload = { flag: flag };
        if (nick) payload.nick = nick;
        let data;
        try {
            const res = await fetch('/check', {
                method: 'POST', headers: {'Content-Type':'application/json'},
                body: JSON.stringify(payload)
            });
            data = await res.json();
        } catch (e) { estado('Sin conexión con el cartel.', '#ff7b72'); return; }

        if (data.status === 'need_nick') {
            document.getElementById('nickBox').hidden = false;
            document.getElementById('btnEnviar').textContent = 'Guardar nombre y enviar';
            estado('¡Flag correcta! Elegí tu nick y volvé a enviar.', '#7ee787');
            document.getElementById('nick').focus();
        } else if (data.status === 'wrong') {
            estado('Esa no es la flag. Seguí buscando.', '#ff7b72');
        } else if (data.status === 'dup') {
            estado('Ya enviaste esa flag. Llevás ' + data.n + '/4.', '#d2a8ff');
            if (data.n === 1 && data.tokenInicio) mostrarPremioInicio(data);
            cargarScore();
        } else if (data.status === 'full') {
            estado('El ranking está lleno (10 participantes).', '#ff7b72');
        } else if (data.status === 'ok') {
            document.getElementById('flag').value = '';
            document.getElementById('nickBox').hidden = true;
            if (data.n === 1) {
                mostrarPremioInicio(data);
                estado('¡Primer acierto! Ya podés reclamar el premio de inicio.', '#7ee787');
            } else {
                estado('¡Correcto! Llevás ' + data.n + '/4.', '#7ee787');
            }
            cargarScore();
        } else if (data.status === 'new' || data.status === 'complete') {
            document.getElementById('flag').value = '';
            document.getElementById('nickBox').hidden = true;
            document.getElementById('premioInicio').hidden = true;
            mostrarPremio(data);
            estado('¡Completaste los 4 retos!', '#7ee787');
            cargarScore();
        } else {
            estado('Respuesta inesperada del servidor.', '#ff7b72');
        }
    }
    function decodificarBase64() {
        const s = document.getElementById('b64in').value.trim();
        const out = document.getElementById('b64out');
        if (!s) { out.textContent = ''; return; }
        try {
            const bytes = Uint8Array.from(atob(s), c => c.charCodeAt(0));
            out.textContent = new TextDecoder('utf-8').decode(bytes);
        } catch (e) {
            try { out.textContent = decodeURIComponent(escape(atob(s))); }
            catch (e2) { out.textContent = 'Base64 inválido'; }
        }
    }
    function decodificarRot13() {
        const s = document.getElementById('rotin').value;
        document.getElementById('rotout').textContent = s.replace(/[A-Za-z]/g, c => {
            const base = c <= 'Z' ? 65 : 97;
            return String.fromCharCode((c.charCodeAt(0) - base + 13) % 26 + base);
        });
    }
    function mostrarPremio(d) {
        tokenActual = d.token || '';
        document.getElementById('master').textContent = d.master || '';
        document.getElementById('premioTexto').textContent = d.premio || '';
        document.getElementById('codigo').textContent = tokenActual;
        document.getElementById('premio').hidden = false;
    }
    let tokenInicio = '';
    function copiarFlag(id) {
        const valor = document.getElementById(id).textContent.trim();
        if (!valor) { estado('Primero decodificá el texto.', '#ff7b72'); return; }
        document.getElementById('flag').value = valor;
        try { navigator.clipboard.writeText(valor).catch(()=>{}); } catch (e) {}
        estado('Flag copiada al campo de envío.', '#7ee787');
        document.getElementById('flag').scrollIntoView({behavior:'smooth', block:'center'});
    }
    function mostrarPremioInicio(d) {
        tokenInicio = d.tokenInicio || '';
        document.getElementById('premioInicioTexto').textContent = d.premioInicio || '';
        document.getElementById('codigoInicio').textContent = tokenInicio;
        document.getElementById('premioInicio').hidden = false;
    }
    async function enviarMensaje(tokenValue, msgId) {
        const msg = document.getElementById(msgId).value.trim();
        if (!msg) { estado('Escribí un mensaje primero.', '#ff7b72'); return; }
        const url = '/win?nick=' + encodeURIComponent(nick) +
                    '&msg=' + encodeURIComponent(msg) +
                    '&token=' + encodeURIComponent(tokenValue);
        try {
            const res = await fetch(url, {method:'POST'});
            const txt = await res.text();
            estado(txt.indexOf('OK') >= 0 ? '¡Mensaje en la matriz durante 15 s!' : 'No se pudo mostrar el mensaje.',
                   txt.indexOf('OK') >= 0 ? '#7ee787' : '#ff7b72');
        } catch (e) { estado('Error de conexión.', '#ff7b72'); }
    }
    async function mostrarEnMatriz() { await enviarMensaje(tokenActual, 'msg'); }
    async function mostrarEnMatrizInicio() { await enviarMensaje(tokenInicio, 'msgInicio'); }
    async function cargarScore() {
        try {
            const res = await fetch('/score?t=' + Date.now());
            const d = await res.json();
            document.getElementById('conexiones').textContent = d.conexiones;
            let h = '<h3>🏆 Completaron (4/4)</h3>';
            if (!d.ganadores || d.ganadores.length === 0) {
                h += '<p class="muted">Todavía nadie. Podés ser el primero.</p>';
            } else {
                h += '<ol>' + d.ganadores.map(x => '<li><b>' + esc(x.nick) + '</b></li>').join('') + '</ol>';
            }
            h += '<h3>En camino</h3>';
            if (!d.enCamino || d.enCamino.length === 0) {
                h += '<p class="muted">Sumate: enviá tu primera flag.</p>';
            } else {
                h += '<ul>' + d.enCamino.map(x => '<li>' + esc(x.nick) + ' — <b>' + x.n + '/4</b></li>').join('') + '</ul>';
            }
            document.getElementById('score').innerHTML = h;
        } catch (e) {}
    }
    fetch('/visit', {method:'POST'}).catch(()=>{});
    cargarScore();
    setInterval(cargarScore, 15000);
</script>
</body>
</html>
)rawliteral";

// ---------------------------------------------------------------------------
// Panel de administración (el de siempre, con resets del CTF)
// ---------------------------------------------------------------------------
const char paginaAdminHTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>LED CTF — Admin</title>
    <style>
        body { font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif; background: #f4f7f6; color: #333; padding: 15px; max-width: 480px; margin: auto; }
        .card { background: white; padding: 20px; border-radius: 12px; box-shadow: 0 4px 10px rgba(0,0,0,0.08); margin-bottom: 20px; }
        h2 { color: #007bff; text-align: center; margin-top: 0; }
        h3 { border-bottom: 2px solid #007bff; padding-bottom: 5px; color: #444; }
        button { background: #007bff; color: white; border: none; padding: 12px 15px; border-radius: 8px; cursor: pointer; font-size: 15px; font-weight: bold; width: 100%; transition: background 0.2s; margin-top: 5px;}
        button:hover { background: #0056b3; }
        .btn-show { background: #28a745; width: auto; padding: 6px 12px; font-size: 13px; float: right; border-radius: 6px; }
        .btn-show:hover { background: #218838; }
        .btn-restart { background: #dc3545; margin-top: 12px; }
        .btn-restart:hover { background: #c82333; }
        input[type="text"] { width: 100%; padding: 10px; margin: 6px 0 12px 0; border: 1px solid #ccc; border-radius: 6px; font-size: 15px; box-sizing: border-box; }
        textarea { width: 100%; padding: 10px; margin: 6px 0 12px 0; border: 1px solid #ccc; border-radius: 6px; font-size: 14px; box-sizing: border-box; resize: vertical; min-height: 64px; }
        input[type="range"] { width: 100%; margin: 2px 0 10px 0; }
        select { width: 100%; padding: 9px; margin: 5px 0 12px 0; border: 1px solid #ccc; border-radius: 6px; font-size: 15px; background: white; box-sizing: border-box; }
        label { display: block; font-size: 13px; color: #555; margin-top: 8px; }
        .group-box { background: #fafbfc; border: 1px solid #e1e4e8; padding: 12px; border-radius: 8px; margin-bottom: 15px; }
        .active-badge { color: #28a745; font-size: 13px; font-weight: bold; }
        .valor { color: #007bff; font-weight: bold; }
        .nota { font-size: 12px; color: #888; text-align: center; margin-top: 4px; }
    </style>
</head>
<body>
    <div class="card">
        <h2>LED CTF · Admin</h2>
        <p style="text-align:center; color:#666; font-size:14px;">Configura tus 3 grupos de frases.</p>
        <div id="editor">Conectando y cargando datos...</div>
        <button onclick="guardarTodo()" style="background:#28a745; margin-top: 15px;">💾 Guardar todos los cambios</button>
        <p style="text-align:center; color:#666; font-size:14px;">LED screen by @rbnpou</p>
    </div>

    <div class="card">
        <h2>Textos de premios</h2>
        <p class="nota">Se muestran a quien gana cada premio. Máx. 120 caracteres.</p>
        <label>Premio de inicio (primera flag):</label>
        <textarea id="premioInicioAdmin" maxlength="120"></textarea>
        <label>Premio final (4/4):</label>
        <textarea id="premioFinalAdmin" maxlength="120"></textarea>
        <button onclick="guardarTextos()">💾 Guardar textos de premios</button>
        <p class="nota" id="estadoTextos"></p>
    </div>

    <div class="card">
        <h2>Potencia WiFi</h2>
        <label>Intensidad de la red: <span class="valor" id="valWifi">10.0 dBm</span></label>
        <input type="range" id="wifiPower" min="0" max="4" step="1" value="2">
        <p class="nota">5 paradas: 0 = 0.0 dBm (mínimo, ahorra energía) · 2 = 10.0 dBm · 4 = 20.5 dBm (máximo).</p>
        <button onclick="guardarPotencia()">💾 Guardar potencia WiFi</button>
        <p class="nota" id="estadoWifi"></p>
    </div>

    <div class="card">
        <h2>Clave de administrador</h2>
        <p class="nota">Máx. 31 caracteres. Si la olvidás: escribí <b>RESET_PASS</b> en el Monitor Serial (115200 baud).</p>
        <label>Nueva contraseña:</label>
        <input type="password" id="passNueva" maxlength="31" autocomplete="new-password">
        <label>Confirmar contraseña:</label>
        <input type="password" id="passConfirmar" maxlength="31" autocomplete="new-password">
        <button onclick="cambiarPassword()">🔑 Cambiar contraseña</button>
        <p class="nota" id="estadoPass"></p>
    </div>

    <div class="card">
        <h2>Estadísticas del CTF</h2>
        <p>Conexiones al portal: <span class="valor" id="conexiones">…</span></p>
        <button onclick="resetContador()">Reset contador de conexiones</button>
        <button onclick="resetRanking()" class="btn-restart">Limpiar ranking</button>
    </div>

    <div class="card">
        <h2>Configuración de pantalla</h2>

        <label>Brillo (intensidad): <span class="valor" id="valInt">5</span></label>
        <input type="range" id="intensidad" min="0" max="15" value="5">

        <label>Velocidad (ms por paso): <span class="valor" id="valVel">90</span></label>
        <input type="range" id="velocidad" min="10" max="500" step="10" value="90">

        <label>Pausa (ms): <span class="valor" id="valPausa">0</span></label>
        <input type="range" id="pausa" min="0" max="2000" step="50" value="0">

        <label style="margin-top:14px;"><input type="checkbox" id="invertido" style="width:auto; margin-right:6px;"> Letras en negativo</label>

        <label>Dirección del texto:</label>
        <select id="direccion">
            <option value="0">Izquierda</option>
            <option value="1">Derecha</option>
            <option value="2">Arriba</option>
            <option value="3">Abajo</option>
        </select>

        <label>Transición de entrada:</label>
        <select id="entrada">
            <option value="0">Sin transición (scroll continuo)</option>
            <option value="1">Desplazamiento</option>
            <option value="2">Imprimir</option>
            <option value="3">Barrido</option>
            <option value="4">Barrido con barra</option>
            <option value="5">Disolver</option>
            <option value="6">Persianas</option>
            <option value="7">Malla</option>
            <option value="8">Aleatorio</option>
            <option value="9">Fundido</option>
            <option value="10">Abrir</option>
            <option value="11">Cerrar</option>
            <option value="12">Escaneo horizontal</option>
            <option value="13">Escaneo vertical</option>
            <option value="14">Crecer desde abajo</option>
            <option value="15">Crecer desde arriba</option>
            <option value="16">Cortar</option>
        </select>

        <label>Transición de salida:</label>
        <select id="salida">
            <option value="0">Sin transición (scroll continuo)</option>
            <option value="1">Desplazamiento</option>
            <option value="2">Imprimir</option>
            <option value="3">Barrido</option>
            <option value="4">Barrido con barra</option>
            <option value="5">Disolver</option>
            <option value="6">Persianas</option>
            <option value="7">Malla</option>
            <option value="8">Aleatorio</option>
            <option value="9">Fundido</option>
            <option value="10">Abrir</option>
            <option value="11">Cerrar</option>
            <option value="12">Escaneo horizontal</option>
            <option value="13">Escaneo vertical</option>
            <option value="14">Crecer desde abajo</option>
            <option value="15">Crecer desde arriba</option>
            <option value="16">Cortar</option>
        </select>

        <label>Nombre de la red WiFi (SSID):</label>
        <input type="text" id="ssid" maxlength="31" placeholder="LED-CTF-Reto">
        <p class="nota">El cambio de SSID se aplica al reiniciar el dispositivo.</p>

        <button class="btn-restart" onclick="reiniciar()">🔄 Reiniciar dispositivo</button>
        <pre id="debug" style="font-size:11px; color:#888; white-space:pre-wrap; margin-top:10px;"></pre>
        <pre id="debugSave" style="font-size:11px; color:#c00; white-space:pre-wrap;"></pre>
    </div>

<script>
    let datosGlobales = [];
    let grupoActivo = 0;
    const POTENCIAS_WIFI = [0, 5, 10, 15, 20.5];
    function dbmWifi(i) {
        let idx = Math.min(4, Math.max(0, i | 0));
        return POTENCIAS_WIFI[idx].toFixed(1) + ' dBm';
    }

    function escaparHTML(str) {
        return String(str)
            .replace(/&/g, "&amp;")
            .replace(/</g, "&lt;")
            .replace(/>/g, "&gt;")
            .replace(/"/g, "&quot;")
            .replace(/'/g, "&#39;");
    }
    function valorONumero(valor, porDefecto) {
        let n = parseInt(valor, 10);
        return isNaN(n) ? porDefecto : n;
    }
    async function cargarDatos() {
        try {
            let res = await fetch('/getdata?t=' + Date.now());
            if (!res.ok) throw new Error("Error en servidor");
            let data = await res.json();
            datosGlobales = data.grupos;
            grupoActivo = data.activo;
            aplicarConfig(data);
            renderizar();
        } catch (e) {
            document.getElementById('editor').innerHTML = '<p style="color:red; text-align:center;">Error cargando datos. Toca aquí para <button onclick="cargarDatos()">Reintentar</button></p>';
        }
    }
    function aplicarConfig(data) {
        let intensidad = valorONumero(data.intensidad, 5);
        let velocidad  = valorONumero(data.velocidad, 90);
        let pausa      = valorONumero(data.pausa, 0);
        document.getElementById('intensidad').value = intensidad;
        document.getElementById('velocidad').value = velocidad;
        document.getElementById('pausa').value = pausa;
        document.getElementById('valInt').textContent = intensidad;
        document.getElementById('valVel').textContent = velocidad;
        document.getElementById('valPausa').textContent = pausa;
        document.getElementById('invertido').checked =
            (data.invertido === true || data.invertido === 1 || data.invertido === "1");
        document.getElementById('direccion').value = valorONumero(data.direccion, 0);
        document.getElementById('entrada').value = valorONumero(data.entrada, 1);
        document.getElementById('salida').value = valorONumero(data.salida, 1);
        document.getElementById('ssid').value = data.ssid || "";
        document.getElementById('premioInicioAdmin').value = data.premioInicio || "";
        document.getElementById('premioFinalAdmin').value = data.premio || "";
        let potencia = valorONumero(data.wifiPower, 2);
        document.getElementById('wifiPower').value = potencia;
        document.getElementById('valWifi').textContent = dbmWifi(potencia);
        let dbg = document.getElementById('debug');
        if (dbg) {
            dbg.textContent = 'inv=' + JSON.stringify(data.invertido) +
                              ' dir=' + JSON.stringify(data.direccion) +
                              ' in=' + JSON.stringify(data.entrada) +
                              ' out=' + JSON.stringify(data.salida);
        }
    }
    function renderizar() {
        let html = "";
        for(let g=0; g<3; g++) {
            let esActivo = (g === grupoActivo);
            let estadoTexto = esActivo ? `<span class="active-badge">🟢 [ACTIVO]</span>` : "";
            html += `<div class="group-box">
                        <h3>Grupo ${g+1} ${estadoTexto} <button class="btn-show" onclick="seleccionar(${g})">Mostrar</button></h3>`;
            for(let f=0; f<5; f++) {
                let val = (datosGlobales[g] && datosGlobales[g][f]) ? datosGlobales[g][f] : "";
                html += `<label style="font-size:13px; color:#555;">Frase ${f+1}:</label>
                         <input type="text" id="g${g}_f${f}" value="${escaparHTML(val)}" placeholder="Escribe tu frase...">`;
            }
            html += `</div>`;
        }
        document.getElementById('editor').innerHTML = html;
    }
    async function seleccionar(g) {
        try { await fetch(`/select?g=${g}`); alert(`¡Grupo ${g+1} activado en la matriz!`); cargarDatos(); }
        catch(e) { alert("Error al cambiar de grupo."); }
    }
    async function guardarTodo() {
        let nuevosGrupos = [];
        for(let g=0; g<3; g++) {
            let frases = [];
            for(let f=0; f<5; f++) {
                let input = document.getElementById(`g${g}_f${f}`);
                frases.push(input ? input.value : "");
            }
            nuevosGrupos.push(frases);
        }
        let payload = {
            grupos: nuevosGrupos,
            intensidad: parseInt(document.getElementById('intensidad').value),
            velocidad: parseInt(document.getElementById('velocidad').value),
            pausa: parseInt(document.getElementById('pausa').value),
            invertido: document.getElementById('invertido').checked ? 1 : 0,
            direccion: parseInt(document.getElementById('direccion').value),
            entrada: parseInt(document.getElementById('entrada').value),
            salida: parseInt(document.getElementById('salida').value),
            ssid: document.getElementById('ssid').value
        };
        let dbgSave = document.getElementById('debugSave');
        if (dbgSave) dbgSave.textContent = 'ENVIANDO inv=' + payload.invertido + ' dir=' + payload.direccion;
        try {
            let res = await fetch('/save', {
                method: 'POST', headers: {'Content-Type':'application/json'},
                body: JSON.stringify(payload)
            });
            let txt = await res.text();
            if (dbgSave) dbgSave.textContent += ' | RESP=' + res.status + ' body=' + txt.substring(0, 60);
            if(res.ok) alert("¡Cambios guardados con éxito en la memoria!");
            else alert("Error al guardar en el dispositivo.");
        } catch(e) {
            if (dbgSave) dbgSave.textContent += ' | ERROR=' + e.message;
            alert("Error de conexión al guardar.");
        }
        cargarDatos();
    }
    async function reiniciar() {
        if (!confirm('¿Reiniciar el dispositivo? El nuevo SSID se aplicará al volver a encenderse.')) return;
        try { await fetch('/reboot', { method: 'POST' }); } catch(e) {}
        document.getElementById('editor').innerHTML = '<p style="text-align:center;">Reiniciando... Conéctate de nuevo a la WiFi.</p>';
    }
    async function cargarStats() {
        try {
            let res = await fetch('/score?t=' + Date.now());
            let d = await res.json();
            document.getElementById('conexiones').textContent = d.conexiones;
        } catch(e) {}
    }
    async function guardarPotencia() {
        const pasos = parseInt(document.getElementById('wifiPower').value, 10);
        const estado = document.getElementById('estadoWifi');
        try {
            let res = await fetch('/savewifi', {
                method: 'POST', headers: {'Content-Type':'application/json'},
                body: JSON.stringify({power: pasos})
            });
            estado.textContent = res.ok ? 'Potencia guardada y aplicada.' : 'Error al guardar.';
            estado.style.color = res.ok ? '#28a745' : '#dc3545';
        } catch (e) { estado.textContent = 'Error de conexión.'; estado.style.color = '#dc3545'; }
    }
    async function cambiarPassword() {
        const nueva = document.getElementById('passNueva').value;
        const conf = document.getElementById('passConfirmar').value;
        const estado = document.getElementById('estadoPass');
        if (!nueva) { estado.textContent = 'La contraseña no puede quedar vacía.'; estado.style.color = '#dc3545'; return; }
        if (nueva !== conf) { estado.textContent = 'Las contraseñas no coinciden.'; estado.style.color = '#dc3545'; return; }
        try {
            let res = await fetch('/changepassword', {
                method: 'POST', headers: {'Content-Type':'application/json'},
                body: JSON.stringify({password: nueva, confirmar: conf})
            });
            if (res.ok) {
                estado.textContent = 'Contraseña cambiada. Puede que el navegador pida la nueva al recargar.';
                estado.style.color = '#28a745';
                document.getElementById('passNueva').value = '';
                document.getElementById('passConfirmar').value = '';
            } else {
                estado.textContent = 'No se pudo cambiar la contraseña.'; estado.style.color = '#dc3545';
            }
        } catch (e) { estado.textContent = 'Error de conexión.'; estado.style.color = '#dc3545'; }
    }
    async function guardarTextos() {
        const payload = {
            premio: document.getElementById('premioFinalAdmin').value,
            premioInicio: document.getElementById('premioInicioAdmin').value
        };
        const estado = document.getElementById('estadoTextos');
        try {
            let res = await fetch('/savetextos', {
                method: 'POST', headers: {'Content-Type':'application/json'},
                body: JSON.stringify(payload)
            });
            estado.textContent = res.ok ? 'Textos guardados en el dispositivo.' : 'Error al guardar.';
            estado.style.color = res.ok ? '#28a745' : '#dc3545';
        } catch (e) {
            estado.textContent = 'Error de conexión.'; estado.style.color = '#dc3545';
        }
    }
    async function resetContador() {
        if (!confirm('¿Poner el contador de conexiones en cero?')) return;
        try { await fetch('/resetcontador', {method:'POST'}); cargarStats(); } catch(e) { alert('Error'); }
    }
    async function resetRanking() {
        if (!confirm('¿Borrar los 10 participantes y sus flags?')) return;
        try { await fetch('/resetranking', {method:'POST'}); cargarStats(); } catch(e) { alert('Error'); }
    }
    let pares = [['intensidad','valInt'], ['velocidad','valVel'], ['pausa','valPausa']];
    for (let par of pares) {
        let el = document.getElementById(par[0]);
        el.addEventListener('input', function() { document.getElementById(par[1]).textContent = el.value; });
    }
    document.getElementById('wifiPower').addEventListener('input', function() {
        document.getElementById('valWifi').textContent = dbmWifi(parseInt(this.value, 10));
    });
    cargarDatos();
    cargarStats();
</script>
</body>
</html>
)rawliteral";

// ---------------------------------------------------------------------------
// Manager
// ---------------------------------------------------------------------------

WebManager::WebManager(const char* ssid, DisplayManager* dispMgr, CtfManager* ctfMgr)
  : server(80), displayManager(dispMgr), ctfManager(ctfMgr), ssid(ssid) {}

void WebManager::begin() {
  const char* ssidActivo = displayManager->getSSID();
  if (ssidActivo[0] == '\0') {
    displayManager->setSSID(ssid);
    displayManager->saveToEEPROM();
    ssidActivo = displayManager->getSSID();
  }

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssidActivo);
  // Potencia configurable desde /admin: 5 paradas (0.0 … 20.5 dBm).
  WiFi.setOutputPower(ctfManager->getWifiPowerDbm());

  dnsServer.start(53, "*", WiFi.softAPIP());
  setupRoutes();
  server.begin();
}

void WebManager::handleClients() {
  dnsServer.processNextRequest();
  server.handleClient();
}

void WebManager::redirectToPortal() {
  IPAddress ip = WiFi.softAPIP();
  char url[48];
  snprintf(url, sizeof(url), "http://%u.%u.%u.%u/", ip[0], ip[1], ip[2], ip[3]);
  server.sendHeader("Location", url, true);
  server.send(302, "text/plain", "");
}

bool WebManager::requireAuth() {
  if (server.authenticate("admin", ctfManager->getPassword())) return true;
  server.sendHeader("WWW-Authenticate", "Basic realm=\"LED CTF Admin\"");
  server.send(401, "text/plain", "No autorizado");
  return false;
}

void WebManager::sanitizarNick(const char* in, char* out, size_t len) {
  size_t j = 0;
  if (in != nullptr) {
    while (*in == ' ' || *in == '\t') in++;
    for (size_t i = 0; in[i] != '\0' && j + 1 < len; i++) {
      char c = in[i];
      bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                (c >= '0' && c <= '9') || c == ' ' || c == '_' || c == '-';
      if (ok) out[j++] = c;
    }
  }
  while (j > 0 && out[j - 1] == ' ') j--;
  out[j] = '\0';
}

void WebManager::sanitizarMsg(const char* in, char* out, size_t len) {
  size_t j = 0;
  if (in != nullptr) {
    for (size_t i = 0; in[i] != '\0' && j + 1 < len; i++) {
      unsigned char c = (unsigned char)in[i];
      if (c >= 32 && c <= 126 && c != '<' && c != '>' && c != '"' &&
          c != '\'' && c != '\\' && c != '&' && c != '?') out[j++] = (char)c;
    }
  }
  out[j] = '\0';
}

void WebManager::setupRoutes() {
  // Portal público del CTF
  server.on("/", HTTP_GET, [this]() {
    server.send_P(200, "text/html", paginaCTF);
  });

  // Cuenta una visita real (la abre el JS de la página, no los redirects del portal cautivo)
  server.on("/visit", HTTP_POST, [this]() {
    ctfManager->registrarConexion();
    server.send(200, "text/plain", "OK");
  });

  // Panel de administración con Basic Auth
  server.on("/admin", HTTP_GET, [this]() {
    if (!requireAuth()) return;
    server.send_P(200, "text/html", paginaAdminHTML);
  });

  server.on("/resetcontador", HTTP_POST, [this]() {
    if (!requireAuth()) return;
    ctfManager->resetConexiones();
    server.send(200, "text/plain", "OK");
  });

  server.on("/resetranking", HTTP_POST, [this]() {
    if (!requireAuth()) return;
    ctfManager->limpiarRanking();
    server.send(200, "text/plain", "OK");
  });

  server.on("/savetextos", HTTP_POST, [this]() {
    if (!requireAuth()) return;
    const String& body = server.arg("plain");
    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, body.c_str(), body.length());
    if (error) {
      server.send(400, "application/json", "{\"status\":\"error\"}");
      return;
    }
    const char* p  = doc["premio"].as<const char*>();
    const char* pi = doc["premioInicio"].as<const char*>();
    ctfManager->setPremios(p != nullptr ? p : "", pi != nullptr ? pi : "");
    server.send(200, "application/json", "{\"status\":\"ok\"}");
  });

  server.on("/changepassword", HTTP_POST, [this]() {
    if (!requireAuth()) return;
    const String& body = server.arg("plain");
    StaticJsonDocument<256> doc;
    DeserializationError error = deserializeJson(doc, body.c_str(), body.length());
    if (error) {
      server.send(400, "application/json", "{\"status\":\"error\"}");
      return;
    }
    const char* p = doc["password"].as<const char*>();
    const char* c = doc["confirmar"].as<const char*>();
    if (p == nullptr || c == nullptr || strcmp(p, c) != 0) {
      server.send(400, "application/json", "{\"status\":\"error\",\"msg\":\"no coinciden\"}");
      return;
    }
    if (!ctfManager->setPassword(p)) {
      server.send(400, "application/json", "{\"status\":\"error\",\"msg\":\"vacia\"}");
      return;
    }
    server.send(200, "application/json", "{\"status\":\"ok\"}");
  });

  server.on("/savewifi", HTTP_POST, [this]() {
    if (!requireAuth()) return;
    const String& body = server.arg("plain");
    StaticJsonDocument<128> doc;
    DeserializationError error = deserializeJson(doc, body.c_str(), body.length());
    if (error || !doc.containsKey("power")) {
      server.send(400, "application/json", "{\"status\":\"error\"}");
      return;
    }
    uint8_t indice = doc["power"].as<uint8_t>();
    if (indice >= CTF_WIFI_STOPS) indice = CTF_WIFI_STOPS - 1;
    ctfManager->setWifiPower(indice);
    WiFi.setOutputPower(ctfManager->getWifiPowerDbm());  // se aplica en caliente
    server.send(200, "application/json", "{\"status\":\"ok\"}");
  });

  // Endpoints de detección de portal cautivo
  static const char* rutasPortal[] = {
    "/generate_204", "/gen_204", "/hotspot-detect.html",
    "/library/test/success.html", "/success.html", "/connecttest.txt",
    "/ncsi.txt", "/redirect", "/canonical.html", "/fwlink"
  };
  for (const char* ruta : rutasPortal) {
    server.on(ruta, HTTP_ANY, [this]() { redirectToPortal(); });
  }

  // Público: es parte del reto 2
  server.on("/getdata", HTTP_GET, [this]() {
    server.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate");
    StaticJsonDocument<2048> doc;
    doc["activo"]     = (int)displayManager->getSelectedGroup();
    doc["intensidad"] = (int)displayManager->getIntensidad();
    doc["velocidad"]  = (int)displayManager->getVelocidad();
    doc["pausa"]      = (int)displayManager->getPausa();
    doc["invertido"]  = (int)displayManager->getInvertido();
    doc["direccion"]  = (int)displayManager->getDireccion();
    doc["entrada"]    = (int)displayManager->getEfectoEntrada();
    doc["salida"]     = (int)displayManager->getEfectoSalida();
    doc["ssid"]         = displayManager->getSSID();
    doc["pista"]        = CtfManager::PISTA2;
    doc["premio"]       = ctfManager->getPremio();
    doc["premioInicio"] = ctfManager->getPremioInicio();
    doc["wifiPower"]    = (int)ctfManager->getWifiPower();

    JsonArray arr = doc.createNestedArray("grupos");
    for (int g = 0; g < MAX_GRUPOS; g++) {
      JsonArray subArr = arr.createNestedArray();
      for (int f = 0; f < MAX_FRASES; f++) {
        subArr.add(displayManager->getPhrase(g, f));
      }
    }
    static char jsonStr[2048];
    size_t len = serializeJson(doc, jsonStr, sizeof(jsonStr));
    server.send(200, "application/json", jsonStr, len);
  });

  // Modificar el cartel requiere admin
  server.on("/select", HTTP_GET, [this]() {
    if (!requireAuth()) return;
    if (server.hasArg("g")) displayManager->setSelectedGroup(server.arg("g").toInt());
    server.send(200, "text/plain", "OK");
  });

  server.on("/save", HTTP_POST, [this]() {
    if (!requireAuth()) return;
    const String& body = server.arg("plain");
    StaticJsonDocument<2048> doc;
    DeserializationError error = deserializeJson(doc, body.c_str(), body.length());
    if (!error) {
      if (doc["grupos"].is<JsonArray>()) {
        JsonArray arr = doc["grupos"];
        for (int g = 0; g < MAX_GRUPOS; g++) {
          for (int f = 0; f < MAX_FRASES; f++) {
            const char* texto = arr[g][f].as<const char*>();
            displayManager->setPhrase(g, f, texto ? texto : "");
          }
        }
      }
      if (doc.containsKey("intensidad"))   displayManager->setIntensidad(doc["intensidad"].as<uint8_t>());
      if (doc.containsKey("velocidad"))    displayManager->setVelocidad(doc["velocidad"].as<uint16_t>());
      if (doc.containsKey("pausa"))        displayManager->setPausa(doc["pausa"].as<uint16_t>());
      if (doc.containsKey("invertido"))    displayManager->setInvertido((uint8_t)doc["invertido"].as<int>());
      if (doc.containsKey("direccion"))    displayManager->setDireccion((uint8_t)doc["direccion"].as<int>());
      if (doc.containsKey("entrada"))      displayManager->setEfectoEntrada((uint8_t)doc["entrada"].as<int>());
      if (doc.containsKey("salida"))       displayManager->setEfectoSalida((uint8_t)doc["salida"].as<int>());
      if (doc.containsKey("ssid")) {
        const char* nuevoSSID = doc["ssid"].as<const char*>();
        if (nuevoSSID != nullptr && nuevoSSID[0] != '\0') displayManager->setSSID(nuevoSSID);
      }
      displayManager->saveToEEPROM();
      displayManager->applyConfig();
      server.send(200, "application/json", "{\"status\":\"ok\"}");
      return;
    }
    server.send(400, "application/json", "{\"status\":\"error\"}");
  });

  server.on("/reboot", HTTP_POST, [this]() {
    if (!requireAuth()) return;
    server.send(200, "text/plain", "OK");
    delay(100);
    ESP.restart();
  });

  // Reto 1: código fuente en texto plano (Ctrl+U no existe en muchos celulares)
  server.on("/source", HTTP_GET, [this]() {
    server.sendHeader("Cache-Control", "no-store");
    server.send_P(200, "text/plain", paginaCTF);
  });

  // Retos 3 y 4
  server.on("/robots.txt", HTTP_GET, [this]() {
    server.send(200, "text/plain", "User-agent: *\nDisallow: /legacy\n");
  });

  server.on("/legacy", HTTP_GET, [this]() {
    static char resp[256];
    snprintf(resp, sizeof(resp),
             "<!DOCTYPE html><html><head><meta charset='utf-8'><title>legacy</title></head>"
             "<body><h1>Ruta legacy</h1><p>Flag 3: <code>%s</code></p>"
             "<p>Ya sabés dónde mirar.</p></body></html>", CtfManager::FLAG3);
    server.send(200, "text/html", resp);
  });

  server.on("/firmware.txt", HTTP_GET, [this]() {
    server.send(200, "text/plain", CtfManager::FIRMWARE);
  });

  // Marcador y check de flags
  server.on("/score", HTTP_GET, [this]() {
    server.sendHeader("Cache-Control", "no-store");
    static char scoreBuf[2048];
    ctfManager->construirScore(scoreBuf, sizeof(scoreBuf));
    server.send(200, "application/json", scoreBuf);
  });

  server.on("/check", HTTP_POST, [this]() {
    const String& body = server.arg("plain");
    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, body.c_str(), body.length());
    if (error) {
      server.send(400, "application/json", "{\"status\":\"error\"}");
      return;
    }

    const char* flag = doc["flag"].as<const char*>();
    if (flag == nullptr) flag = "";
    int idx = ctfManager->validarFlag(flag);
    if (idx < 0) {
      server.send(200, "application/json", "{\"status\":\"wrong\"}");
      return;
    }

    char nick[16];
    const char* nickIn = doc["nick"].as<const char*>();
    sanitizarNick(nickIn != nullptr ? nickIn : "", nick, sizeof(nick));
    uint8_t prev = (nick[0] != '\0') ? ctfManager->flagsDe(nick) : 0;
    uint8_t n = 0;
    for (int b = 0; b < 4; b++) if (prev & (1 << b)) n++;

    static char resp[768];
    if (n == 4 && (prev & (1 << idx))) {
      snprintf(resp, sizeof(resp),
               "{\"status\":\"complete\",\"n\":4,\"master\":\"%s\",\"token\":\"%lu\",\"premio\":\"%s\"}",
               CtfManager::FLAG_MASTER, (unsigned long)ctfManager->tokenPara(nick), ctfManager->getPremio());
      server.send(200, "application/json", resp);
      return;
    }
    if (nick[0] == '\0') {
      server.send(200, "application/json", "{\"status\":\"need_nick\"}");
      return;
    }
    if (prev & (1 << idx)) {
      if (n == 1) {
        snprintf(resp, sizeof(resp),
                 "{\"status\":\"dup\",\"n\":1,\"premioInicio\":\"%s\",\"tokenInicio\":\"%lu\"}",
                 ctfManager->getPremioInicio(), (unsigned long)ctfManager->tokenInicioPara(nick));
      } else {
        snprintf(resp, sizeof(resp), "{\"status\":\"dup\",\"n\":%u}", n);
      }
      server.send(200, "application/json", resp);
      return;
    }
    if (!ctfManager->guardarFlag(nick, idx)) {
      server.send(200, "application/json", "{\"status\":\"full\"}");
      return;
    }

    uint8_t actual = ctfManager->flagsDe(nick);
    uint8_t cnt = 0;
    for (int b = 0; b < 4; b++) if (actual & (1 << b)) cnt++;
    if (cnt == 4) {
      snprintf(resp, sizeof(resp),
               "{\"status\":\"new\",\"n\":4,\"master\":\"%s\",\"token\":\"%lu\",\"premio\":\"%s\"}",
               CtfManager::FLAG_MASTER, (unsigned long)ctfManager->tokenPara(nick), ctfManager->getPremio());
    } else if (cnt == 1) {
      snprintf(resp, sizeof(resp),
               "{\"status\":\"ok\",\"n\":1,\"premioInicio\":\"%s\",\"tokenInicio\":\"%lu\"}",
               ctfManager->getPremioInicio(), (unsigned long)ctfManager->tokenInicioPara(nick));
    } else {
      snprintf(resp, sizeof(resp), "{\"status\":\"ok\",\"n\":%u}", cnt);
    }
    server.send(200, "application/json", resp);
  });

  // Premio: mensaje en la matriz, validado con el token del ganador
  server.on("/win", HTTP_POST, [this]() {
    char nick[16];
    sanitizarNick(server.arg("nick").c_str(), nick, sizeof(nick));
    if (nick[0] == '\0') {
      server.send(400, "text/plain", "Falta nick");
      return;
    }
    char tokenStr[12], tokenInicioStr[10];
    snprintf(tokenStr, sizeof(tokenStr), "%lu", (unsigned long)ctfManager->tokenPara(nick));
    snprintf(tokenInicioStr, sizeof(tokenInicioStr), "%lu", (unsigned long)ctfManager->tokenInicioPara(nick));
    if (server.arg("token") != tokenStr && server.arg("token") != tokenInicioStr) {
      server.send(403, "text/plain", "Token inválido");
      return;
    }
    char msg[MAX_MSG_LEN + 1];
    sanitizarMsg(server.arg("msg").c_str(), msg, sizeof(msg));
    displayManager->showMessage(msg, 15000);
    server.send(200, "text/plain", "OK");
  });

  server.onNotFound([this]() { redirectToPortal(); });
}
