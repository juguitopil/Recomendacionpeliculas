object FormNuevaPelicula: TFormNuevaPelicula
  Left = 0
  Top = 0
  BorderStyle = bsDialog
  Caption = 'Registrar nueva pelicula'
  ClientHeight = 296
  ClientWidth = 400
  Color = 2496536
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  Position = poOwnerFormCenter
  TextHeight = 15
  object lblNombreNueva: TLabel
    Left = 24
    Top = 20
    Caption = 'Nombre de la pelicula:'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = 15787750
    Font.Height = -12
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
  end
  object lblAnioNueva: TLabel
    Left = 24
    Top = 76
    Caption = 'Anio de estreno (ejemplo: 2024):'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = 15787750
    Font.Height = -12
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
  end
  object lblGeneroNueva: TLabel
    Left = 24
    Top = 132
    Caption = 'Genero:'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = 15787750
    Font.Height = -12
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
  end
  object lblActorNueva: TLabel
    Left = 24
    Top = 188
    Caption = 'Actor principal:'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = 15787750
    Font.Height = -12
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
  end
  object edNombrePelicula: TEdit
    Left = 24
    Top = 40
    Width = 352
    Height = 23
    TabOrder = 0
  end
  object edAnioPelicula: TEdit
    Left = 24
    Top = 96
    Width = 120
    Height = 23
    MaxLength = 4
    NumbersOnly = True
    TabOrder = 1
  end
  object cbGeneroNueva: TComboBox
    Left = 24
    Top = 152
    Width = 220
    Height = 23
    Style = csDropDownList
    ItemIndex = 0
    TabOrder = 2
    Text = 'Accion'
    Items.Strings = (
      'Accion'
      'Animacion'
      'Aventura'
      'Ciencia ficcion'
      'Comedia'
      'Documental'
      'Drama'
      'Fantasia'
      'Musical'
      'Romance'
      'Suspenso'
      'Terror')
  end
  object edActorPelicula: TEdit
    Left = 24
    Top = 208
    Width = 352
    Height = 23
    TabOrder = 3
  end
  object btnGuardarPelicula: TButton
    Left = 196
    Top = 252
    Width = 100
    Height = 30
    Caption = 'Guardar'
    Default = True
    TabOrder = 4
    OnClick = btnGuardarPeliculaClick
  end
  object btnCancelarPelicula: TButton
    Left = 302
    Top = 252
    Width = 74
    Height = 30
    Cancel = True
    Caption = 'Cancelar'
    ModalResult = 2
    TabOrder = 5
  end
end
