# NEXO ARCADE

**Modelo:** Modelo A — Laberinto arcade: un jugador, duelo y serpiente  
**Asignatura:** Lenguaje de Programación II (C++) — Sección A (Lapso 2026-II)  
**Institución:** Instituto Universitario Politécnico «Santiago Mariño»  

## Integrantes
* **Integrante 1:** Camila Valentina Villarroel Santana — Usuario de GitHub: `[camilavalentina419]`
* **Integrante 2:** Brianna Andreina Robles Ceballos — Usuario de GitHub: `@[andreinarr728@gmail.com]`

---

## Descripción del proyecto

**NEXO ARCADE** es un videojuego de consola desarrollado en C++ estructurado para entorno Windows ($80 \times 25$ caracteres) que integra tres modalidades clásicas desde un mismo menú principal con registro de récords de sesión.

* **Modo 1 — Un jugador (Laberinto de 10 niveles):** El jugador controla al personaje `A` a través de 10 niveles con dificultad progresiva, enfrentándose a paredes fijas (`#`), pasillos estrechos, puertas temporizadas (`=`) desde el nivel 6 y obstáculos móviles (`X`) que rebotan horizontal o verticalmente cada vez más rápido. Se gana al llegar a la meta `M` en los 10 niveles; se pierde una vida al tocar un obstáculo móvil (volviendo al inicio del nivel) y la partida termina al agotar las 3 vidas o el límite de 60 segundos en el nivel 10.
* **Modo 2 — Dos jugadores (Duelo):** Dos jugadores compiten simultáneamente en el mismo teclado eligiendo entre dos mapas distintos (*Mapa 1: Arena* y *Mapa 2: Cruce*). Gana quien llegue primero a la meta `M`, quien sobreviva si el rival choca contra una pared `#`, o quien tome el boost `+` (cambia a color rojo por 10 segundos) y toque al oponente mientras dura el efecto.
* **Modo 3 — Snake (3 niveles):** La serpiente avanza de forma continua sin poder girar 180° sobre sí misma. Al comer frutas (`*`) generadas al azar en espacios libres, crece una casilla y suma puntos (10, 20 o 30 pts según el nivel). Al comer 10 frutas avanza de nivel, reiniciando su largo inicial y aumentando velocidad y obstáculos `#`. Se gana al superar los 3 niveles y se pierde al chocar con bordes, obstáculos o el propio cuerpo.

---

## Controles

| Modo / Acción | Jugador 1 | Jugador 2 |
| :--- | :--- | :--- |
| **Mover arriba** | `W` / `w` o Flecha Arriba | Flecha Arriba |
| **Mover abajo** | `S` / `s` o Flecha Abajo | Flecha Abajo |
| **Mover izquierda** | `A` / `a` o Flecha Izquierda | Flecha Izquierda |
| **Mover derecha** | `D` / `d` o Flecha Derecha | Flecha Derecha |
| **Volver al menú** | `ESC` | `ESC` |
| **Opciones de menú** | Números (`1`–`5` o `1`–`2`) + `Enter` | — |

---

## Cómo compilar y ejecutar

1. Clonar o descargar el repositorio `LPII-2026-II` y abrir la carpeta `II Proyecto - Minijuego`.
2. Abrir `minijuego.cpp` en **Dev-C++** (u otro IDE con `g++` para Windows) en una consola de **$80 \times 25$ caracteres**.
3. Presionar **F11** (*Compilar y ejecutar*) o compilar desde consola con:

```bash
g++ minijuego.cpp -o minijuego.exe
```

4. Ejecutar `minijuego.exe`.

---

## Video Pitch

* **Enlace en YouTube:** [https://youtu.be/4vxqgC7lXfA?si=zd13ASi-v_dUb7KH ]

---


## Tabla de pruebas

| N.º | Modo | Acción o entrada | Resultado esperado | Resultado obtenido | ¿Pasó? |
| --- | --- | --- | --- | --- | --- |
| 1 | Menú principal | Escribir la letra `a` | Muestra error y vuelve a pedir opción | Muestra error en rojo y pide opción | Sí |
| 2 | Menú principal | Escribir `9` (fuera de rango) | Muestra error de rango y pide de nuevo | Muestra mensaje de rango y pide número | Sí |
| 3 | General | Pulsar `ESC` en partida | Sale de la partida y vuelve al menú | Regresa al menú sin cerrar el juego | Sí |
| 4 | Un jugador | Mover `A` contra pared `#` | No atraviesa la pared | Bloquea el movimiento frente a `#` | Sí |
| 5 | Un jugador | Tocar obstáculo `X` | Resta 1 vida y vuelve al inicio | Descuenta 1 vida y reinicia posición | Sí |
| 6 | Un jugador | Cruzar puerta `=` cerrada | Bloquea el paso hasta abrirse | Impide pasar mientras muestra `=` | Sí |
| 7 | Un jugador | Perder 3 vidas o tiempo en Nv 10 | Muestra Fin del juego y espera tecla | Muestra nivel alcanzado y vuelve al menú | Sí |
| 8 | Duelo | J1 choca contra pared `#` | Gana J2 por choque del rival | Declara ganador a J2 por choque | Sí |
| 9 | Duelo | J1 toma `+` y pasan 10 s | Cambia a rojo y vuelve a verde | Cambia a rojo 10 s y regresa a verde | Sí |
| 10 | Duelo | J2 con boost toca a J1 | Gana J2 por eliminación con boost | Finaliza y declara ganador a J2 | Sí |
| 11 | Snake | Pulsar dirección opuesta (180°) | Ignora el giro inverso | Mantiene dirección sin chocar | Sí |
| 12 | Snake | Comer 10 frutas en nivel 1 | Sube a nivel 2 y reinicia largo | Pasa a nivel 2 con más velocidad | Sí |
| 13 | Snake | Chocar cabeza con borde o cuerpo | Termina partida y muestra puntaje | Muestra Fin del juego y puntaje final | Sí |

---

## Ideas para escalar el juego

1. **Guardar récords con archivos (`fstream`):** Almacenar en un archivo externo los mejores puntajes y niveles alcanzados para conservarlos al cerrar el programa.
2. **Mapas con matrices bidimensionales (`char mapa[ALTO][ANCHO]`):** Representar escenarios completos en arreglos 2D para facilitar el diseño de nuevos niveles y colisiones.
3. **Estructuras (`struct`) para entidades:** Agrupar coordenadas, velocidad, color y estado de jugadores y obstáculos para simplificar las funciones.
4. **Nuevos objetos y modo para 3 jugadores:** Añadir escudo o congelamiento en Duelo y ampliar la partida a tres jugadores simultáneos.
5. **Efectos de sonido con `Beep()`:** Incorporar sonidos cortos al comer frutas, activar el boost o perder vidas.
