      /*
  Juego: NEXO ARCADE
 * Modelo: Modelo A - Laberinto arcade: un jugador, duelo y serpiente
 * Integrantes: [santana villarroel valentina camila] y [ceballos robles andreina brianna ]
 * Asignatura: Lenguaje de Programacion II (C++) - Seccion A
 */

#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <windows.h>
#include <conio.h>

using namespace std;

// Constantes globales permitidas
const int ANCHO_TABLERO = 52;
const int ALTO_TABLERO = 18;
const int OFFSET_Y = 2;
const int MAX_SNAKE = 120;
const int MAX_OBST = 8;
const int FRUTAS_POR_NIVEL = 10;
const int DURACION_BOOST = 10;
const int LIMITE_TIEMPO_N10 = 60;

// Ubica el cursor en la consola en la columna x y fila y.
// Recibe: coordenadas enteras x e y.
// Retorna: nada.
void gotoxy(int x, int y) {
    COORD posicion;
    posicion.X = x;
    posicion.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), posicion);
}

// Cambia el color del texto en consola usando SetConsoleTextAttribute.
// Recibe: codigo entero de color c.
// Retorna: nada.
void color(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

// Limpia cualquier tecla pendiente en el buffer usando kbhit y getch.
// Recibe: nada.
// Retorna: nada.
void limpiarTeclado() {
    while (kbhit()) {
        getch();
    }
}

// Lee y valida una opcion entera en un rango sin ciclos infinitos.
// Recibe: limites enteros minVal y maxVal.
// Retorna: opcion valida elegida.
int leerOpcionMenu(int minVal, int maxVal) {
    int opcion = 0;
    bool valida = false;

    do {
        gotoxy(20, 17);
        color(15);
        cout << "Elija una opcion (" << minVal << "-" << maxVal << "): ";
        color(14);
        cout << "    ";
        gotoxy(46, 17);

        try {
            if (!(cin >> opcion)) {
                cin.clear();
                cin.ignore(1000, '\n');
                throw 1;
            }
            cin.ignore(1000, '\n');

            if (opcion < minVal || opcion > maxVal) {
                throw 2;
            }
            valida = true;
        } catch (int err) {
            gotoxy(16, 19);
            color(12);
            if (err == 1) {
                cout << "Entrada invalida: escriba un numero entero.          ";
            } else {
                cout << "Opcion invalida: elija entre " << minVal << " y " << maxVal << ".             ";
            }
            color(7);
            valida = false;
        }
    } while (!valida);

    return opcion;
}

// Dibuja el menu principal y el record de la sesion.
// Recibe: recordLaberinto, recordSnake y recordDuelo.
// Retorna: nada.
void dibujarMenuPrincipal(int recordLaberinto, int recordSnake, int recordDuelo) {
    system("cls");
    color(11);
    for (int x = 8; x <= 71; x++) {
        gotoxy(x, 2);
        cout << "-";
        gotoxy(x, 21);
        cout << "-";
    }
    for (int y = 3; y <= 20; y++) {
        gotoxy(8, y);
        cout << "|";
        gotoxy(71, y);
        cout << "|";
    }

    color(14);
    gotoxy(29, 4);
    cout << "N E X O   A R C A D E";
    color(7);
    gotoxy(23, 5);
    cout << "Laberinto, Duelo y Snake en Consola";

    color(15);
    gotoxy(24, 8);
    cout << "1. Un jugador - 10 niveles";
    gotoxy(24, 9);
    cout << "2. Dos jugadores - Duelo (2 mapas)";
    gotoxy(24, 10);
    cout << "3. Snake - 3 niveles";
    gotoxy(24, 11);
    cout << "4. Instrucciones y controles";
    gotoxy(24, 12);
    cout << "5. Salir";

    color(10);
    gotoxy(11, 22);
    cout << "Record sesion -> Laberinto Nv: " << recordLaberinto
         << "/10 | Snake Pts: " << recordSnake
         << " | Duelos: " << recordDuelo;
    color(7);
}

// Muestra las instrucciones y controles de los tres modos centrados.
// Recibe: nada.
// Retorna: nada.
void mostrarInstrucciones() {
    system("cls");
    color(14);
    gotoxy(17, 3);
    cout << "=== INSTRUCCIONES Y CONTROLES - NEXO ARCADE ===";
    color(7);

    gotoxy(10, 6);
    cout << "- Un jugador (10 niveles): llega a 'M' con 3 vidas. Evita 'X' y";
    gotoxy(12, 7);
    cout << "  revisa las puertas '='. Nivel 10 tiene limite de 60 s.";

    gotoxy(10, 9);
    cout << "- Duelo (2 jugadores): J1 usa WASD y J2 usa flechas. Gana quien";
    gotoxy(12, 10);
    cout << "  llegue a 'M' o sobreviva si el rival choca. Boost '+' = 10 s.";

    gotoxy(10, 12);
    cout << "- Snake (3 niveles): come frutas '*' (10 por nivel) sin chocar";
    gotoxy(12, 13);
    cout << "  con bordes, '#' ni tu cuerpo. Sin giro 180 grados directo.";

    gotoxy(10, 15);
    cout << "- Pulsa ESC en cualquier partida para volver al menu.";

    color(11);
    gotoxy(17, 18);
    cout << "Presiona cualquier tecla para regresar al menu...";
    color(7);
    limpiarTeclado();
    getch();
}

// Indica si una casilla es pared fija en el nivel indicado del laberinto.
// Recibe: coordenadas x, y y el nivel (1..10).
// Retorna: true si hay pared fija, false si esta libre.
bool esParedLaberinto(int x, int y, int nivel) {
    if (x <= 0 || x >= ANCHO_TABLERO - 1 || y <= 0 || y >= ALTO_TABLERO - 1) {
        return true;
    }

    if ((x == 2 && y == 2) || (x == ANCHO_TABLERO - 3 && y == ALTO_TABLERO - 2)) {
        return false;
    }

    if (nivel >= 1) {
        if (y == 4 && x >= 6 && x <= 18) return true;
        if (y == 12 && x >= 24 && x <= 42) return true;
    }
    if (nivel >= 2) {
        if (x == 16 && y >= 5 && y <= 11) return true;
        if (y == 8 && x >= 26 && x <= 38) return true;
    }
    if (nivel >= 4) {
        if (x == 34 && y >= 2 && y <= 7) return true;
        if (y == 14 && x >= 8 && x <= 20) return true;
        if (x == 10 && y >= 10 && y <= 14) return true;
    }
    if (nivel >= 6) {
        if (y == 6 && x >= 18 && x <= 31) return true;
        if (x == 42 && y >= 4 && y <= 13) return true;
        if (y == 10 && x >= 12 && x <= 23) return true;
    }
    if (nivel >= 8) {
        if (x == 22 && y >= 1 && y <= 5) return true;
        if (y == 15 && x >= 25 && x <= 44) return true;
        if (x == 38 && y >= 9 && y <= 13) return true;
    }
    if (nivel >= 10) {
        if (y == 3 && x >= 28 && x <= 46) return true;
        if (x == 6 && y >= 6 && y <= 15) return true;
    }

    return false;
}

// Indica si una puerta '=' esta cerrada segun el tiempo transcurrido.
// Recibe: coordenadas x, y, nivel y segundos transcurridos.
// Retorna: true si la puerta esta cerrada, false si esta abierta o no aplica.
bool puertaCerrada(int x, int y, int nivel, int transcurrido) {
    if (nivel < 6) {
        return false;
    }
    bool cerrada = ((transcurrido / 3) % 2 == 0);
    if (!cerrada) {
        return false;
    }
    if (nivel >= 6 && x == 45 && y >= 14 && y <= 16) {
        return true;
    }
    if (nivel == 10 && x == 25 && y >= 12 && y <= 14) {
        return true;
    }
    return false;
}

// Dibuja el HUD y el mapa estatico del nivel actual del laberinto.
// Recibe: nivel, vidas, tiempoMostrado, metaX y metaY.
// Retorna: nada.
void dibujarNivelLaberinto(int nivel, int vidas, int tiempoMostrado, int metaX, int metaY) {
    system("cls");
    color(11);
    gotoxy(1, 0);
    cout << "NIVEL " << nivel << "/10";
    color(10);
    gotoxy(15, 0);
    cout << "VIDAS: " << vidas;
    color(14);
    gotoxy(28, 0);
    if (nivel == 10) {
        int restante = LIMITE_TIEMPO_N10 - tiempoMostrado;
        if (restante < 0) restante = 0;
        cout << "TIEMPO REST: " << setw(2) << restante << " s";
    } else {
        cout << "TIEMPO: " << setw(3) << tiempoMostrado << " s";
    }
    color(7);
    gotoxy(56, 0);
    cout << "[ESC] Menu";

    for (int y = 0; y < ALTO_TABLERO; y++) {
        for (int x = 0; x < ANCHO_TABLERO; x++) {
            gotoxy(x + 1, y + OFFSET_Y);
            if (esParedLaberinto(x, y, nivel)) {
                color(9);
                cout << "#";
            } else {
                cout << " ";
            }
        }
    }

    color(14);
    gotoxy(metaX + 1, metaY + OFFSET_Y);
    cout << "M";
    color(7);

    gotoxy(1, ALTO_TABLERO + OFFSET_Y + 1);
    cout << "WASD o flechas para moverte | X = obstaculo | = = puerta | M = meta";
}

// Configura en arreglos unidimensionales los obstaculos moviles de cada nivel.
// Recibe: nivel y arreglos ox, oy, omin, omax, odir y ohor.
// Retorna: cantidad de obstaculos moviles activos en el nivel.
int configurarObstaculosLaberinto(int nivel, int ox[], int oy[], int omin[], int omax[], int odir[], int ohor[]) {
    int cantidad = 0;
    if (nivel == 1) {
        cantidad = 0;
    } else if (nivel <= 3) {
        cantidad = (nivel == 2) ? 1 : 2;
        ox[0] = 12; oy[0] = 6; omin[0] = 8; omax[0] = 15; odir[0] = 1; ohor[0] = 1;
        if (cantidad == 2) {
            ox[1] = 30; oy[1] = 10; omin[1] = 20; omax[1] = 40; odir[1] = -1; ohor[1] = 1;
        }
    } else if (nivel <= 5) {
        cantidad = 3;
        ox[0] = 12; oy[0] = 6; omin[0] = 8; omax[0] = 15; odir[0] = 1; ohor[0] = 1;
        ox[1] = 28; oy[1] = 6; omin[1] = 5; omax[1] = 7; odir[1] = 1; ohor[1] = 0;
        ox[2] = 32; oy[2] = 10; omin[2] = 26; omax[2] = 40; odir[2] = -1; ohor[2] = 1;
    } else if (nivel <= 7) {
        cantidad = 4;
        ox[0] = 10; oy[0] = 3; omin[0] = 7; omax[0] = 20; odir[0] = 1; ohor[0] = 1;
        ox[1] = 25; oy[1] = 8; omin[1] = 7; omax[1] = 11; odir[1] = 1; ohor[1] = 0;
        ox[2] = 15; oy[2] = 13; omin[2] = 11; omax[2] = 22; odir[2] = -1; ohor[2] = 1;
        ox[3] = 36; oy[3] = 11; omin[3] = 9; omax[3] = 14; odir[3] = -1; ohor[3] = 0;
    } else if (nivel <= 9) {
        cantidad = 5;
        ox[0] = 10; oy[0] = 3; omin[0] = 7; omax[0] = 20; odir[0] = 1; ohor[0] = 1;
        ox[1] = 28; oy[1] = 5; omin[1] = 24; omax[1] = 33; odir[1] = -1; ohor[1] = 1;
        ox[2] = 14; oy[2] = 8; omin[2] = 7; omax[2] = 9; odir[2] = 1; ohor[2] = 0;
        ox[3] = 32; oy[3] = 11; omin[3] = 26; omax[3] = 36; odir[3] = 1; ohor[3] = 1;
        ox[4] = 44; oy[4] = 7; omin[4] = 5; omax[4] = 13; odir[4] = -1; ohor[4] = 0;
    } else {
        cantidad = 6;
        ox[0] = 10; oy[0] = 2; omin[0] = 8; omax[0] = 21; odir[0] = 1; ohor[0] = 1;
        ox[1] = 32; oy[1] = 5; omin[1] = 24; omax[1] = 40; odir[1] = -1; ohor[1] = 1;
        ox[2] = 14; oy[2] = 8; omin[2] = 7; omax[2] = 9; odir[2] = 1; ohor[2] = 0;
        ox[3] = 20; oy[3] = 11; omin[3] = 12; omax[3] = 23; odir[3] = 1; ohor[3] = 1;
        ox[4] = 31; oy[4] = 10; omin[4] = 7; omax[4] = 11; odir[4] = -1; ohor[4] = 0;
        ox[5] = 35; oy[5] = 16; omin[5] = 26; omax[5] = 43; odir[5] = 1; ohor[5] = 1;
    }
    return cantidad;
}

// Calcula el intervalo en milisegundos para mover obstaculos segun el nivel.
// Recibe: nivel (1..10).
// Retorna: milisegundos entre pasos de obstaculo.
int velocidadObstaculosNivel(int nivel) {
    if (nivel <= 3) return 300;
    if (nivel <= 5) return 200;
    if (nivel <= 7) return 150;
    if (nivel <= 9) return 100;
    return 70;
}

// Avanza y hace rebotar los obstaculos moviles en su recorrido.
// Recibe: cantidad, nivel y arreglos ox, oy, omin, omax, odir y ohor.
// Retorna: nada.
void moverObstaculosLaberinto(int cantidad, int nivel, int ox[], int oy[], int omin[], int omax[], int odir[], int ohor[]) {
    for (int i = 0; i < cantidad; i++) {
        gotoxy(ox[i] + 1, oy[i] + OFFSET_Y);
        color(7);
        cout << " ";

        if (ohor[i] == 1) {
            int sigX = ox[i] + odir[i];
            if (sigX < omin[i] || sigX > omax[i] || esParedLaberinto(sigX, oy[i], nivel)) {
                odir[i] *= -1;
                sigX = ox[i] + odir[i];
            }
            if (sigX >= omin[i] && sigX <= omax[i] && !esParedLaberinto(sigX, oy[i], nivel)) {
                ox[i] = sigX;
            }
        } else {
            int sigY = oy[i] + odir[i];
            if (sigY < omin[i] || sigY > omax[i] || esParedLaberinto(ox[i], sigY, nivel)) {
                odir[i] *= -1;
                sigY = oy[i] + odir[i];
            }
            if (sigY >= omin[i] && sigY <= omax[i] && !esParedLaberinto(ox[i], sigY, nivel)) {
                oy[i] = sigY;
            }
        }

        gotoxy(ox[i] + 1, oy[i] + OFFSET_Y);
        color(12);
        cout << "X";
        color(7);
    }
}

// Ejecuta el bucle de un nivel del modo Un jugador.
// Recibe: nivel actual y referencia a vidas restantes.
// Retorna: true si se supera el nivel, false si se pierde o se pulsa ESC.
bool jugarNivelLaberinto(int nivel, int &vidas) {
    int inicioX = 2;
    int inicioY = 2;
    int px = inicioX;
    int py = inicioY;
    int metaX = ANCHO_TABLERO - 3;
    int metaY = ALTO_TABLERO - 2;

    int ox[MAX_OBST], oy[MAX_OBST], omin[MAX_OBST], omax[MAX_OBST], odir[MAX_OBST], ohor[MAX_OBST];
    int cantObst = configurarObstaculosLaberinto(nivel, ox, oy, omin, omax, odir, ohor);
    int pasoObst = velocidadObstaculosNivel(nivel);
    int cicloSleep = 50;
    int acumuladorObst = 0;

    time_t inicioTiempo = time(0);
    int ultimoSegDibujado = -1;

    dibujarNivelLaberinto(nivel, vidas, 0, metaX, metaY);

    gotoxy(px + 1, py + OFFSET_Y);
    color(10);
    cout << "A";
    color(7);

    limpiarTeclado();

    while (true) {
        int transcurrido = (int)(time(0) - inicioTiempo);
        if (transcurrido != ultimoSegDibujado) {
            ultimoSegDibujado = transcurrido;
            color(14);
            gotoxy(28, 0);
            if (nivel == 10) {
                int restante = LIMITE_TIEMPO_N10 - transcurrido;
                if (restante < 0) restante = 0;
                cout << "TIEMPO REST: " << setw(2) << restante << " s";
            } else {
                cout << "TIEMPO: " << setw(3) << transcurrido << " s";
            }
            color(7);
        }

        if (nivel == 10 && transcurrido >= LIMITE_TIEMPO_N10) {
            vidas = 0;
            return false;
        }

        int dx = 0;
        int dy = 0;
        bool salirEsc = false;

        if (kbhit()) {
            int tecla = getch();
            if (tecla == 27) {
                salirEsc = true;
            } else {
                if (tecla == 224 || tecla == 0) {
                    tecla = getch();
                }
                if (tecla == 'w' || tecla == 'W' || tecla == 72) {
                    dy = -1;
                } else if (tecla == 's' || tecla == 'S' || tecla == 80) {
                    dy = 1;
                } else if (tecla == 'a' || tecla == 'A' || tecla == 75) {
                    dx = -1;
                } else if (tecla == 'd' || tecla == 'D' || tecla == 77) {
                    dx = 1;
                }
            }
        }

        if (salirEsc) {
            vidas = -1;
            return false;
        }

        if (dx != 0 || dy != 0) {
            int nx = px + dx;
            int ny = py + dy;
            if (!esParedLaberinto(nx, ny, nivel) && !puertaCerrada(nx, ny, nivel, transcurrido)) {
                gotoxy(px + 1, py + OFFSET_Y);
                cout << " ";
                px = nx;
                py = ny;
            }
        }

        acumuladorObst += cicloSleep;
        if (cantObst > 0 && acumuladorObst >= pasoObst) {
            acumuladorObst = 0;
            moverObstaculosLaberinto(cantObst, nivel, ox, oy, omin, omax, odir, ohor);
        }

        if (nivel >= 6) {
            color(14);
            gotoxy(45 + 1, 14 + OFFSET_Y); cout << (puertaCerrada(45, 14, nivel, transcurrido) ? "=" : " ");
            gotoxy(45 + 1, 15 + OFFSET_Y); cout << (puertaCerrada(45, 15, nivel, transcurrido) ? "=" : " ");
            gotoxy(45 + 1, 16 + OFFSET_Y); cout << (puertaCerrada(45, 16, nivel, transcurrido) ? "=" : " ");
            if (nivel == 10) {
                gotoxy(25 + 1, 12 + OFFSET_Y); cout << (puertaCerrada(25, 12, nivel, transcurrido) ? "=" : " ");
                gotoxy(25 + 1, 13 + OFFSET_Y); cout << (puertaCerrada(25, 13, nivel, transcurrido) ? "=" : " ");
                gotoxy(25 + 1, 14 + OFFSET_Y); cout << (puertaCerrada(25, 14, nivel, transcurrido) ? "=" : " ");
            }
            color(7);
        }

        bool chocoObst = false;
        for (int i = 0; i < cantObst; i++) {
            if (px == ox[i] && py == oy[i]) {
                chocoObst = true;
            }
        }

        if (chocoObst) {
            vidas--;
            color(10);
            gotoxy(15, 0);
            cout << "VIDAS: " << vidas << " ";
            color(7);
            if (vidas <= 0) {
                return false;
            }
            gotoxy(px + 1, py + OFFSET_Y);
            cout << " ";
            px = inicioX;
            py = inicioY;
            Sleep(250);
        }

        if (px == metaX && py == metaY) {
            return true;
        }

        gotoxy(px + 1, py + OFFSET_Y);
        color(10);
        cout << "A";
        color(7);

        Sleep(cicloSleep);
    }
}

// Indica si una casilla es pared en uno de los 2 mapas del modo Duelo.
// Recibe: coordenadas x, y y numero de mapa (1 o 2).
// Retorna: true si hay pared, false si esta libre.
bool esParedDuelo(int x, int y, int mapa) {
    if (x <= 0 || x >= ANCHO_TABLERO - 1 || y <= 0 || y >= ALTO_TABLERO - 1) {
        return true;
    }
    if (mapa == 1) {
        if (y == 5 && x >= 10 && x <= 20) return true;
        if (y == 5 && x >= 31 && x <= 41) return true;
        if (y == 12 && x >= 10 && x <= 20) return true;
        if (y == 12 && x >= 31 && x <= 41) return true;
        if (x == 25 && y >= 3 && y <= 6) return true;
        if (x == 25 && y >= 11 && y <= 14) return true;
    } else {
        if (y == 4 && x >= 8 && x <= 43 && x != 25) return true;
        if (y == 13 && x >= 8 && x <= 43 && x != 25) return true;
        if (x == 16 && y >= 6 && y <= 11 && y != 8) return true;
        if (x == 35 && y >= 6 && y <= 11 && y != 9) return true;
    }
    return false;
}

// Revisa si el boost de 10 segundos sigue activo usando time(0).
// Recibe: instante inicial inicioBoost.
// Retorna: true si han pasado menos de 10 segundos, false en caso contrario.
bool boostActivo(time_t inicioBoost) {
    if (inicioBoost == 0) {
        return false;
    }
    return (time(0) - inicioBoost) < DURACION_BOOST;
}

// Ejecuta una partida completa del modo Dos jugadores (Duelo).
// Recibe: mapa elegido (1 o 2) y referencias a ganador y motivo.
// Retorna: true si hubo ganador, false si se cancelo con ESC.
bool jugarDuelo(int mapa, int &ganador, int &motivo) {
    int j1x = 2, j1y = 2;
    int j2x = ANCHO_TABLERO - 3, j2y = ALTO_TABLERO - 2;
    int metaX = ANCHO_TABLERO / 2, metaY = ALTO_TABLERO / 2;

    int boostX = (mapa == 1) ? 14 : 25;
    int boostY = (mapa == 1) ? 9 : 8;
    bool boostDisponible = true;

    time_t boostJ1 = 0;
    time_t boostJ2 = 0;

    system("cls");
    color(11);
    gotoxy(1, 0);
    cout << "DUELO - MAPA " << mapa;
    color(10);
    gotoxy(16, 0);
    cout << "J1: WASD";
    color(11);
    gotoxy(28, 0);
    cout << "J2: FLECHAS";
    color(7);
    gotoxy(56, 0);
    cout << "[ESC] Menu";

    for (int y = 0; y < ALTO_TABLERO; y++) {
        for (int x = 0; x < ANCHO_TABLERO; x++) {
            gotoxy(x + 1, y + OFFSET_Y);
            if (esParedDuelo(x, y, mapa)) {
                color(9);
                cout << "#";
            } else {
                cout << " ";
            }
        }
    }

    color(14);
    gotoxy(metaX + 1, metaY + OFFSET_Y);
    cout << "M";

    color(13);
    gotoxy(boostX + 1, boostY + OFFSET_Y);
    cout << "+";
    color(7);

    gotoxy(1, ALTO_TABLERO + OFFSET_Y + 1);
    cout << "Gana quien llegue a 'M' o sobreviva si el rival choca. + = boost 10 s";

    limpiarTeclado();

    while (true) {
        bool b1 = boostActivo(boostJ1);
        bool b2 = boostActivo(boostJ2);

        if (!b1) boostJ1 = 0;
        if (!b2) boostJ2 = 0;

        gotoxy(1, 1);
        cout << "                                                                            ";
        if (b1) {
            int rest1 = DURACION_BOOST - (int)(time(0) - boostJ1);
            color(12);
            gotoxy(1, 1);
            cout << "J1 BOOST: " << rest1 << " s (puede eliminar a J2)";
        } else if (b2) {
            int rest2 = DURACION_BOOST - (int)(time(0) - boostJ2);
            color(12);
            gotoxy(1, 1);
            cout << "J2 BOOST: " << rest2 << " s (puede eliminar a J1)";
        } else {
            color(7);
            gotoxy(1, 1);
            cout << "Sin boost activo | Meta: M | Objeto: +";
        }
        color(7);

        int dx1 = 0, dy1 = 0;
        int dx2 = 0, dy2 = 0;

        if (kbhit()) {
            int tecla = getch();
            if (tecla == 27) {
                ganador = 0;
                motivo = 0;
                return false;
            }
            if (tecla == 'w' || tecla == 'W') dy1 = -1;
            else if (tecla == 's' || tecla == 'S') dy1 = 1;
            else if (tecla == 'a' || tecla == 'A') dx1 = -1;
            else if (tecla == 'd' || tecla == 'D') dx1 = 1;
            else if (tecla == 224 || tecla == 0) {
                int flecha = getch();
                if (flecha == 72) dy2 = -1;
                else if (flecha == 80) dy2 = 1;
                else if (flecha == 75) dx2 = -1;
                else if (flecha == 77) dx2 = 1;
            }
        }

        if (dx1 != 0 || dy1 != 0) {
            int nx1 = j1x + dx1;
            int ny1 = j1y + dy1;
            if (esParedDuelo(nx1, ny1, mapa)) {
                ganador = 2;
                motivo = 2;
                return true;
            }
            if (!(nx1 == j2x && ny1 == j2y)) {
                gotoxy(j1x + 1, j1y + OFFSET_Y);
                cout << " ";
                j1x = nx1;
                j1y = ny1;
            }
        }

        if (dx2 != 0 || dy2 != 0) {
            int nx2 = j2x + dx2;
            int ny2 = j2y + dy2;
            if (esParedDuelo(nx2, ny2, mapa)) {
                ganador = 1;
                motivo = 2;
                return true;
            }
            if (!(nx2 == j1x && ny2 == j1y)) {
                gotoxy(j2x + 1, j2y + OFFSET_Y);
                cout << " ";
                j2x = nx2;
                j2y = ny2;
            }
        }

        if (boostDisponible && j1x == boostX && j1y == boostY) {
            boostDisponible = false;
            boostJ1 = time(0);
        }
        if (boostDisponible && j2x == boostX && j2y == boostY) {
            boostDisponible = false;
            boostJ2 = time(0);
        }

        int difX = (j1x > j2x) ? (j1x - j2x) : (j2x - j1x);
        int difY = (j1y > j2y) ? (j1y - j2y) : (j2y - j1y);
        int dist = difX + difY;

        if (dist <= 1 && boostActivo(boostJ1)) {
            ganador = 1;
            motivo = 3;
            return true;
        }
        if (dist <= 1 && boostActivo(boostJ2)) {
            ganador = 2;
            motivo = 3;
            return true;
        }

        if (j1x == metaX && j1y == metaY) {
            ganador = 1;
            motivo = 1;
            return true;
        }
        if (j2x == metaX && j2y == metaY) {
            ganador = 2;
            motivo = 1;
            return true;
        }

        if (boostDisponible) {
            color(13);
            gotoxy(boostX + 1, boostY + OFFSET_Y);
            cout << "+";
        }
        color(14);
        gotoxy(metaX + 1, metaY + OFFSET_Y);
        cout << "M";

        gotoxy(j1x + 1, j1y + OFFSET_Y);
        color(boostActivo(boostJ1) ? 12 : 10);
        cout << "1";

        gotoxy(j2x + 1, j2y + OFFSET_Y);
        color(boostActivo(boostJ2) ? 12 : 11);
        cout << "2";

        color(7);
        Sleep(55);
    }
}

// Indica si una casilla es obstaculo fijo en el nivel actual de Snake.
// Recibe: coordenadas x, y y nivelSnake (1..3).
// Retorna: true si hay obstaculo, false si no.
bool esObstaculoSnake(int x, int y, int nivelSnake) {
    if (nivelSnake >= 2) {
        if (y == 5 && x >= 10 && x <= 14) return true;
        if (y == 5 && x >= 36 && x <= 40) return true;
        if (y == 12 && x >= 10 && x <= 14) return true;
        if (y == 12 && x >= 36 && x <= 40) return true;
    }
    if (nivelSnake >= 3) {
        if (y == 8 && x >= 18 && x <= 22) return true;
        if (y == 8 && x >= 28 && x <= 32) return true;
        if (x == 25 && y >= 3 && y <= 5) return true;
        if (x == 25 && y >= 13 && y <= 15) return true;
    }
    return false;
}

// Revisa si la cabeza de la serpiente toca su propio cuerpo.
// Recibe: arreglos cx y cy y largo actual.
// Retorna: true si choca consigo misma, false si no.
bool chocaConsigo(int cx[], int cy[], int largo) {
    for (int i = 1; i < largo; i++) {
        if (cx[0] == cx[i] && cy[0] == cy[i]) {
            return true;
        }
    }
    return false;
}

// Ubica una fruta en una casilla libre al azar usando rand().
// Recibe: referencias fx y fy, arreglos cx y cy, largo y nivelSnake.
// Retorna: nada.
void generarFrutaSnake(int &fx, int &fy, int cx[], int cy[], int largo, int nivelSnake) {
    bool valida = false;
    while (!valida) {
        fx = 1 + rand() % (ANCHO_TABLERO - 2);
        fy = 1 + rand() % (ALTO_TABLERO - 2);
        valida = !esObstaculoSnake(fx, fy, nivelSnake);

        for (int i = 0; i < largo && valida; i++) {
            if (cx[i] == fx && cy[i] == fy) {
                valida = false;
            }
        }
    }
}

// Dibuja el borde, obstaculos y HUD de un nivel de Snake.
// Recibe: nivelSnake, frutasNivel, puntos y velocidadMs.
// Retorna: nada.
void dibujarEscenarioSnake(int nivelSnake, int frutasNivel, int puntos, int velocidadMs) {
    system("cls");
    color(10);
    gotoxy(1, 0);
    cout << "SNAKE NIVEL " << nivelSnake << "/3";
    color(14);
    gotoxy(18, 0);
    cout << "FRUTAS: " << frutasNivel << "/" << FRUTAS_POR_NIVEL;
    color(11);
    gotoxy(34, 0);
    cout << "PUNTOS: " << setw(4) << puntos;
    color(7);
    gotoxy(51, 0);
    cout << "VEL: " << setw(3) << velocidadMs << " ms | [ESC]";

    for (int y = 0; y < ALTO_TABLERO; y++) {
        for (int x = 0; x < ANCHO_TABLERO; x++) {
            gotoxy(x + 1, y + OFFSET_Y);
            if (x == 0 || x == ANCHO_TABLERO - 1 || y == 0 || y == ALTO_TABLERO - 1) {
                color(9);
                cout << "#";
            } else if (esObstaculoSnake(x, y, nivelSnake)) {
                color(14);
                cout << "#";
            } else {
                cout << " ";
            }
        }
    }
    color(7);

    gotoxy(1, ALTO_TABLERO + OFFSET_Y + 1);
    cout << "@ cabeza | o cuerpo | * fruta | # obstaculo | 10 frutas = subir";
}

// Ejecuta el modo Snake de 3 niveles.
// Recibe: referencias puntosTotales, victoriaSnake y salioEsc.
// Retorna: nada.
void jugarSnake(int &puntosTotales, bool &victoriaSnake, bool &salioEsc) {
    puntosTotales = 0;
    victoriaSnake = false;
    salioEsc = false;

    int cx[MAX_SNAKE], cy[MAX_SNAKE];

    for (int nivel = 1; nivel <= 3; nivel++) {
        int largo = 4;
        int dx = 1;
        int dy = 0;
        int frutasComidas = 0;
        int puntosPorFruta = (nivel == 1) ? 10 : ((nivel == 2) ? 20 : 30);
        int velocidadMs = (nivel == 1) ? 150 : ((nivel == 2) ? 110 : 70);

        for (int i = 0; i < largo; i++) {
            cx[i] = 15 - i;
            cy[i] = 9;
        }

        int fx = 0, fy = 0;
        generarFrutaSnake(fx, fy, cx, cy, largo, nivel);
        dibujarEscenarioSnake(nivel, frutasComidas, puntosTotales, velocidadMs);

        color(12);
        gotoxy(fx + 1, fy + OFFSET_Y);
        cout << "*";
        color(7);

        limpiarTeclado();

        while (true) {
            if (kbhit()) {
                int tecla = getch();
                if (tecla == 27) {
                    salioEsc = true;
                    return;
                }
                if (tecla == 224 || tecla == 0) {
                    tecla = getch();
                }

                if ((tecla == 'w' || tecla == 'W' || tecla == 72) && dy != 1) {
                    dx = 0;
                    dy = -1;
                } else if ((tecla == 's' || tecla == 'S' || tecla == 80) && dy != -1) {
                    dx = 0;
                    dy = 1;
                } else if ((tecla == 'a' || tecla == 'A' || tecla == 75) && dx != 1) {
                    dx = -1;
                    dy = 0;
                } else if ((tecla == 'd' || tecla == 'D' || tecla == 77) && dx != -1) {
                    dx = 1;
                    dy = 0;
                }
            }

            int colaX = cx[largo - 1];
            int colaY = cy[largo - 1];

            gotoxy(colaX + 1, colaY + OFFSET_Y);
            cout << " ";

            for (int i = largo - 1; i > 0; i--) {
                cx[i] = cx[i - 1];
                cy[i] = cy[i - 1];
            }

            cx[0] += dx;
            cy[0] += dy;

            bool chocoBorde = (cx[0] <= 0 || cx[0] >= ANCHO_TABLERO - 1 || cy[0] <= 0 || cy[0] >= ALTO_TABLERO - 1);
            bool chocoObs = esObstaculoSnake(cx[0], cy[0], nivel);
            bool chocoCuerpo = chocaConsigo(cx, cy, largo);

            if (chocoBorde || chocoObs || chocoCuerpo) {
                return;
            }

            if (cx[0] == fx && cy[0] == fy) {
                if (largo < MAX_SNAKE) {
                    cx[largo] = colaX;
                    cy[largo] = colaY;
                    largo++;
                }
                frutasComidas++;
                puntosTotales += puntosPorFruta;

                color(14);
                gotoxy(18, 0);
                cout << "FRUTAS: " << frutasComidas << "/" << FRUTAS_POR_NIVEL;
                color(11);
                gotoxy(34, 0);
                cout << "PUNTOS: " << setw(4) << puntosTotales;
                color(7);

                if (frutasComidas >= FRUTAS_POR_NIVEL) {
                    break;
                }
                generarFrutaSnake(fx, fy, cx, cy, largo, nivel);
            }

            color(12);
            gotoxy(fx + 1, fy + OFFSET_Y);
            cout << "*";

            color(10);
            for (int i = 1; i < largo; i++) {
                gotoxy(cx[i] + 1, cy[i] + OFFSET_Y);
                cout << "o";
            }
            color(15);
            gotoxy(cx[0] + 1, cy[0] + OFFSET_Y);
            cout << "@";
            color(7);

            Sleep(velocidadMs);
        }
    }

    victoriaSnake = true;
}

// Muestra la pantalla final centrada y espera una tecla antes de volver al menu.
// Recibe: gano, tipoMensaje, valorExtra, motivoExtra y colorResultado.
// Retorna: nada.
void pantallaFinal(bool gano, int tipoMensaje, int valorExtra, int motivoExtra, int colorResultado) {
    system("cls");
    color(colorResultado);
    gotoxy(31, 8);
    cout << (gano ? "*** VICTORIA ***" : ">>> FIN DEL JUEGO <<<");

    color(15);
    if (tipoMensaje == 1) {
        gotoxy(21, 11);
        cout << "Completaste los 10 niveles del laberinto!";
        color(14);
        gotoxy(28, 13);
        cout << "Nivel alcanzado: 10/10";
    } else if (tipoMensaje == 2) {
        gotoxy(19, 11);
        cout << "Te quedaste sin vidas o se agoto el tiempo.";
        color(14);
        gotoxy(28, 13);
        cout << "Nivel alcanzado: " << valorExtra << "/10";
    } else if (tipoMensaje == 3) {
        gotoxy(32, 11);
        cout << "Ganador: Jugador " << valorExtra;
        color(14);
        if (motivoExtra == 1) {
            gotoxy(22, 13);
            cout << "Motivo: Llego primero a la meta 'M'.";
        } else if (motivoExtra == 2) {
            gotoxy(20, 13);
            cout << "Motivo: El rival choco contra una pared.";
        } else {
            gotoxy(17, 13);
            cout << "Motivo: Elimino al rival usando el boost de 10 s.";
        }
    } else if (tipoMensaje == 4) {
        gotoxy(23, 11);
        cout << "Completaste los 3 niveles de Snake!";
        color(14);
        gotoxy(28, 13);
        cout << "Puntaje obtenido: " << valorExtra << " pts";
    } else {
        gotoxy(21, 11);
        cout << "La serpiente choco y termino la partida.";
        color(14);
        gotoxy(28, 13);
        cout << "Puntaje obtenido: " << valorExtra << " pts";
    }

    color(11);
    gotoxy(16, 17);
    cout << "Presiona cualquier tecla para volver al menu principal...";
    color(7);
    limpiarTeclado();
    getch();
}

int main() {
    srand(time(0));

    int recordLaberinto = 0;
    int recordSnake = 0;
    int recordDuelo = 0;
    int opcion = 0;

    do {
        dibujarMenuPrincipal(recordLaberinto, recordSnake, recordDuelo);
        opcion = leerOpcionMenu(1, 5);

        switch (opcion) {
            case 1: {
                int vidas = 3;
                int nivelAlcanzado = 0;
                bool completoTodo = true;
                bool salioEsc = false;

                for (int nivel = 1; nivel <= 10; nivel++) {
                    nivelAlcanzado = nivel;
                    bool superado = jugarNivelLaberinto(nivel, vidas);
                    if (vidas == -1) {
                        salioEsc = true;
                        break;
                    }
                    if (!superado) {
                        completoTodo = false;
                        break;
                    }
                    if (nivel > recordLaberinto) {
                        recordLaberinto = nivel;
                    }
                    if (nivel < 10) {
                        system("cls");
                        color(10);
                        gotoxy(20, 11);
                        cout << "Nivel " << nivel << " superado! Preparando nivel " << (nivel + 1) << "...";
                        color(7);
                        Sleep(1100);
                    }
                }

                if (!salioEsc) {
                    if (completoTodo) {
                        recordLaberinto = 10;
                        pantallaFinal(true, 1, 10, 0, 10);
                    } else {
                        int lvlMostrado = (vidas <= 0) ? nivelAlcanzado : (nivelAlcanzado > 1 ? nivelAlcanzado - 1 : 1);
                        pantallaFinal(false, 2, lvlMostrado, 0, 12);
                    }
                }
                break;
            }
            case 2: {
                int mapaElegido = 0;
                system("cls");
                color(14);
                gotoxy(24, 8);
                cout << "=== MODO DUELO: ELIGE UN MAPA ===";
                color(15);
                gotoxy(30, 11);
                cout << "1. Mapa 1 - Arena";
                gotoxy(30, 12);
                cout << "2. Mapa 2 - Cruce";
                mapaElegido = leerOpcionMenu(1, 2);

                int ganador = 0;
                int motivo = 0;
                bool huboGanador = jugarDuelo(mapaElegido, ganador, motivo);

                if (huboGanador) {
                    recordDuelo++;
                    pantallaFinal(true, 3, ganador, motivo, (ganador == 1 ? 10 : 11));
                }
                break;
            }
            case 3: {
                int puntos = 0;
                bool ganoSnake = false;
                bool salioEsc = false;
                jugarSnake(puntos, ganoSnake, salioEsc);

                if (puntos > recordSnake) {
                    recordSnake = puntos;
                }

                if (!salioEsc) {
                    if (ganoSnake) {
                        pantallaFinal(true, 4, puntos, 0, 10);
                    } else {
                        pantallaFinal(false, 5, puntos, 0, 12);
                    }
                }
                break;
            }
            case 4: {
                mostrarInstrucciones();
                break;
            }
            case 5: {
                system("cls");
                color(11);
                gotoxy(20, 11);
                cout << "Gracias por jugar NEXO ARCADE. Hasta pronto!";
                color(7);
                Sleep(900);
                break;
            }
        }
    } while (opcion != 5);

    return 0;
}
