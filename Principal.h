//---------------------------------------------------------------------------
// Principal.h  -  MODULO 3: Interfaz VCL (solo pantalla; la logica esta en las clases)
//---------------------------------------------------------------------------
#ifndef PrincipalH
#define PrincipalH
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Forms.hpp>

#include "Modelo.h"
#include "Estructuras.h"
//---------------------------------------------------------------------------
class TFormPrincipal : public TForm
{
__published:    // Componentes: los nombres deben ser EXACTAMENTE estos
    // --- Titulo ---
    TPanel    *pnlTitulo;
    // --- Usuarios ---
    TLabel    *lblIdUsuario;
    TLabel    *lblNombre;
    TLabel    *lblDescripcion;
    TLabel    *lblBuscar;
    TEdit     *edIdUsuario;
    TEdit     *edNombreUsuario;
    TEdit     *edDescripcion;
    TEdit     *edBuscarNombre;
    TButton   *btnRegistrarUsuario;
    TButton   *btnEliminarUsuario;
    TButton   *btnBuscarUsuario;
    TButton   *btnVerUsuarios;
    TButton   *btnEditarGustos;
    // --- Peliculas y votos ---
    TLabel    *lblPelicula;
    TLabel    *lblNota;
    TComboBox *cbPelicula;
    TComboBox *cbNota;
    TButton   *btnVotar;
    TButton   *btnPromedio;
    TButton   *btnMiNota;
    TButton   *btnEliminarPelicula;
    // --- Recomendacion, cola y pila ---
    TButton   *btnRecomendar;
    TButton   *btnAgregarPendiente;
    TButton   *btnVerPendientes;
    TButton   *btnSiguientePendiente;
    TButton   *btnVerHistorial;
    TButton   *btnQuitarHistorial;
    // --- Buscador, genero y catalogo ---
    TLabel    *lblBuscarPelicula;
    TLabel    *lblGenero;
    TEdit     *edBuscarPelicula;
    TComboBox *cbGenero;
    TButton   *btnNuevaPelicula;
    TButton   *btnCargarPeliculas;
    TLabel    *lblCatalogo;
    TListBox  *lbCatalogo;
    // --- Resultados ---
    TLabel    *lblSalida;
    TButton   *btnLimpiarResultados;
    TListBox  *lbSalida;

    // Eventos
    void __fastcall FormCreate(TObject *Sender);
    void __fastcall btnRegistrarUsuarioClick(TObject *Sender);
    void __fastcall btnEliminarUsuarioClick(TObject *Sender);
    void __fastcall btnBuscarUsuarioClick(TObject *Sender);
    void __fastcall btnVotarClick(TObject *Sender);
    void __fastcall btnPromedioClick(TObject *Sender);
    void __fastcall btnMiNotaClick(TObject *Sender);
    void __fastcall btnEliminarPeliculaClick(TObject *Sender);
    void __fastcall btnRecomendarClick(TObject *Sender);
    void __fastcall btnAgregarPendienteClick(TObject *Sender);
    void __fastcall btnVerPendientesClick(TObject *Sender);
    void __fastcall btnSiguientePendienteClick(TObject *Sender);
    void __fastcall btnVerHistorialClick(TObject *Sender);
    void __fastcall btnQuitarHistorialClick(TObject *Sender);
    void __fastcall btnVerUsuariosClick(TObject *Sender);
    void __fastcall btnEditarGustosClick(TObject *Sender);
    void __fastcall edBuscarPeliculaChange(TObject *Sender);
    void __fastcall btnNuevaPeliculaClick(TObject *Sender);
    void __fastcall cbGeneroChange(TObject *Sender);
    void __fastcall btnCargarPeliculasClick(TObject *Sender);
    void __fastcall btnLimpiarResultadosClick(TObject *Sender);

private:
    // Objetos del sistema (el orden importa: el Recomendador usa a los demas)
    ListaPeliculas peliculas;
    ListaUsuarios  usuarios;
    MatrizDispersa matriz;
    PilaHistorial  historial;
    ColaPendientes pendientes;
    Recomendador   recomendador;

    // Funciones de ayuda de la pantalla
    void Mostrar(const std::string& texto);   // agrega texto a lbSalida
    void ActualizarCatalogo();                // llena lbCatalogo y cbPelicula (respeta genero y buscador)
    int  IdPeliculaElegida();                 // id de la pelicula elegida en cbPelicula
    void AplicarEstilo();                     // colores, titulo y emojis

public:
    __fastcall TFormPrincipal(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TFormPrincipal *FormPrincipal;
//---------------------------------------------------------------------------
#endif
