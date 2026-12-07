//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop
#include "Principal.h"
#include "NuevaPelicula.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFormPrincipal *FormPrincipal;

//---------------------------------------------------------------------------
// Conversiones: las clases usan string; los controles VCL usan UnicodeString
//---------------------------------------------------------------------------
static UnicodeString ATexto(const std::string& s) {
    return UnicodeString(s.c_str());
}

static std::string AString(const UnicodeString& u) {
    AnsiString a = u;
    return std::string(a.c_str());
}

//---------------------------------------------------------------------------
// El Recomendador necesita las otras tres listas, por eso se crea aqui
//---------------------------------------------------------------------------
__fastcall TFormPrincipal::TFormPrincipal(TComponent* Owner)
    : TForm(Owner), recomendador(usuarios, peliculas, matriz)
{
}

//---------------------------------------------------------------------------
// Funciones de ayuda
//---------------------------------------------------------------------------
// Agrega texto (puede tener varias lineas) al ListBox de resultados
void TFormPrincipal::Mostrar(const std::string& texto)
{
    TStringList* lineas = new TStringList;
    lineas->Text = ATexto(texto);
    lbSalida->Items->AddStrings(lineas);
    delete lineas;
    lbSalida->ItemIndex = lbSalida->Items->Count - 1;   // baja hasta el ultimo mensaje
}

// Vuelve a llenar el catalogo y el combo de peliculas.
// Solo entran las que cumplen DOS filtros a la vez:
//   - el genero elegido en cbGenero ("Todos" = cualquiera)
//   - el texto escrito en edBuscarPelicula (nombre, genero, anio, actor o inicial)
void TFormPrincipal::ActualizarCatalogo()
{
    std::string genero = AString(cbGenero->Text);
    if (genero == "") genero = "Todos";
    std::string texto = AString(Trim(edBuscarPelicula->Text));

    lbCatalogo->Items->BeginUpdate();       // evita parpadeo mientras se llena
    cbPelicula->Items->BeginUpdate();
    lbCatalogo->Items->Clear();
    cbPelicula->Items->Clear();
    int mostradas = 0;
    for (Pelicula* p = peliculas.obtenerCabeza(); p != NULL; p = p->siguiente) {
        if (!p->esDeGenero(genero)) continue;          // otro genero
        if (!p->coincideConTexto(texto)) continue;     // no coincide con la busqueda
        lbCatalogo->Items->Add(ATexto(p->mostrar()));
        cbPelicula->Items->Add(IntToStr(p->id) + " - " + ATexto(p->nombre));
        mostradas++;
    }
    lbCatalogo->Items->EndUpdate();
    cbPelicula->Items->EndUpdate();
    if (cbPelicula->Items->Count > 0) cbPelicula->ItemIndex = 0;

    lblCatalogo->Caption = "Catalogo - " + ATexto(genero) + ": " +
                           IntToStr(mostradas) + " peliculas";
}

// Cada item del combo es "id - nombre"; sacamos el numero antes del primer espacio
int TFormPrincipal::IdPeliculaElegida()
{
    if (cbPelicula->ItemIndex < 0) return -1;
    UnicodeString item = cbPelicula->Items->Strings[cbPelicula->ItemIndex];
    return StrToIntDef(item.SubString(1, item.Pos(" ") - 1), -1);
}

//---------------------------------------------------------------------------
// ESTILO: colores, titulo y emojis (todo el "maquillaje" esta aqui)
// Los colores se escriben con RGB(rojo, verde, azul), cada uno de 0 a 255.
// Los emojis se escriben con su codigo Unicode, por ejemplo \U0001F3AC = clapperboard
//---------------------------------------------------------------------------
void TFormPrincipal::AplicarEstilo()
{
    TColor colorFondo  = (TColor)RGB(24, 24, 38);      // azul muy oscuro
    TColor colorTexto  = (TColor)RGB(230, 230, 240);   // blanco suave
    TColor colorTitulo = (TColor)RGB(120, 40, 160);    // morado
    TColor colorDorado = (TColor)RGB(255, 215, 0);     // dorado

    // Fondo de la ventana
    Color = colorFondo;

    // Titulo
    pnlTitulo->ParentBackground = false;
    pnlTitulo->Color = colorTitulo;
    pnlTitulo->Font->Color = colorDorado;
    pnlTitulo->Font->Size = 18;
    pnlTitulo->Font->Style = TFontStyles() << fsBold;
    pnlTitulo->Caption = L"\U0001F3AC  Sistema de Recomendacion de Peliculas  \U0001F37F";

    // Todas las etiquetas (TLabel) con letra clara
    for (int i = 0; i < ControlCount; i++) {
        TLabel* etiqueta = dynamic_cast<TLabel*>(Controls[i]);
        if (etiqueta != NULL) etiqueta->Font->Color = colorTexto;
    }

    // Listas: catalogo en gris azulado, resultados tipo "consola"
    lbCatalogo->Color = (TColor)RGB(40, 40, 62);
    lbCatalogo->Font->Color = colorTexto;
    lbSalida->Color = (TColor)RGB(14, 14, 24);
    lbSalida->Font->Color = (TColor)RGB(144, 238, 144);   // verde claro

    // Emojis en los botones
    btnRegistrarUsuario->Caption   = L"\U0001F464 Registrar usuario";
    btnEliminarUsuario->Caption    = L"\U0001F5D1 Eliminar usuario";
    btnBuscarUsuario->Caption      = L"\U0001F50D Buscar";
    btnVerUsuarios->Caption        = L"\U0001F465 Ver usuarios";
    btnEditarGustos->Caption       = L"\u270F Editar gustos";
    lblBuscarPelicula->Caption     = L"\U0001F50D Buscar pelicula (nombre, genero, anio, actor):";
    btnNuevaPelicula->Caption      = L"\u2795 Registrar pelicula";
    btnVotar->Caption              = L"\u2B50 Votar";
    btnPromedio->Caption           = L"\U0001F4CA Promedio";
    btnMiNota->Caption             = L"\U0001F4DD Ver su nota";
    btnEliminarPelicula->Caption   = L"\U0001F5D1 Eliminar peli";
    btnRecomendar->Caption         = L"\U0001F3AF Recomendar";
    btnAgregarPendiente->Caption   = L"\u23F3 Agregar pendiente";
    btnVerPendientes->Caption      = L"\U0001F4CB Ver pendientes";
    btnSiguientePendiente->Caption = L"\u25B6 Siguiente pendiente";
    btnVerHistorial->Caption       = L"\U0001F4DC Ver historial";
    btnQuitarHistorial->Caption    = L"\u21A9 Quitar del historial";
    btnCargarPeliculas->Caption    = L"\U0001F4E5 Cargar 2000 peliculas";
    btnLimpiarResultados->Caption  = L"\U0001F9F9 Limpiar resultados";
}

//---------------------------------------------------------------------------
// Al abrir el formulario: precarga catalogo, usuarios y votos de ejemplo
//---------------------------------------------------------------------------
void __fastcall TFormPrincipal::FormCreate(TObject *Sender)
{
    peliculas.precargarPopulares();

    usuarios.registrar(1, "Ana Torres",   "accion y ciencia ficcion, me gusta Keanu Reeves");
    usuarios.registrar(2, "Luis Perez",   "comedia y animacion");
    usuarios.registrar(3, "Maria Lopez",  "drama y romance, Leonardo DiCaprio");
    usuarios.registrar(4, "Carlos Rojas", "fantasia y aventura");

    matriz.votar(1, 5, 5);    // Ana califica Matrix con 5
    matriz.votar(1, 3, 4);    // Ana califica Volver al Futuro con 4
    matriz.votar(2, 11, 5);   // Luis califica Toy Story con 5
    matriz.votar(2, 5, 3);    // Luis califica Matrix con 3
    matriz.votar(3, 2, 5);    // Maria califica Titanic con 5

    cbGenero->ItemIndex = 0;      // "Todos"
    cbNota->ItemIndex = 5;
    ActualizarCatalogo();
    AplicarEstilo();
    Mostrar("Sistema listo: 15 peliculas y 4 usuarios de ejemplo.");
}

//---------------------------------------------------------------------------
// USUARIOS
//---------------------------------------------------------------------------
void __fastcall TFormPrincipal::btnRegistrarUsuarioClick(TObject *Sender)
{
    int id = StrToIntDef(edIdUsuario->Text, -1);
    std::string nombre = AString(Trim(edNombreUsuario->Text));
    std::string descripcion = AString(Trim(edDescripcion->Text));

    if (id < 1 || nombre == "" || descripcion == "") {
        Mostrar("Complete el ID, el nombre y los gustos del usuario.");
        return;
    }
    if (usuarios.registrar(id, nombre, descripcion))
        Mostrar("Usuario registrado: " + nombre);
    else
        Mostrar("No se pudo registrar: ID repetido o fuera del rango 1 a 5000.");
}

void __fastcall TFormPrincipal::btnEliminarUsuarioClick(TObject *Sender)
{
    int id = StrToIntDef(edIdUsuario->Text, -1);
    if (usuarios.eliminar(id)) {
        matriz.eliminarVotosDeUsuario(id);       // tambien se borran sus votos
        Mostrar("Usuario " + numeroATexto(id) + " eliminado junto con sus votos.");
    } else {
        Mostrar("No existe un usuario con ese ID.");
    }
}

void __fastcall TFormPrincipal::btnBuscarUsuarioClick(TObject *Sender)
{
    std::string texto = AString(Trim(edBuscarNombre->Text));
    if (texto == "") {
        Mostrar("Escriba el nombre (o parte del nombre) a buscar.");
        return;
    }
    std::string resultado = usuarios.buscarPorNombre(texto);
    if (resultado == "") Mostrar("No se encontro ningun usuario con ese nombre.");
    else                 Mostrar(resultado);
}

// Muestra todos los usuarios con su ID y sus gustos
void __fastcall TFormPrincipal::btnVerUsuariosClick(TObject *Sender)
{
    lbSalida->Items->Clear();
    Mostrar("--- Usuarios registrados (" + numeroATexto(usuarios.total()) + ") ---");
    Mostrar(usuarios.listarTodos());
}

// Editar gustos: escriba el ID del usuario.
//  - Con el cuadro de gustos VACIO: trae los gustos actuales para corregirlos.
//  - Con gustos escritos: reemplaza los gustos del usuario (sin volver a registrarlo).
void __fastcall TFormPrincipal::btnEditarGustosClick(TObject *Sender)
{
    int id = StrToIntDef(edIdUsuario->Text, -1);
    Usuario* usuario = usuarios.buscarPorId(id);
    if (usuario == NULL) {
        Mostrar("Escriba el ID de un usuario registrado.");
        return;
    }

    std::string nuevos = AString(Trim(edDescripcion->Text));
    if (nuevos == "") {
        edDescripcion->Text = ATexto(usuario->descripcion);   // trae los gustos actuales
        Mostrar("Gustos actuales de " + usuario->nombre + ": " + usuario->descripcion);
        Mostrar("Corrijalos en el cuadro de gustos y pulse Editar gustos otra vez.");
        return;
    }
    usuarios.editarGustos(id, nuevos);
    Mostrar("Gustos de " + usuario->nombre + " actualizados: " + nuevos);
}

//---------------------------------------------------------------------------
// VOTOS Y PROMEDIO
//---------------------------------------------------------------------------
void __fastcall TFormPrincipal::btnVotarClick(TObject *Sender)
{
    int u = StrToIntDef(edIdUsuario->Text, -1);
    int p = IdPeliculaElegida();
    int nota = cbNota->ItemIndex;          // los items son "0" a "5": el indice es la nota

    Usuario*  usuario  = usuarios.buscarPorId(u);
    Pelicula* pelicula = peliculas.buscarPorId(p);
    if (usuario == NULL)  { Mostrar("Escriba el ID de un usuario registrado."); return; }
    if (pelicula == NULL) { Mostrar("Elija una pelicula del combo."); return; }

    if (!matriz.votar(u, p, nota)) {
        Mostrar("No se pudo guardar el voto.");
        return;
    }
    if (nota == 0) {
        Mostrar(usuario->nombre + ": voto eliminado de " + pelicula->nombre);
    } else {
        Mostrar(usuario->nombre + " califico " + pelicula->nombre + " con " +
                numeroATexto(nota) + " estrellas.");
        // Guardamos en el historial (pila) lo ultimo que se califico
        historial.push(p, usuario->nombre + " - " + pelicula->nombre +
                          " (" + numeroATexto(nota) + ")");
    }
}

void __fastcall TFormPrincipal::btnPromedioClick(TObject *Sender)
{
    int p = IdPeliculaElegida();
    Pelicula* pelicula = peliculas.buscarPorId(p);
    if (pelicula == NULL) { Mostrar("Elija una pelicula del combo."); return; }

    Mostrar("Promedio de " + pelicula->nombre + ": " +
            decimalATexto(matriz.promedioPelicula(p)) + " (" +
            numeroATexto(matriz.cantidadVotos(p)) + " votos)");
}

void __fastcall TFormPrincipal::btnMiNotaClick(TObject *Sender)
{
    int u = StrToIntDef(edIdUsuario->Text, -1);
    int p = IdPeliculaElegida();
    Usuario*  usuario  = usuarios.buscarPorId(u);
    Pelicula* pelicula = peliculas.buscarPorId(p);
    if (usuario == NULL)  { Mostrar("Escriba el ID de un usuario registrado."); return; }
    if (pelicula == NULL) { Mostrar("Elija una pelicula del combo."); return; }

    int nota = matriz.obtenerCalificacion(u, p);
    if (nota == 0) Mostrar(usuario->nombre + " aun no vio " + pelicula->nombre + ".");
    else           Mostrar(usuario->nombre + " le dio " + numeroATexto(nota) +
                           " estrellas a " + pelicula->nombre + ".");
}

void __fastcall TFormPrincipal::btnEliminarPeliculaClick(TObject *Sender)
{
    int p = IdPeliculaElegida();
    Pelicula* pelicula = peliculas.buscarPorId(p);
    if (pelicula == NULL) { Mostrar("Elija una pelicula del combo."); return; }

    std::string nombre = pelicula->nombre;   // guardamos el nombre antes de borrarla
    peliculas.eliminar(p);
    matriz.eliminarVotosDePelicula(p);       // tambien se borran los votos recibidos
    ActualizarCatalogo();
    Mostrar("Pelicula eliminada: " + nombre);
}

//---------------------------------------------------------------------------
// RECOMENDACION
//---------------------------------------------------------------------------
void __fastcall TFormPrincipal::btnRecomendarClick(TObject *Sender)
{
    int u = StrToIntDef(edIdUsuario->Text, -1);
    Mostrar(recomendador.recomendar(u));
}

//---------------------------------------------------------------------------
// COLA DE PENDIENTES (FIFO)
// Al ver o cambiar la cola se limpia la pantalla de resultados para que no
// quede la lista vieja mezclada con la nueva.
//---------------------------------------------------------------------------
void __fastcall TFormPrincipal::btnAgregarPendienteClick(TObject *Sender)
{
    int p = IdPeliculaElegida();
    Pelicula* pelicula = peliculas.buscarPorId(p);
    if (pelicula == NULL) { Mostrar("Elija una pelicula del combo."); return; }

    if (pendientes.encolar(p, pelicula->nombre))
        Mostrar("Agregada a pendientes: " + pelicula->nombre);
    else
        Mostrar(pelicula->nombre + " ya estaba en pendientes.");
}

void __fastcall TFormPrincipal::btnVerPendientesClick(TObject *Sender)
{
    lbSalida->Items->Clear();
    Mostrar("--- Pendientes por ver (el primero sale antes) ---");
    Mostrar(pendientes.mostrar());
}

void __fastcall TFormPrincipal::btnSiguientePendienteClick(TObject *Sender)
{
    std::string texto;
    int id = pendientes.desencolar(texto);
    lbSalida->Items->Clear();
    if (id == -1) {
        Mostrar("No hay peliculas pendientes.");
    } else {
        Mostrar("Le toca ver: " + texto + " (ya salio de la cola)");
        Mostrar("--- Pendientes que quedan ---");
        Mostrar(pendientes.mostrar());
    }
}

//---------------------------------------------------------------------------
// PILA DE HISTORIAL (LIFO)
//---------------------------------------------------------------------------
void __fastcall TFormPrincipal::btnVerHistorialClick(TObject *Sender)
{
    lbSalida->Items->Clear();
    Mostrar("--- Historial (lo ultimo calificado primero) ---");
    Mostrar(historial.mostrar());
}

// Quita SOLO el ultimo del historial (pop) y muestra como queda
void __fastcall TFormPrincipal::btnQuitarHistorialClick(TObject *Sender)
{
    std::string texto = historial.pop();
    lbSalida->Items->Clear();
    if (texto == "") {
        Mostrar("El historial esta vacio.");
    } else {
        Mostrar("Se quito del historial: " + texto);
        Mostrar("--- Historial actual ---");
        Mostrar(historial.mostrar());
    }
}

//---------------------------------------------------------------------------
// GENERO, CARGAR PELICULAS Y LIMPIAR
//---------------------------------------------------------------------------
// Al cambiar el genero o escribir en el buscador, se vuelve a llenar el catalogo
void __fastcall TFormPrincipal::cbGeneroChange(TObject *Sender)
{
    ActualizarCatalogo();
}

void __fastcall TFormPrincipal::edBuscarPeliculaChange(TObject *Sender)
{
    ActualizarCatalogo();
}

// Abre la ventana que pide nombre, anio, genero y actor; luego registra la pelicula
void __fastcall TFormPrincipal::btnNuevaPeliculaClick(TObject *Sender)
{
    TFormNuevaPelicula* ventana = new TFormNuevaPelicula(this);
    if (ventana->ShowModal() == mrOk) {              // el usuario pulso Guardar
        int id = peliculas.siguienteId();
        if (id == -1) {
            Mostrar("El catalogo esta lleno (maximo " + numeroATexto(MAX_PELICULAS) + " peliculas).");
        } else if (peliculas.existe(ventana->nombre, ventana->anio)) {
            Mostrar("Esa pelicula ya esta en el catalogo.");
        } else if (peliculas.registrar(id, ventana->nombre, ventana->anio,
                                       ventana->genero, ventana->actor)) {
            Mostrar("Pelicula registrada con ID " + numeroATexto(id) + ": " + ventana->nombre);
            // Mostramos la pelicula nueva en la lista: sin filtro de genero y buscandola por nombre
            cbGenero->ItemIndex = 0;
            edBuscarPelicula->Text = ATexto(ventana->nombre);
            ActualizarCatalogo();
        } else {
            Mostrar("No se pudo registrar la pelicula.");
        }
    }
    delete ventana;
}

// Carga el resto del catalogo (hasta 2000 peliculas) sin repetir ninguna
void __fastcall TFormPrincipal::btnCargarPeliculasClick(TObject *Sender)
{
    Screen->Cursor = crHourGlass;
    int nuevas = peliculas.precargarCatalogoCompleto();
    ActualizarCatalogo();
    Screen->Cursor = crDefault;

    if (nuevas == 0)
        Mostrar("Las peliculas ya estaban cargadas.");
    else
        Mostrar("Se cargaron " + numeroATexto(nuevas) + " peliculas nuevas. Total en el catalogo: " +
                numeroATexto(peliculas.total()));
}

void __fastcall TFormPrincipal::btnLimpiarResultadosClick(TObject *Sender)
{
    lbSalida->Items->Clear();
}
