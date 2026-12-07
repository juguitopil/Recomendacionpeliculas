//---------------------------------------------------------------------------
// Modelo.h  -  MODULO 1: Catalogo de peliculas, usuarios y reglas de recomendacion
//---------------------------------------------------------------------------
#ifndef ModeloH
#define ModeloH
#include <string>
using namespace std;

class MatrizDispersa;   // se define en Estructuras.h (aviso al compilador)

// Funciones de ayuda para convertir numeros a texto
string numeroATexto(int n);
string decimalATexto(double valor);   // 2 decimales, por ejemplo "3.50"

//===========================================================================
// PELICULA y LISTA ENLAZADA SIMPLE
//===========================================================================
class Pelicula {
public:
    int    id;
    string nombre;
    int    anio;
    string genero;
    string actorPrincipal;
    Pelicula* siguiente;      // puntero al siguiente nodo

    Pelicula(int id, string nombre, int anio, string genero, string actorPrincipal);
    string mostrar();         // "id - nombre (anio) - [genero] - actor"
    bool esDeGenero(string g);   // true si g es "Todos" o es el genero de la pelicula
    bool coincideConTexto(string texto);   // buscador: nombre, genero, actor o anio (tambien por inicial)
};

const int PRIMER_ID_NUEVAS = 2001;   // las peliculas que registre el usuario empiezan en 2001

class ListaPeliculas {
private:
    Pelicula* cabeza;
    int cantidad;

    ListaPeliculas(const ListaPeliculas&);              // sin copias
    ListaPeliculas& operator=(const ListaPeliculas&);
public:
    ListaPeliculas();
    ~ListaPeliculas();
    bool registrar(int id, string nombre, int anio, string genero, string actorPrincipal);
    void precargarPopulares();            // carga ~15 peliculas conocidas
    int  precargarCatalogoCompleto();     // carga el resto del catalogo (hasta 2000); devuelve cuantas eran nuevas
    int  siguienteId();                   // primer ID libre para una pelicula nueva (-1 si esta lleno)
    bool existe(string nombre, int anio); // true si ya hay una pelicula con ese nombre y anio
    Pelicula* buscarPorId(int id);        // NULL si no existe
    bool eliminar(int id);
    Pelicula* obtenerCabeza();            // para recorrer la lista
    int total();
};

//===========================================================================
// USUARIO y LISTA DOBLEMENTE ENLAZADA
//===========================================================================
class Usuario {
public:
    int    id;
    string nombre;
    string descripcion;       // gustos del usuario (texto libre)
    Usuario* siguiente;
    Usuario* anterior;

    Usuario(int id, string nombre, string descripcion);
    string mostrar();         // "ID: x | nombre | Gustos: descripcion"
};

class ListaUsuarios {
private:
    Usuario* cabeza;
    Usuario* cola;
    int cantidad;

    ListaUsuarios(const ListaUsuarios&);                // sin copias
    ListaUsuarios& operator=(const ListaUsuarios&);
public:
    ListaUsuarios();
    ~ListaUsuarios();
    bool registrar(int id, string nombre, string descripcion);
    Usuario* buscarPorId(int id);                 // NULL si no existe
    string buscarPorNombre(string texto);         // coincidencia parcial o exacta; "" si no hay
    string listarTodos();                         // todos los usuarios con ID y gustos
    bool editarGustos(int id, string nuevosGustos);   // cambia la descripcion sin volver a registrar
    bool eliminar(int id);
    int total();
};

//===========================================================================
// RECOMENDADOR: cruza los gustos del usuario con el catalogo
//===========================================================================
class Recomendador {
private:
    ListaUsuarios&  usuarios;
    ListaPeliculas& peliculas;
    MatrizDispersa& matriz;
public:
    Recomendador(ListaUsuarios& u, ListaPeliculas& p, MatrizDispersa& m);
    string recomendar(int idUsuario);    // texto con la recomendacion
};
#endif
