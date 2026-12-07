//---------------------------------------------------------------------------
// NuevaPelicula.h  -  Ventana para registrar una pelicula nueva
// Pide: nombre, anio, genero y actor principal. El ID lo asigna el sistema.
//---------------------------------------------------------------------------
#ifndef NuevaPeliculaH
#define NuevaPeliculaH
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <string>
//---------------------------------------------------------------------------
class TFormNuevaPelicula : public TForm
{
__published:    // Componentes (nombres exactos)
    TLabel    *lblNombreNueva;
    TLabel    *lblAnioNueva;
    TLabel    *lblGeneroNueva;
    TLabel    *lblActorNueva;
    TEdit     *edNombrePelicula;
    TEdit     *edAnioPelicula;
    TComboBox *cbGeneroNueva;
    TEdit     *edActorPelicula;
    TButton   *btnGuardarPelicula;
    TButton   *btnCancelarPelicula;

    void __fastcall btnGuardarPeliculaClick(TObject *Sender);

public:
    // Datos que el formulario principal lee cuando el usuario pulsa Guardar
    std::string nombre;
    int         anio;
    std::string genero;
    std::string actor;

    __fastcall TFormNuevaPelicula(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TFormNuevaPelicula *FormNuevaPelicula;
//---------------------------------------------------------------------------
#endif
