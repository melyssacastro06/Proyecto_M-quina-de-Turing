// Proyecto Unidad 5 - Maquinas de Turing
// Teoria de la Computacion

#include <iostream>
#include <string>

using namespace std;

// Aqui guardo cada regla: (estado, lee) -> (nuevoEstado, escribe, mueve)
struct Regla {
    string estado;
    char lee;
    string nuevoEstado;
    char escribe;
    char mueve; // L = izquierda, R = derecha, S = quieto
};

// Quita espacios al inicio y al final de un texto
string limpiarEspacios(string texto) {
    int inicio = 0;
    while (inicio < (int)texto.size() && (texto[inicio] == ' ' || texto[inicio] == '\t')) {
        inicio++;
    }
    int fin = (int)texto.size() - 1;
    while (fin >= inicio && (texto[fin] == ' ' || texto[fin] == '\t')) {
        fin--;
    }
    string res = "";
    for (int i = inicio; i <= fin; i++) {
        res += texto[i];
    }
    return res;
}

// Corta un pedazo de texto desde "desde" hasta "hasta" (sin incluir hasta)
string cortarTexto(string texto, int desde, int hasta) {
    string res = "";
    for (int i = desde; i < hasta && i < (int)texto.size(); i++) {
        res += texto[i];
    }
    return res;
}

// Separa un texto por comas y guarda cada parte en un arreglo normal
int separarPorComas(string texto, string partes[], int maxPartes) {
    int total = 0;
    string actual = "";
    for (int i = 0; i < (int)texto.size(); i++) {
        if (texto[i] == ',') {
            if (total < maxPartes) {
                partes[total] = limpiarEspacios(actual);
                total++;
            }
            actual = "";
        } else {
            actual += texto[i];
        }
    }
    if (total < maxPartes) {
        partes[total] = limpiarEspacios(actual);
        total++;
    }
    return total;
}

// Lee una linea completa desde el teclado
string leerTexto() {
    string linea;
    getline(cin, linea);
    return linea;
}

int main() {
    cout << "=====================================================================\n";
    cout << "   SIMULADOR DE MAQUINA DE TURING (UNIDAD 5)\n";
    cout << "=====================================================================\n";
    cout << "  Definicion formal: M = (Q, Sigma, Gamma, s, b, F, delta)\n\n";
    cout << "  Reglas de uso:\n";
    cout << "   - El simbolo blanco 'b' se escribe con 'B' mayuscula.\n";
    cout << "   - Se distinguen mayusculas y minusculas ('b' != 'B').\n";
    cout << "   - Formato de transicion: (estado, lee) -> (siguiente, escribe, mov)\n";
    cout << "     donde mov puede ser: L (izquierda), R (derecha) o S (quieto).\n";
    cout << "   - Para evaluar la palabra vacia escriba: epsilon\n";
    cout << "   - Limite de pasos por defecto: 2000 (para evitar bucles infinitos).\n\n";
    cout << "  Ejemplo rapido (L = a^n b^n, n > 0):\n";
    cout << "    Q     = q0,q1,q2,q3,q4\n";
    cout << "    Sigma = ab\n";
    cout << "    Gamma = abBXY\n";
    cout << "    s     = q0\n";
    cout << "    F     = q4\n";
    cout << "    delta :\n";
    cout << "      (q0, a) -> (q1, X, R)\n";
    cout << "      (q1, a) -> (q1, a, R)\n";
    cout << "      (q1, Y) -> (q1, Y, R)\n";
    cout << "      (q1, b) -> (q2, Y, L)\n";
    cout << "      (q2, a) -> (q2, a, L)\n";
    cout << "      (q2, Y) -> (q2, Y, L)\n";
    cout << "      (q2, X) -> (q0, X, R)\n";
    cout << "      (q0, Y) -> (q3, Y, R)\n";
    cout << "      (q3, Y) -> (q3, Y, R)\n";
    cout << "      (q3, B) -> (q4, B, L)\n";
    cout << "=====================================================================\n";

    int limitePasos = 2000;
    bool salirPrograma = false;

    while (true) {
        string estados[50];
        int numEstados = 0;

        char sigma[50];
        int numSigma = 0;

        char gamma[50];
        int numGamma = 0;

        string inicio = "";
        char blanco = 'B';

        string finales[50];
        int numFinales = 0;

        Regla reglas[200];
        int numReglas = 0;

        bool pararAlAceptar = true;

        // Capturar la Maquina de Turing
        while (true) {
            numEstados = 0;
            numSigma = 0;
            numGamma = 0;
            numFinales = 0;
            numReglas = 0;
            pararAlAceptar = true;

            cout << "\n=====================================================================\n";
            cout << "  CAPTURA DE LA MAQUINA DE TURING\n";
            cout << "=====================================================================\n";

            // 1. Estados Q
            while (true) {
                cout << "\n[1] Estados Q separados por coma (Ej: q0,q1,q2,qf): ";
                string linea = leerTexto();
                string partes[50];
                int total = separarPorComas(linea, partes, 50);
                numEstados = 0;
                bool bien = true;

                for (int i = 0; i < total; i++) {
                    bool tieneEspacio = false;
                    for (int j = 0; j < (int)partes[i].size(); j++) {
                        if (partes[i][j] == ' ') tieneEspacio = true;
                    }
                    if (partes[i] == "" || tieneEspacio) {
                        bien = false;
                        break;
                    }
                    bool yaEsta = false;
                    for (int j = 0; j < numEstados; j++) {
                        if (estados[j] == partes[i]) yaEsta = true;
                    }
                    if (!yaEsta) {
                        estados[numEstados] = partes[i];
                        numEstados++;
                    }
                }
                if (bien && numEstados > 0) break;
                cout << "  [!] Formato invalido. No deje estados vacios ni con espacios.\n";
            }

            // 2. Alfabeto Sigma
            while (true) {
                cout << "\n[2] Alfabeto de entrada Sigma sin comas ni espacios (Ej: ab  o  01): ";
                string linea = limpiarEspacios(leerTexto());
                numSigma = 0;
                bool bien = true;

                for (int i = 0; i < (int)linea.size(); i++) {
                    char c = linea[i];
                    if (c == 'B' || c == ',' || c == ' ') {
                        bien = false;
                        break;
                    }
                    bool yaEsta = false;
                    for (int j = 0; j < numSigma; j++) {
                        if (sigma[j] == c) yaEsta = true;
                    }
                    if (!yaEsta) {
                        sigma[numSigma] = c;
                        numSigma++;
                    }
                }
                if (bien && numSigma > 0) break;
                cout << "  [!] Sigma no puede estar vacio ni llevar 'B' (blanco), comas o espacios.\n";
            }

            // 3. Alfabeto Gamma
            while (true) {
                cout << "\n[3] Alfabeto de cinta Gamma (incluya Sigma y el blanco B. Ej: abBXY): ";
                string linea = limpiarEspacios(leerTexto());
                numGamma = 0;
                bool bien = true;

                for (int i = 0; i < (int)linea.size(); i++) {
                    char c = linea[i];
                    if (c == ',' || c == ' ') {
                        bien = false;
                        break;
                    }
                    bool yaEsta = false;
                    for (int j = 0; j < numGamma; j++) {
                        if (gamma[j] == c) yaEsta = true;
                    }
                    if (!yaEsta) {
                        gamma[numGamma] = c;
                        numGamma++;
                    }
                }

                for (int i = 0; i < numSigma; i++) {
                    bool estaEnGamma = false;
                    for (int j = 0; j < numGamma; j++) {
                        if (gamma[j] == sigma[i]) estaEnGamma = true;
                    }
                    if (!estaEnGamma) bien = false;
                }

                bool tieneBlanco = false;
                for (int j = 0; j < numGamma; j++) {
                    if (gamma[j] == 'B') tieneBlanco = true;
                }
                if (!tieneBlanco) bien = false;

                if (bien) break;
                cout << "  [!] Gamma debe incluir todos los simbolos de Sigma y la letra 'B' mayuscula.\n";
            }

            // 4. Estado inicial
            while (true) {
                cout << "\n[4] Estado inicial s (Ej: q0): ";
                string s = limpiarEspacios(leerTexto());
                bool existe = false;
                for (int i = 0; i < numEstados; i++) {
                    if (estados[i] == s) existe = true;
                }
                if (existe) {
                    inicio = s;
                    break;
                }
                cout << "  [!] Ese estado no esta en Q.\n";
            }

            // 5. Estados finales F
            while (true) {
                cout << "\n[5] Estados de aceptacion F separados por coma (Ej: qf): ";
                string linea = leerTexto();
                string partes[50];
                int total = separarPorComas(linea, partes, 50);
                numFinales = 0;
                bool bien = true;

                for (int i = 0; i < total; i++) {
                    bool existe = false;
                    for (int j = 0; j < numEstados; j++) {
                        if (estados[j] == partes[i]) existe = true;
                    }
                    if (!existe) {
                        bien = false;
                        break;
                    }
                    bool yaFinal = false;
                    for (int j = 0; j < numFinales; j++) {
                        if (finales[j] == partes[i]) yaFinal = true;
                    }
                    if (!yaFinal) {
                        finales[numFinales] = partes[i];
                        numFinales++;
                    }
                }
                if (bien && numFinales > 0) break;
                cout << "  [!] Todos los estados de F deben estar en Q.\n";
            }

            // 5b. Convencion de aceptacion
            while (true) {
                cout << "\n[5b] Como acepta esta maquina?\n";
                cout << "     1) Acepta y se detiene EN CUANTO llega a un estado de F (recomendada)\n";
                cout << "     2) Sigue ejecutando hasta parar y acepta si quedo en un estado de F\n";
                cout << "     Elija 1 o 2: ";
                string op = limpiarEspacios(leerTexto());
                if (op == "" || op == "1") { pararAlAceptar = true; break; }
                if (op == "2") { pararAlAceptar = false; break; }
                cout << "  [!] Opcion invalida.\n";
            }

            // 6. Reglas de transicion
            cout << "\n[6] Transiciones delta. Formato: (q, lee) -> (p, escribe, L/R/S)\n";
            cout << "    Presione ENTER en una linea vacia cuando termine.\n";
            while (true) {
                cout << "  > ";
                string linea = limpiarEspacios(leerTexto());
                if (linea == "") {
                    if (numReglas == 0) {
                        cout << "  [!] Debe ingresar al menos una transicion.\n";
                        continue;
                    }
                    break;
                }

                // Buscar flecha "->"
                int posFlecha = -1;
                for (int i = 0; i < (int)linea.size() - 1; i++) {
                    if (linea[i] == '-' && linea[i + 1] == '>') {
                        posFlecha = i;
                        break;
                    }
                }
                if (posFlecha == -1) {
                    cout << "  [!] Error: Falta la flecha '->'. Ejemplo: (q0, a) -> (q1, X, R)\n";
                    continue;
                }

                string izq = limpiarEspacios(cortarTexto(linea, 0, posFlecha));
                string der = limpiarEspacios(cortarTexto(linea, posFlecha + 2, (int)linea.size()));

                if (izq.size() < 2 || izq[0] != '(' || izq[(int)izq.size() - 1] != ')') {
                    cout << "  [!] Error: El lado izquierdo debe ir entre parentesis: (q, simbolo)\n";
                    continue;
                }
                if (der.size() < 2 || der[0] != '(' || der[(int)der.size() - 1] != ')') {
                    cout << "  [!] Error: El lado derecho debe ir entre parentesis: (p, simbolo, movimiento)\n";
                    continue;
                }

                izq = cortarTexto(izq, 1, (int)izq.size() - 1);
                der = cortarTexto(der, 1, (int)der.size() - 1);

                string ladoIzq[5];
                string ladoDer[5];
                int cantIzq = separarPorComas(izq, ladoIzq, 5);
                int cantDer = separarPorComas(der, ladoDer, 5);

                if (cantIzq != 2 || cantDer != 3) {
                    cout << "  [!] Error: Formato incorrecto. Debe ser: (q, lee) -> (p, escribe, L/R/S)\n";
                    continue;
                }

                string q = ladoIzq[0];
                string leeTxt = ladoIzq[1];
                string p = ladoDer[0];
                string escTxt = ladoDer[1];
                string movTxt = ladoDer[2];

                bool qExiste = false, pExiste = false;
                for (int i = 0; i < numEstados; i++) {
                    if (estados[i] == q) qExiste = true;
                    if (estados[i] == p) pExiste = true;
                }
                if (!qExiste) {
                    cout << "  [!] Error: El estado '" << q << "' no esta en Q.\n";
                    continue;
                }
                if (!pExiste) {
                    cout << "  [!] Error: El estado '" << p << "' no esta en Q.\n";
                    continue;
                }
                if (leeTxt.size() != 1 || escTxt.size() != 1) {
                    cout << "  [!] Error: Los simbolos leido y escrito deben ser de 1 solo caracter.\n";
                    continue;
                }

                char lee = leeTxt[0];
                char escribe = escTxt[0];

                bool leeEnGamma = false, escEnGamma = false;
                for (int i = 0; i < numGamma; i++) {
                    if (gamma[i] == lee) leeEnGamma = true;
                    if (gamma[i] == escribe) escEnGamma = true;
                }
                if (!leeEnGamma) {
                    cout << "  [!] Error: El simbolo '" << lee << "' no esta en Gamma (el blanco es 'B' mayuscula).\n";
                    continue;
                }
                if (!escEnGamma) {
                    cout << "  [!] Error: El simbolo '" << escribe << "' no esta en Gamma (el blanco es 'B' mayuscula).\n";
                    continue;
                }

                if (movTxt.size() != 1) {
                    cout << "  [!] Error: El movimiento debe ser L, R o S.\n";
                    continue;
                }

                char mov = movTxt[0];
                if (mov == 'l') mov = 'L';
                if (mov == 'r') mov = 'R';
                if (mov == 's') mov = 'S';

                if (mov != 'L' && mov != 'R' && mov != 'S') {
                    cout << "  [!] Error: Movimiento invalido: use L (izq), R (der) o S (quieto).\n";
                    continue;
                }

                Regla nueva;
                nueva.estado = q;
                nueva.lee = lee;
                nueva.nuevoEstado = p;
                nueva.escribe = escribe;
                nueva.mueve = mov;

                int posRepetida = -1;
                for (int i = 0; i < numReglas; i++) {
                    if (reglas[i].estado == q && reglas[i].lee == lee) {
                        posRepetida = i;
                        break;
                    }
                }

                if (posRepetida != -1) {
                    reglas[posRepetida] = nueva;
                    cout << "  [ok] Transicion actualizada.\n";
                    cout << "  [aviso] Se reemplazo la regla anterior para (" << q << ", " << lee << ").\n";
                } else {
                    reglas[numReglas] = nueva;
                    numReglas++;
                    cout << "  [ok] Transicion agregada.\n";
                }
            }

            // Resumen de la MT
            cout << "\n---------------------------------------------------------------------\n";
            cout << "  RESUMEN DE LA MAQUINA DE TURING\n";
            cout << "---------------------------------------------------------------------\n";
            cout << "  Q     = { ";
            for (int i = 0; i < numEstados; i++) {
                cout << estados[i] << (i + 1 < numEstados ? ", " : " ");
            }
            cout << "}\n";

            cout << "  Sigma = { ";
            for (int i = 0; i < numSigma; i++) cout << sigma[i] << " ";
            cout << "}\n";

            cout << "  Gamma = { ";
            for (int i = 0; i < numGamma; i++) cout << gamma[i] << " ";
            cout << "}\n";

            cout << "  s     = " << inicio << "\n";
            cout << "  b     = B\n";

            cout << "  F     = { ";
            for (int i = 0; i < numFinales; i++) {
                cout << finales[i] << (i + 1 < numFinales ? ", " : " ");
            }
            cout << "}\n";

            cout << "  delta (" << numReglas << " transiciones):\n";
            for (int i = 0; i < numReglas; i++) {
                cout << "    (" << reglas[i].estado << ", " << reglas[i].lee << ") -> ("
                     << reglas[i].nuevoEstado << ", " << reglas[i].escribe << ", " << reglas[i].mueve << ")\n";
            }
            cout << "---------------------------------------------------------------------\n";

            cout << "Es correcta la MT? (ENTER = si / n = volver a capturar): ";
            string conf = limpiarEspacios(leerTexto());
            if (conf != "" && (conf[0] == 'n' || conf[0] == 'N')) continue;
            break;
        }

        // Evaluar palabras con esta MT
        bool cambiarMT = false;

        while (true) {
            cout << "\n=====================================================================\n";
            cout << "  INGRESO DE PALABRA A EVALUAR\n";
            cout << "  Alfabeto Sigma: { ";
            for (int i = 0; i < numSigma; i++) cout << sigma[i] << " ";
            cout << "}\n";
            cout << "  Escriba la palabra (o 'epsilon' para palabra vacia): ";
            string palabra = limpiarEspacios(leerTexto());

            if (palabra == "") {
                cout << "  [!] No escribio nada. Use 'epsilon' si quiere probar la cadena vacia.\n";
                continue;
            }
            if (palabra == "epsilon") palabra = "";

            bool valida = true;
            for (int i = 0; i < (int)palabra.size(); i++) {
                bool enSigma = false;
                for (int j = 0; j < numSigma; j++) {
                    if (sigma[j] == palabra[i]) enSigma = true;
                }
                if (!enSigma) {
                    cout << "  [!] El simbolo '" << palabra[i] << "' no pertenece a Sigma.\n";
                    valida = false;
                    break;
                }
            }
            if (!valida) continue;

            string modo = "";
            while (true) {
                cout << "\n  Modo de ejecucion:\n";
                cout << "    1) Automatico mostrando cada paso\n";
                cout << "    2) Paso a paso (ENTER avanza, 'q' detiene)\n";
                cout << "    3) Automatico mostrando solo el resultado final\n";
                cout << "    4) Cambiar limite de pasos (actual: " << limitePasos << ")\n";
                cout << "  Opcion: ";
                modo = limpiarEspacios(leerTexto());

                if (modo == "4") {
                    cout << "  Nuevo limite de pasos: ";
                    string limTxt = limpiarEspacios(leerTexto());
                    int nuevoLim = 0;
                    bool esNumero = (limTxt.size() > 0);
                    for (int i = 0; i < (int)limTxt.size(); i++) {
                        if (limTxt[i] < '0' || limTxt[i] > '9') {
                            esNumero = false;
                            break;
                        }
                        nuevoLim = nuevoLim * 10 + (limTxt[i] - '0');
                    }
                    if (esNumero && nuevoLim > 0) {
                        limitePasos = nuevoLim;
                    } else {
                        cout << "  [!] Numero invalido.\n";
                    }
                    continue;
                }
                if (modo == "1" || modo == "2" || modo == "3") break;
                cout << "  [!] Opcion invalida.\n";
            }

            // Preparar cinta: B + palabra + B
            char cinta[1000];
            int tamCinta = 0;
            cinta[tamCinta] = blanco;
            tamCinta++;

            for (int i = 0; i < (int)palabra.size(); i++) {
                cinta[tamCinta] = palabra[i];
                tamCinta++;
            }

            cinta[tamCinta] = blanco;
            tamCinta++;

            int cabezal = 1;
            string estadoActual = inicio;
            int pasos = 0;
            string estadoFallo = "";
            char simboloFallo = '?';
            int resultado = 1; // 0 = aceptada, -1 = rechazada, -2 = limite, -3 = detenida

            if (modo == "1" || modo == "2") {
                cout << "\n--- Configuracion inicial ---\n";
                cout << "  Cinta  : ";
                for (int i = 0; i < tamCinta; i++) cout << "[" << cinta[i] << "]";
                cout << "\n  Cabezal: ";
                for (int i = 0; i < tamCinta; i++) {
                    if (i == cabezal) cout << " ^ ";
                    else cout << "   ";
                }
                cout << "\n  Estado : " << estadoActual << "   |   Paso: " << pasos << "/" << limitePasos << "\n";
            }

            while (true) {
                if (modo == "2") {
                    cout << "\nPresione ENTER para avanzar un paso (o 'q' para detener): ";
                    string cmd = limpiarEspacios(leerTexto());
                    if (cmd != "" && (cmd[0] == 'q' || cmd[0] == 'Q')) {
                        resultado = -3;
                        break;
                    }
                }

                bool esFinalActual = false;
                for (int i = 0; i < numFinales; i++) {
                    if (finales[i] == estadoActual) esFinalActual = true;
                }
                if (pararAlAceptar && esFinalActual) {
                    resultado = 0;
                    break;
                }

                char sym = cinta[cabezal];
                int idxRegla = -1;
                for (int i = 0; i < numReglas; i++) {
                    if (reglas[i].estado == estadoActual && reglas[i].lee == sym) {
                        idxRegla = i;
                        break;
                    }
                }

                if (idxRegla == -1) {
                    estadoFallo = estadoActual;
                    simboloFallo = sym;
                    if (!pararAlAceptar && esFinalActual) {
                        resultado = 0;
                    } else {
                        resultado = -1;
                    }
                    break;
                }

                Regla r = reglas[idxRegla];
                cinta[cabezal] = r.escribe;

                if (r.mueve == 'L') {
                    cabezal--;
                    if (cabezal < 0) {
                        for (int i = tamCinta; i > 0; i--) {
                            cinta[i] = cinta[i - 1];
                        }
                        cinta[0] = blanco;
                        tamCinta++;
                        cabezal = 0;
                    }
                } else if (r.mueve == 'R') {
                    cabezal++;
                    if (cabezal >= tamCinta) {
                        cinta[tamCinta] = blanco;
                        tamCinta++;
                    }
                }

                estadoActual = r.nuevoEstado;
                pasos++;

                if (modo == "1" || modo == "2") {
                    cout << "\n--- Paso " << pasos << " ---\n";
                    cout << "  Cinta  : ";
                    for (int i = 0; i < tamCinta; i++) cout << "[" << cinta[i] << "]";
                    cout << "\n  Cabezal: ";
                    for (int i = 0; i < tamCinta; i++) {
                        if (i == cabezal) cout << " ^ ";
                        else cout << "   ";
                    }
                    cout << "\n  Estado : " << estadoActual << "   |   Paso: " << pasos << "/" << limitePasos << "\n";
                }

                esFinalActual = false;
                for (int i = 0; i < numFinales; i++) {
                    if (finales[i] == estadoActual) esFinalActual = true;
                }
                if (pararAlAceptar && esFinalActual) {
                    resultado = 0;
                    break;
                }

                if (pasos >= limitePasos) {
                    if (modo == "2") {
                        cout << "  [!] Limite de pasos alcanzado (" << limitePasos << ").\n";
                        cout << "  Desea continuar 500 pasos mas? (s/n): ";
                        string resp = limpiarEspacios(leerTexto());
                        if (resp != "" && (resp[0] == 's' || resp[0] == 'S')) {
                            limitePasos += 500;
                            continue;
                        }
                    }
                    resultado = -2;
                    break;
                }
            }

            cout << "\n=====================================================================\n";
            if (resultado == 0) {
                cout << "  RESULTADO: ACEPTADA\n";
                cout << "  Motivo: Se alcanzo el estado de aceptacion '" << estadoActual << "'.\n";
            } else if (resultado == -1) {
                cout << "  RESULTADO: RECHAZADA\n";
                cout << "  Motivo: No hay transicion para (" << estadoFallo << ", " << simboloFallo << ").\n";
            } else if (resultado == -2) {
                cout << "  RESULTADO: RECHAZADA (limite de pasos alcanzado)\n";
                cout << "  Motivo: Se alcanzo el limite de " << limitePasos << " pasos (posible bucle).\n";
            } else {
                cout << "  EJECUCION DETENIDA POR EL USUARIO\n";
            }
            cout << "  Pasos ejecutados: " << pasos << "\n";

            string salida = "";
            for (int i = 0; i < tamCinta; i++) {
                if (cinta[i] != blanco) {
                    salida += cinta[i];
                }
            }
            if (salida == "") salida = "(vacia)";
            cout << "  Salida en cinta: " << salida << "\n";
            cout << "=====================================================================\n";

            while (true) {
                cout << "\nQue desea hacer ahora?\n";
                cout << "  1) Evaluar otra palabra con la MISMA MT\n";
                cout << "  2) Capturar una NUEVA MT\n";
                cout << "  3) Salir\n";
                cout << "Opcion: ";
                string sig = limpiarEspacios(leerTexto());

                if (sig == "1") break;
                if (sig == "2") { cambiarMT = true; break; }
                if (sig == "3") { salirPrograma = true; break; }
                cout << "  [!] Opcion invalida.\n";
            }

            if (cambiarMT || salirPrograma) break;
        }

        if (salirPrograma) break;
    }

    cout << "\nPrograma finalizado.\n";
    return 0;
}
