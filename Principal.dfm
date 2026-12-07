object FormPrincipal: TFormPrincipal
  Left = 0
  Top = 0
  Caption = 'Sistema de Recomendacion de Peliculas'
  ClientHeight = 670
  ClientWidth = 930
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  Position = poScreenCenter
  OnCreate = FormCreate
  TextHeight = 15
  object pnlTitulo: TPanel
    Left = 0
    Top = 0
    Width = 930
    Height = 56
    Align = alTop
    BevelOuter = bvNone
    Caption = 'Sistema de Recomendacion de Peliculas'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -24
    Font.Name = 'Segoe UI'
    Font.Style = [fsBold]
    ParentBackground = False
    ParentFont = False
    TabOrder = 0
  end
  object lblIdUsuario: TLabel
    Left = 16
    Top = 64
    Caption = 'ID usuario:'
  end
  object lblNombre: TLabel
    Left = 96
    Top = 64
    Caption = 'Nombre:'
  end
  object lblDescripcion: TLabel
    Left = 276
    Top = 64
    Caption = 'Gustos (descripcion):'
  end
  object edIdUsuario: TEdit
    Left = 16
    Top = 82
    Width = 70
    Height = 23
    TabOrder = 1
  end
  object edNombreUsuario: TEdit
    Left = 96
    Top = 82
    Width = 170
    Height = 23
    TabOrder = 2
  end
  object edDescripcion: TEdit
    Left = 276
    Top = 82
    Width = 320
    Height = 23
    TabOrder = 3
  end
  object btnRegistrarUsuario: TButton
    Left = 606
    Top = 80
    Width = 150
    Height = 27
    Caption = 'Registrar usuario'
    TabOrder = 4
    OnClick = btnRegistrarUsuarioClick
  end
  object btnEliminarUsuario: TButton
    Left = 762
    Top = 80
    Width = 150
    Height = 27
    Caption = 'Eliminar usuario'
    TabOrder = 5
    OnClick = btnEliminarUsuarioClick
  end
  object lblBuscar: TLabel
    Left = 16
    Top = 118
    Caption = 'Buscar usuario por nombre:'
  end
  object edBuscarNombre: TEdit
    Left = 16
    Top = 136
    Width = 250
    Height = 23
    TabOrder = 6
  end
  object btnBuscarUsuario: TButton
    Left = 276
    Top = 134
    Width = 120
    Height = 27
    Caption = 'Buscar'
    TabOrder = 7
    OnClick = btnBuscarUsuarioClick
  end
  object btnVerUsuarios: TButton
    Left = 402
    Top = 134
    Width = 150
    Height = 27
    Caption = 'Ver usuarios'
    TabOrder = 8
    OnClick = btnVerUsuariosClick
  end
  object btnEditarGustos: TButton
    Left = 558
    Top = 134
    Width = 150
    Height = 27
    Caption = 'Editar gustos'
    TabOrder = 9
    OnClick = btnEditarGustosClick
  end
  object lblPelicula: TLabel
    Left = 16
    Top = 174
    Caption = 'Pelicula:'
  end
  object cbPelicula: TComboBox
    Left = 16
    Top = 192
    Width = 360
    Height = 23
    Style = csDropDownList
    TabOrder = 10
  end
  object lblNota: TLabel
    Left = 386
    Top = 174
    Caption = 'Nota (0-5):'
  end
  object cbNota: TComboBox
    Left = 386
    Top = 192
    Width = 70
    Height = 23
    Style = csDropDownList
    ItemIndex = 5
    Text = '5'
    Items.Strings = (
      '0'
      '1'
      '2'
      '3'
      '4'
      '5')
    TabOrder = 11
  end
  object btnVotar: TButton
    Left = 466
    Top = 190
    Width = 85
    Height = 27
    Caption = 'Votar'
    TabOrder = 12
    OnClick = btnVotarClick
  end
  object btnPromedio: TButton
    Left = 556
    Top = 190
    Width = 105
    Height = 27
    Caption = 'Promedio'
    TabOrder = 13
    OnClick = btnPromedioClick
  end
  object btnMiNota: TButton
    Left = 666
    Top = 190
    Width = 120
    Height = 27
    Caption = 'Ver su nota'
    TabOrder = 14
    OnClick = btnMiNotaClick
  end
  object btnEliminarPelicula: TButton
    Left = 791
    Top = 190
    Width = 125
    Height = 27
    Caption = 'Eliminar peli'
    TabOrder = 15
    OnClick = btnEliminarPeliculaClick
  end
  object btnRecomendar: TButton
    Left = 16
    Top = 228
    Width = 110
    Height = 27
    Caption = 'Recomendar'
    TabOrder = 16
    OnClick = btnRecomendarClick
  end
  object btnAgregarPendiente: TButton
    Left = 131
    Top = 228
    Width = 150
    Height = 27
    Caption = 'Agregar pendiente'
    TabOrder = 17
    OnClick = btnAgregarPendienteClick
  end
  object btnVerPendientes: TButton
    Left = 286
    Top = 228
    Width = 130
    Height = 27
    Caption = 'Ver pendientes'
    TabOrder = 18
    OnClick = btnVerPendientesClick
  end
  object btnSiguientePendiente: TButton
    Left = 421
    Top = 228
    Width = 160
    Height = 27
    Caption = 'Siguiente pendiente'
    TabOrder = 19
    OnClick = btnSiguientePendienteClick
  end
  object btnVerHistorial: TButton
    Left = 586
    Top = 228
    Width = 125
    Height = 27
    Caption = 'Ver historial'
    TabOrder = 20
    OnClick = btnVerHistorialClick
  end
  object btnQuitarHistorial: TButton
    Left = 716
    Top = 228
    Width = 176
    Height = 27
    Caption = 'Quitar del historial'
    TabOrder = 21
    OnClick = btnQuitarHistorialClick
  end
  object lblBuscarPelicula: TLabel
    Left = 16
    Top = 266
    Caption = 'Buscar pelicula (nombre, genero, anio, actor):'
  end
  object lblGenero: TLabel
    Left = 340
    Top = 266
    Caption = 'Genero:'
  end
  object edBuscarPelicula: TEdit
    Left = 16
    Top = 284
    Width = 310
    Height = 23
    TabOrder = 22
    TextHint = 'Ej: matrix, accion, 1999, keanu, ma...'
    OnChange = edBuscarPeliculaChange
  end
  object cbGenero: TComboBox
    Left = 340
    Top = 284
    Width = 170
    Height = 23
    Style = csDropDownList
    ItemIndex = 0
    Text = 'Todos'
    Items.Strings = (
      'Todos'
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
    TabOrder = 23
    OnChange = cbGeneroChange
  end
  object btnNuevaPelicula: TButton
    Left = 520
    Top = 282
    Width = 185
    Height = 27
    Caption = 'Registrar pelicula'
    TabOrder = 24
    OnClick = btnNuevaPeliculaClick
  end
  object btnCargarPeliculas: TButton
    Left = 711
    Top = 282
    Width = 200
    Height = 27
    Caption = 'Cargar 2000 peliculas'
    TabOrder = 25
    OnClick = btnCargarPeliculasClick
  end
  object lblCatalogo: TLabel
    Left = 16
    Top = 320
    Caption = 'Catalogo de peliculas:'
  end
  object lbCatalogo: TListBox
    Left = 16
    Top = 338
    Width = 898
    Height = 130
    ItemHeight = 15
    TabOrder = 26
  end
  object lblSalida: TLabel
    Left = 16
    Top = 476
    Caption = 'Resultados:'
  end
  object btnLimpiarResultados: TButton
    Left = 754
    Top = 472
    Width = 160
    Height = 27
    Caption = 'Limpiar resultados'
    TabOrder = 27
    OnClick = btnLimpiarResultadosClick
  end
  object lbSalida: TListBox
    Left = 16
    Top = 494
    Width = 898
    Height = 160
    ItemHeight = 15
    TabOrder = 28
  end
end
