//---------------------------------------------------------------------------
#pragma hdrstop
#include <cctype>
#include "Modelo.h"
#include "Estructuras.h"
#include "CatalogoPeliculas.h"
#pragma package(smart_init)

//===========================================================================
// FUNCIONES DE AYUDA
//===========================================================================
// Convierte un entero a texto (ejemplo: 25 -> "25")
string numeroATexto(int n) {
    if (n == 0) return "0";
    bool negativo = (n < 0);
    if (negativo) n = -n;
    string resultado = "";
    while (n > 0) {
        char digito = (char)('0' + n % 10);
        resultado = string(1, digito) + resultado;   // el digito va al inicio
        n = n / 10;
    }
    if (negativo) resultado = "-" + resultado;
    return resultado;
}

// Convierte un double a texto con 2 decimales (ejemplo: 3.5 -> "3.50")
string decimalATexto(double valor) {
    int centesimas = (int)(valor * 100 + 0.5);   // redondeo
    int entero = centesimas / 100;
    int decimales = centesimas % 100;
    string texto = numeroATexto(entero) + ".";
    if (decimales < 10) texto = texto + "0";
    return texto + numeroATexto(decimales);
}

// Pasa un texto a minusculas para comparar sin importar mayusculas
static string aMinusculas(string texto) {
    for (int i = 0; i < (int)texto.length(); i++)
        texto[i] = (char)tolower((unsigned char)texto[i]);
    return texto;
}

//===========================================================================
// PELICULA
//===========================================================================
Pelicula::Pelicula(int id, string nombre, int anio, string genero, string actorPrincipal) {
    this->id = id;
    this->nombre = nombre;
    this->anio = anio;
    this->genero = genero;
    this->actorPrincipal = actorPrincipal;
    siguiente = NULL;
}

string Pelicula::mostrar() {
    return numeroATexto(id) + " - " + nombre + " (" + numeroATexto(anio) + ") - [" +
           genero + "] - " + actorPrincipal;
}

// Sirve para filtrar el catalogo: "Todos" deja pasar cualquier pelicula
bool Pelicula::esDeGenero(string g) {
    if (g == "Todos") return true;
    return genero == g;
}

// true si "texto" aparece al INICIO de alguna palabra de "campo".
// Ejemplo: "ma" aparece al inicio de "Matrix" y de "Mad Max", pero no dentro de "Drama".
static bool empiezaPalabra(string campo, string texto) {
    campo = aMinusculas(campo);
    string::size_type pos = campo.find(texto);
    while (pos != string::npos) {
        if (pos == 0 || !isalnum((unsigned char)campo[pos - 1])) return true;
        pos = campo.find(texto, pos + 1);
    }
    return false;
}

// Buscador: la pelicula coincide si el texto es el inicio (o todo) de una palabra
// de su nombre, su genero o su actor, o el inicio de su anio.
bool Pelicula::coincideConTexto(string texto) {
    texto = aMinusculas(texto);
    if (texto == "") return true;                         // sin texto, entran todas
    if (empiezaPalabra(nombre, texto)) return true;
    if (empiezaPalabra(genero, texto)) return true;
    if (empiezaPalabra(actorPrincipal, texto)) return true;
    if (numeroATexto(anio).find(texto) == 0) return true; // el anio empieza con el texto
    return false;
}

//===========================================================================
// LISTA DE PELICULAS (simple)
//===========================================================================
ListaPeliculas::ListaPeliculas() {
    cabeza = NULL;
    cantidad = 0;
}

ListaPeliculas::~ListaPeliculas() {
    while (cabeza != NULL) {
        Pelicula* borrar = cabeza;
        cabeza = cabeza->siguiente;
        delete borrar;
    }
}

// registrar: agrega al final de la lista; rechaza ID repetido o fuera de rango
bool ListaPeliculas::registrar(int id, string nombre, int anio, string genero, string actorPrincipal) {
    if (id < 1 || id > MAX_PELICULAS) return false;
    if (buscarPorId(id) != NULL) return false;           // ID duplicado

    Pelicula* nueva = new Pelicula(id, nombre, anio, genero, actorPrincipal);
    if (cabeza == NULL) {
        cabeza = nueva;                                   // lista vacia
    } else {
        Pelicula* ultima = cabeza;
        while (ultima->siguiente != NULL)                 // buscar el ultimo nodo
            ultima = ultima->siguiente;
        ultima->siguiente = nueva;
    }
    cantidad++;
    return true;
}

// Catalogo inicial: 15 peliculas populares (genero y actor en minusculas/sin tildes)
void ListaPeliculas::precargarPopulares() {
    registrar(1,  "El Padrino",                   1972, "Drama",           "Marlon Brando");
    registrar(2,  "Titanic",                      1997, "Romance",         "Leonardo DiCaprio");
    registrar(3,  "Volver al Futuro",             1985, "Ciencia ficcion", "Michael J. Fox");
    registrar(4,  "El Rey Leon",                  1994, "Animacion",       "Matthew Broderick");
    registrar(5,  "Matrix",                       1999, "Ciencia ficcion", "Keanu Reeves");
    registrar(6,  "Gladiador",                    2000, "Accion",          "Russell Crowe");
    registrar(7,  "Forrest Gump",                 1994, "Drama",           "Tom Hanks");
    registrar(8,  "Jurassic Park",                1993, "Aventura",        "Sam Neill");
    registrar(9,  "El Origen",                    2010, "Ciencia ficcion", "Leonardo DiCaprio");
    registrar(10, "Los Vengadores",               2012, "Accion",          "Robert Downey Jr.");
    registrar(11, "Toy Story",                    1995, "Animacion",       "Tom Hanks");
    registrar(12, "El Senor de los Anillos",      2001, "Fantasia",        "Elijah Wood");
    registrar(13, "Piratas del Caribe",           2003, "Aventura",        "Johnny Depp");
    registrar(14, "El Silencio de los Inocentes", 1991, "Suspenso",        "Jodie Foster");
    registrar(15, "Mi Pobre Angelito",            1990, "Comedia",         "Macaulay Culkin");
}

// Carga el resto del catalogo (ids 16 a 2000) desde la tabla CATALOGO.
// Si una pelicula ya estaba cargada, registrar() la rechaza por ID repetido,
// asi que pulsar el boton varias veces no duplica nada.
int ListaPeliculas::precargarCatalogoCompleto() {
    int nuevas = 0;
    for (int i = 0; i < TOTAL_CATALOGO; i++) {
        const DatoPelicula& d = CATALOGO[i];
        if (registrar(d.id, d.nombre, d.anio, d.genero, d.actor)) nuevas++;
    }
    return nuevas;
}

// Busca el primer ID libre a partir de 2001 (reservado para peliculas nuevas)
int ListaPeliculas::siguienteId() {
    for (int id = PRIMER_ID_NUEVAS; id <= MAX_PELICULAS; id++)
        if (buscarPorId(id) == NULL) return id;
    return -1;   // ya no hay lugar
}

// Evita registrar dos veces la misma pelicula (mismo nombre y mismo anio)
bool ListaPeliculas::existe(string nombre, int anio) {
    string buscado = aMinusculas(nombre);
    for (Pelicula* p = cabeza; p != NULL; p = p->siguiente)
        if (p->anio == anio && aMinusculas(p->nombre) == buscado) return true;
    return false;
}

Pelicula* ListaPeliculas::buscarPorId(int id) {
    Pelicula* actual = cabeza;
    while (actual != NULL) {
        if (actual->id == id) return actual;
        actual = actual->siguiente;
    }
    return NULL;
}

// eliminar: guardamos el nodo anterior para poder "saltarnos" el que se borra
bool ListaPeliculas::eliminar(int id) {
    Pelicula* anterior = NULL;
    Pelicula* actual = cabeza;
    while (actual != NULL && actual->id != id) {
        anterior = actual;
        actual = actual->siguiente;
    }
    if (actual == NULL) return false;                     // no existia
    if (anterior == NULL) cabeza = actual->siguiente;     // era el primero
    else                  anterior->siguiente = actual->siguiente;
    delete actual;
    cantidad--;
    return true;
}

Pelicula* ListaPeliculas::obtenerCabeza() { return cabeza; }
int ListaPeliculas::total() { return cantidad; }

//===========================================================================
// USUARIO
//===========================================================================
Usuario::Usuario(int id, string nombre, string descripcion) {
    this->id = id;
    this->nombre = nombre;
    this->descripcion = descripcion;
    siguiente = NULL;
    anterior = NULL;
}

string Usuario::mostrar() {
    return "ID: " + numeroATexto(id) + " | " + nombre + " | Gustos: " + descripcion;
}

//===========================================================================
// LISTA DE USUARIOS (doblemente enlazada)
//===========================================================================
ListaUsuarios::ListaUsuarios() {
    cabeza = NULL;
    cola = NULL;
    cantidad = 0;
}

ListaUsuarios::~ListaUsuarios() {
    while (cabeza != NULL) {
        Usuario* borrar = cabeza;
        cabeza = cabeza->siguiente;
        delete borrar;
    }
}

// registrar: agrega al final usando "cola" (no hace falta recorrer)
bool ListaUsuarios::registrar(int id, string nombre, string descripcion) {
    if (id < 1 || id > MAX_USUARIOS) return false;
    if (buscarPorId(id) != NULL) return false;            // ID duplicado

    Usuario* nuevo = new Usuario(id, nombre, descripcion);
    if (cabeza == NULL) {                                 // lista vacia
        cabeza = nuevo;
        cola = nuevo;
    } else {
        cola->siguiente = nuevo;                          // el ultimo apunta al nuevo
        nuevo->anterior = cola;                           // el nuevo apunta hacia atras
        cola = nuevo;
    }
    cantidad++;
    return true;
}

Usuario* ListaUsuarios::buscarPorId(int id) {
    Usuario* actual = cabeza;
    while (actual != NULL) {
        if (actual->id == id) return actual;
        actual = actual->siguiente;
    }
    return NULL;
}

// buscarPorNombre: devuelve una linea por cada usuario cuyo nombre contenga el texto.
// Si el texto es el nombre completo tambien coincide (busqueda exacta).
string ListaUsuarios::buscarPorNombre(string texto) {
    string buscado = aMinusculas(texto);
    string resultado = "";
    Usuario* actual = cabeza;
    while (actual != NULL) {
        if (aMinusculas(actual->nombre).find(buscado) != string::npos)
            resultado = resultado + actual->mostrar() + "\n";
        actual = actual->siguiente;
    }
    return resultado;
}

// eliminar: se reconectan los vecinos usando siguiente y anterior
bool ListaUsuarios::eliminar(int id) {
    Usuario* borrar = buscarPorId(id);
    if (borrar == NULL) return false;

    if (borrar->anterior != NULL) borrar->anterior->siguiente = borrar->siguiente;
    else                          cabeza = borrar->siguiente;      // era el primero

    if (borrar->siguiente != NULL) borrar->siguiente->anterior = borrar->anterior;
    else                           cola = borrar->anterior;        // era el ultimo

    delete borrar;
    cantidad--;
    return true;
}

int ListaUsuarios::total() { return cantidad; }

// listarTodos: una linea por usuario, con su ID y sus gustos
string ListaUsuarios::listarTodos() {
    if (cabeza == NULL) return "(no hay usuarios registrados)\n";
    string resultado = "";
    for (Usuario* actual = cabeza; actual != NULL; actual = actual->siguiente)
        resultado = resultado + actual->mostrar() + "\n";
    return resultado;
}

// editarGustos: cambia la descripcion del usuario (no hace falta volver a registrarlo)
bool ListaUsuarios::editarGustos(int id, string nuevosGustos) {
    Usuario* usuario = buscarPorId(id);
    if (usuario == NULL) return false;
    usuario->descripcion = nuevosGustos;
    return true;
}

//===========================================================================
// RECOMENDADOR
// Puntaje de cada pelicula que el usuario NO ha calificado:
//    +2 si su genero aparece en los gustos del usuario
//    +3 si su actor principal aparece en los gustos del usuario
// Gana la de mayor puntaje; si empatan, la de mejor promedio.
//===========================================================================
Recomendador::Recomendador(ListaUsuarios& u, ListaPeliculas& p, MatrizDispersa& m)
    : usuarios(u), peliculas(p), matriz(m) {
}

string Recomendador::recomendar(int idUsuario) {
    Usuario* usuario = usuarios.buscarPorId(idUsuario);
    if (usuario == NULL) return "El usuario no existe.";

    string gustos = aMinusculas(usuario->descripcion);
    Pelicula* mejor = NULL;
    int    mejorPuntaje = -1;
    double mejorPromedio = -1;
    bool coincideGenero = false;
    bool coincideActor = false;

    for (Pelicula* p = peliculas.obtenerCabeza(); p != NULL; p = p->siguiente) {
        // Excluir las peliculas que el usuario ya califico
        if (matriz.obtenerCalificacion(idUsuario, p->id) != 0) continue;

        int puntaje = 0;
        bool generoOk = (gustos.find(aMinusculas(p->genero)) != string::npos);
        bool actorOk  = (gustos.find(aMinusculas(p->actorPrincipal)) != string::npos);
        if (generoOk) puntaje = puntaje + 2;
        if (actorOk)  puntaje = puntaje + 3;

        double promedio = matriz.promedioPelicula(p->id);
        if (puntaje > mejorPuntaje || (puntaje == mejorPuntaje && promedio > mejorPromedio)) {
            mejor = p;
            mejorPuntaje = puntaje;
            mejorPromedio = promedio;
            coincideGenero = generoOk;
            coincideActor = actorOk;
        }
    }

    if (mejor == NULL)
        return "Ya calificaste todas las peliculas del catalogo.";

    string texto = "Para " + usuario->nombre + " recomendamos: " + mejor->nombre +
                   " (" + numeroATexto(mejor->anio) + ") - " + mejor->genero + ".";
    if (coincideGenero) texto = texto + " Coincide con tu gusto por " + mejor->genero + ".";
    if (coincideActor)  texto = texto + " Sale tu actor favorito: " + mejor->actorPrincipal + ".";
    if (mejorPuntaje == 0)
        texto = texto + " No coincidio con tus gustos, es la mejor valorada que aun no calificaste.";
    return texto;
}
