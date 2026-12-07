//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop
#include "NuevaPelicula.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFormNuevaPelicula *FormNuevaPelicula;

static std::string AString(const UnicodeString& u) {
    AnsiString a = u;
    return std::string(a.c_str());
}

//---------------------------------------------------------------------------
__fastcall TFormNuevaPelicula::TFormNuevaPelicula(TComponent* Owner)
    : TForm(Owner)
{
    anio = 0;
    Caption = L"\U0001F3AC Registrar nueva pelicula";
    btnGuardarPelicula->Caption = L"\U0001F4BE Guardar";
}

//---------------------------------------------------------------------------
// Guardar: valida los 4 datos. Si todo esta bien, guarda y cierra la ventana (mrOk)
//---------------------------------------------------------------------------
void __fastcall TFormNuevaPelicula::btnGuardarPeliculaClick(TObject *Sender)
{
    UnicodeString textoNombre = Trim(edNombrePelicula->Text);
    UnicodeString textoActor  = Trim(edActorPelicula->Text);
    int textoAnio = StrToIntDef(edAnioPelicula->Text, 0);

    if (textoNombre == "") {
        ShowMessage("Escriba el nombre de la pelicula.");
        return;
    }
    if (textoAnio < 1888 || textoAnio > 2100) {
        ShowMessage("Escriba un anio valido (entre 1888 y 2100).");
        return;
    }
    if (cbGeneroNueva->ItemIndex < 0) {
        ShowMessage("Elija un genero.");
        return;
    }
    if (textoActor == "") {
        ShowMessage("Escriba el actor principal.");
        return;
    }

    // Todo correcto: guardamos los datos para que el formulario principal los lea
    nombre = AString(textoNombre);
    anio   = textoAnio;
    genero = AString(cbGeneroNueva->Text);
    actor  = AString(textoActor);
    ModalResult = mrOk;     // cierra la ventana indicando "Guardar"
}
