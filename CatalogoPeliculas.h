//---------------------------------------------------------------------------
// CatalogoPeliculas.h  -  Catalogo grande de peliculas (ids 16 a 2000)
// Es solo una TABLA de datos: Modelo.cpp la recorre y registra cada pelicula.
//---------------------------------------------------------------------------
#ifndef CatalogoPeliculasH
#define CatalogoPeliculasH

struct DatoPelicula {
    int id;
    const char* nombre;
    int anio;
    const char* genero;
    const char* actor;
};

extern const DatoPelicula CATALOGO[];     // la tabla
extern const int TOTAL_CATALOGO;          // cuantas filas tiene
#endif
