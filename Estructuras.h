//---------------------------------------------------------------------------
// Estructuras.h  -  MODULO 2: Matriz Dispersa, Pila (historial) y Cola (pendientes)
//---------------------------------------------------------------------------
#ifndef EstructurasH
#define EstructurasH
#include <string>
using namespace std;

const int MAX_USUARIOS  = 5000;   // limite de usuarios de la plataforma
const int MAX_PELICULAS = 2500;   // 2000 del catalogo + 500 lugares para registrar mas

//===========================================================================
// MATRIZ DISPERSA
// Una matriz normal de 5000 x 2000 tendria 10 millones de celdas y casi todas
// en 0 (pelicula no vista). Aqui solo guardamos los votos distintos de 0.
// Cada voto es un NODO que esta enlazado en dos listas:
//   - la FILA del usuario      (sus peliculas votadas, ordenadas por idPelicula)
//   - la COLUMNA de la pelicula (sus votantes, ordenados por idUsuario)
//===========================================================================
class NodoVoto {
public:
    int idUsuario;
    int idPelicula;
    int nota;                    // 1 a 5
    NodoVoto* sigFila;           // siguiente voto del MISMO usuario
    NodoVoto* sigColumna;        // siguiente voto de la MISMA pelicula

    NodoVoto(int u, int p, int n) {
        idUsuario = u;  idPelicula = p;  nota = n;
        sigFila = NULL; sigColumna = NULL;
    }
};

class MatrizDispersa {
private:
    NodoVoto* filas[MAX_USUARIOS + 1];      // primer voto de cada usuario (indice = id)
    NodoVoto* columnas[MAX_PELICULAS + 1];  // primer voto de cada pelicula (indice = id)
    long sumaNotas[MAX_PELICULAS + 1];      // suma de notas de cada pelicula
    int  cantVotos[MAX_PELICULAS + 1];      // cuantos votos tiene cada pelicula
    int  totalVotos;

    NodoVoto* buscarVoto(int usuario, int pelicula);
    bool eliminarVoto(int usuario, int pelicula);

    // Prohibimos copiar la matriz (por los punteros)
    MatrizDispersa(const MatrizDispersa&);
    MatrizDispersa& operator=(const MatrizDispersa&);

public:
    MatrizDispersa();
    ~MatrizDispersa();

    // Inserta o actualiza el voto. Si nota es 0, elimina el voto.
    bool   votar(int usuario, int pelicula, int nota);
    int    obtenerCalificacion(int usuario, int pelicula);  // 0 = no vista
    double promedioPelicula(int idPelicula);                // 0 si no hay votos
    int    cantidadVotos(int idPelicula);
    int    total();

    void   eliminarVotosDeUsuario(int usuario);     // al borrar un usuario
    void   eliminarVotosDePelicula(int pelicula);   // al borrar una pelicula
};

//===========================================================================
// PILA (LIFO) - historial de las ultimas peliculas calificadas
//===========================================================================
class NodoPila {
public:
    int idPelicula;
    string texto;
    NodoPila* siguiente;
    NodoPila(int id, string t) { idPelicula = id; texto = t; siguiente = NULL; }
};

class PilaHistorial {
private:
    NodoPila* tope;       // el ultimo que entro
    int cantidad;
public:
    PilaHistorial();
    ~PilaHistorial();
    void   push(int idPelicula, string texto);   // apila
    string pop();                                // desapila y devuelve el texto ("" si esta vacia)
    string mostrar();                            // del mas reciente al mas antiguo
    bool   estaVacia();
};

//===========================================================================
// COLA (FIFO) - peliculas pendientes por ver
//===========================================================================
class NodoCola {
public:
    int idPelicula;
    string texto;
    NodoCola* siguiente;
    NodoCola(int id, string t) { idPelicula = id; texto = t; siguiente = NULL; }
};

class ColaPendientes {
private:
    NodoCola* frente;     // el primero en salir
    NodoCola* ultimo;      // el ultimo en entrar
    int cantidad;
public:
    ColaPendientes();
    ~ColaPendientes();
    bool   encolar(int idPelicula, string texto);   // false si ya estaba en la cola
    int    desencolar(string &texto);               // devuelve el id (-1 si esta vacia)
    string mostrar();                               // del primero al ultimo
    bool   estaVacia();
};
#endif
