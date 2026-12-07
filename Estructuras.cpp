//---------------------------------------------------------------------------
#pragma hdrstop
#include "Estructuras.h"
#pragma package(smart_init)

//===========================================================================
// MATRIZ DISPERSA
//===========================================================================
MatrizDispersa::MatrizDispersa() {
    totalVotos = 0;
    for (int u = 0; u <= MAX_USUARIOS; u++)  filas[u] = NULL;
    for (int p = 0; p <= MAX_PELICULAS; p++) {
        columnas[p]  = NULL;
        sumaNotas[p] = 0;
        cantVotos[p] = 0;
    }
}

// Destructor: recorre cada fila y borra sus nodos (cada nodo esta en una sola fila)
MatrizDispersa::~MatrizDispersa() {
    for (int u = 1; u <= MAX_USUARIOS; u++) {
        NodoVoto* actual = filas[u];
        while (actual != NULL) {
            NodoVoto* borrar = actual;
            actual = actual->sigFila;
            delete borrar;
        }
    }
}

// Busca el voto (usuario, pelicula) recorriendo solo la fila de ese usuario
NodoVoto* MatrizDispersa::buscarVoto(int usuario, int pelicula) {
    NodoVoto* actual = filas[usuario];
    while (actual != NULL && actual->idPelicula < pelicula)   // la fila esta ordenada
        actual = actual->sigFila;
    if (actual != NULL && actual->idPelicula == pelicula)
        return actual;
    return NULL;
}

// votar: INSERTA si no existe, ACTUALIZA si ya existe, ELIMINA si la nota es 0
bool MatrizDispersa::votar(int usuario, int pelicula, int nota) {
    // 1) Validar datos
    if (usuario < 1 || usuario > MAX_USUARIOS)    return false;
    if (pelicula < 1 || pelicula > MAX_PELICULAS) return false;
    if (nota < 0 || nota > 5)                     return false;

    // 2) Nota 0 = no vista -> se elimina el voto (si existia)
    if (nota == 0) {
        eliminarVoto(usuario, pelicula);
        return true;
    }

    // 3) Si ya existe -> ACTUALIZAR (no se crea otro nodo)
    NodoVoto* existente = buscarVoto(usuario, pelicula);
    if (existente != NULL) {
        sumaNotas[pelicula] = sumaNotas[pelicula] - existente->nota + nota;  // sale la vieja, entra la nueva
        existente->nota = nota;
        return true;
    }

    // 4) No existe -> INSERTAR un nodo nuevo
    NodoVoto* nuevo = new NodoVoto(usuario, pelicula, nota);

    // 4a) Insertar en la FILA del usuario (ordenada por idPelicula)
    NodoVoto* anterior = NULL;
    NodoVoto* actual = filas[usuario];
    while (actual != NULL && actual->idPelicula < pelicula) {
        anterior = actual;
        actual = actual->sigFila;
    }
    nuevo->sigFila = actual;
    if (anterior == NULL) filas[usuario] = nuevo;       // va al inicio
    else                  anterior->sigFila = nuevo;    // va en medio o al ultimo

    // 4b) Insertar en la COLUMNA de la pelicula (ordenada por idUsuario)
    anterior = NULL;
    actual = columnas[pelicula];
    while (actual != NULL && actual->idUsuario < usuario) {
        anterior = actual;
        actual = actual->sigColumna;
    }
    nuevo->sigColumna = actual;
    if (anterior == NULL) columnas[pelicula] = nuevo;
    else                  anterior->sigColumna = nuevo;

    // 5) Actualizar acumuladores para que el promedio sea inmediato
    sumaNotas[pelicula] = sumaNotas[pelicula] + nota;
    cantVotos[pelicula]++;
    totalVotos++;
    return true;
}

// Saca el nodo de la fila Y de la columna, y despues lo borra de memoria
bool MatrizDispersa::eliminarVoto(int usuario, int pelicula) {
    if (usuario < 1 || usuario > MAX_USUARIOS)    return false;
    if (pelicula < 1 || pelicula > MAX_PELICULAS) return false;

    // Buscar en la fila guardando el anterior
    NodoVoto* anterior = NULL;
    NodoVoto* actual = filas[usuario];
    while (actual != NULL && actual->idPelicula < pelicula) {
        anterior = actual;
        actual = actual->sigFila;
    }
    if (actual == NULL || actual->idPelicula != pelicula) return false;  // no existia

    NodoVoto* borrar = actual;
    if (anterior == NULL) filas[usuario] = borrar->sigFila;
    else                  anterior->sigFila = borrar->sigFila;

    // Buscar ESE MISMO nodo en la columna para desenlazarlo tambien
    anterior = NULL;
    actual = columnas[pelicula];
    while (actual != borrar) {
        anterior = actual;
        actual = actual->sigColumna;
    }
    if (anterior == NULL) columnas[pelicula] = borrar->sigColumna;
    else                  anterior->sigColumna = borrar->sigColumna;

    sumaNotas[pelicula] = sumaNotas[pelicula] - borrar->nota;
    cantVotos[pelicula]--;
    totalVotos--;
    delete borrar;
    return true;
}

// Devuelve la nota del usuario a la pelicula (0 si no la califico)
int MatrizDispersa::obtenerCalificacion(int usuario, int pelicula) {
    if (usuario < 1 || usuario > MAX_USUARIOS)    return 0;
    if (pelicula < 1 || pelicula > MAX_PELICULAS) return 0;
    NodoVoto* voto = buscarVoto(usuario, pelicula);
    if (voto == NULL) return 0;
    return voto->nota;
}

// Promedio = suma de notas / cantidad de votos (ya estan acumulados)
double MatrizDispersa::promedioPelicula(int idPelicula) {
    if (idPelicula < 1 || idPelicula > MAX_PELICULAS) return 0;
    if (cantVotos[idPelicula] == 0) return 0;
    return (double)sumaNotas[idPelicula] / cantVotos[idPelicula];
}

int MatrizDispersa::cantidadVotos(int idPelicula) {
    if (idPelicula < 1 || idPelicula > MAX_PELICULAS) return 0;
    return cantVotos[idPelicula];
}

int MatrizDispersa::total() {
    return totalVotos;
}

// Borra todos los votos de un usuario (toda su fila)
void MatrizDispersa::eliminarVotosDeUsuario(int usuario) {
    if (usuario < 1 || usuario > MAX_USUARIOS) return;
    while (filas[usuario] != NULL)
        eliminarVoto(usuario, filas[usuario]->idPelicula);
}

// Borra todos los votos de una pelicula (toda su columna)
void MatrizDispersa::eliminarVotosDePelicula(int pelicula) {
    if (pelicula < 1 || pelicula > MAX_PELICULAS) return;
    while (columnas[pelicula] != NULL)
        eliminarVoto(columnas[pelicula]->idUsuario, pelicula);
}

//===========================================================================
// PILA HISTORIAL (LIFO)
//===========================================================================
PilaHistorial::PilaHistorial() {
    tope = NULL;
    cantidad = 0;
}

PilaHistorial::~PilaHistorial() {
    while (tope != NULL) {
        NodoPila* borrar = tope;
        tope = tope->siguiente;
        delete borrar;
    }
}

// push: el nuevo nodo apunta al tope actual y pasa a ser el tope
void PilaHistorial::push(int idPelicula, string texto) {
    NodoPila* nuevo = new NodoPila(idPelicula, texto);
    nuevo->siguiente = tope;
    tope = nuevo;
    cantidad++;
}

// pop: quita el tope y devuelve su texto
string PilaHistorial::pop() {
    if (tope == NULL) return "";
    NodoPila* borrar = tope;
    string texto = borrar->texto;
    tope = tope->siguiente;
    delete borrar;
    cantidad--;
    return texto;
}

string PilaHistorial::mostrar() {
    if (tope == NULL) return "(historial vacio)\n";
    string resultado = "";
    for (NodoPila* actual = tope; actual != NULL; actual = actual->siguiente)
        resultado = resultado + actual->texto + "\n";
    return resultado;
}

bool PilaHistorial::estaVacia() {
    return tope == NULL;
}

//===========================================================================
// COLA PENDIENTES (FIFO)
//===========================================================================
ColaPendientes::ColaPendientes() {
    frente = NULL;
    ultimo = NULL;
    cantidad = 0;
}

ColaPendientes::~ColaPendientes() {
    while (frente != NULL) {
        NodoCola* borrar = frente;
        frente = frente->siguiente;
        delete borrar;
    }
}

// encolar: agrega al ultimo (si la pelicula ya esta pendiente, no la repite)
bool ColaPendientes::encolar(int idPelicula, string texto) {
    for (NodoCola* actual = frente; actual != NULL; actual = actual->siguiente)
        if (actual->idPelicula == idPelicula) return false;

    NodoCola* nuevo = new NodoCola(idPelicula, texto);
    if (frente == NULL) {            // cola vacia: es el primero y el ultimo
        frente = nuevo;
        ultimo = nuevo;
    } else {
        ultimo->siguiente = nuevo;
        ultimo = nuevo;
    }
    cantidad++;
    return true;
}

// desencolar: saca el del frente. Devuelve su id y deja su texto en "texto"
int ColaPendientes::desencolar(string &texto) {
    if (frente == NULL) return -1;
    NodoCola* borrar = frente;
    int id = borrar->idPelicula;
    texto = borrar->texto;
    frente = frente->siguiente;
    if (frente == NULL) ultimo = NULL;   // la cola quedo vacia
    delete borrar;
    cantidad--;
    return id;
}

string ColaPendientes::mostrar() {
    if (frente == NULL) return "(no hay pendientes)\n";
    string resultado = "";
    for (NodoCola* actual = frente; actual != NULL; actual = actual->siguiente)
        resultado = resultado + actual->texto + "\n";
    return resultado;
}

bool ColaPendientes::estaVacia() {
    return frente == NULL;
}
