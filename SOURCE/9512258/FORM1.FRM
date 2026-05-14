VERSION 4.00
Begin VB.Form main 
   Appearance      =   0  'Flat
   BackColor       =   &H80000005&
   Caption         =   "Î—¬å•¡¶‘ i µ¹A"
   ClientHeight    =   5820
   ClientLeft      =   2925
   ClientTop       =   3390
   ClientWidth     =   7365
   BeginProperty Font 
      name            =   "MS Sans Serif"
      charset         =   1
      weight          =   700
      size            =   8.25
      underline       =   0   'False
      italic          =   0   'False
      strikethrough   =   0   'False
   EndProperty
   ForeColor       =   &H80000008&
   Height          =   6510
   Left            =   2865
   LinkTopic       =   "Form1"
   Picture         =   "FORM1.frx":0000
   ScaleHeight     =   8430
   ScaleWidth      =   12000
   Top             =   2760
   Width           =   7485
   WindowState     =   2  'Maximized
   Begin Threed.SSPanel statusbar 
      Height          =   495
      Left            =   0
      TabIndex        =   0
      Top             =   7920
      Width           =   12015
      _version        =   65536
      _extentx        =   21193
      _extenty        =   873
      _stockprops     =   15
      caption         =   "SSPanel1"
      forecolor       =   12582912
      backcolor       =   12632256
      BeginProperty font {FB8F0823-0164-101B-84ED-08002B2EC713} 
         name            =   "Š‰Ÿ±ÁA"
         charset         =   129
         weight          =   400
         size            =   11.25
         underline       =   0   'False
         italic          =   0   'False
         strikethrough   =   0   'False
      EndProperty
      bevelwidth      =   2
      bevelinner      =   1
      alignment       =   1
   End
   Begin Threed.SSPanel toolbar 
      Height          =   615
      Left            =   0
      TabIndex        =   1
      Top             =   0
      Width           =   12015
      _version        =   65536
      _extentx        =   21193
      _extenty        =   1085
      _stockprops     =   15
      backcolor       =   12632256
      bevelwidth      =   4
      Begin VB.PictureBox exitbutton 
         Height          =   375
         Left            =   2520
         Picture         =   "FORM1.frx":0102
         ScaleHeight     =   345
         ScaleWidth      =   375
         TabIndex        =   8
         Top             =   120
         Width           =   405
      End
      Begin VB.PictureBox notebutton 
         Height          =   375
         Left            =   600
         Picture         =   "FORM1.frx":028C
         ScaleHeight     =   345
         ScaleWidth      =   375
         TabIndex        =   7
         Top             =   120
         Width           =   405
      End
      Begin VB.PictureBox calendarbutton 
         Height          =   375
         Left            =   1080
         Picture         =   "FORM1.frx":0416
         ScaleHeight     =   345
         ScaleWidth      =   375
         TabIndex        =   6
         Top             =   120
         Width           =   405
      End
      Begin VB.PictureBox aboutbutton 
         AutoSize        =   -1  'True
         Height          =   360
         Left            =   120
         Picture         =   "FORM1.frx":05A0
         ScaleHeight     =   330
         ScaleWidth      =   360
         TabIndex        =   5
         Top             =   120
         Width           =   390
      End
      Begin VB.ComboBox Combo1 
         Appearance      =   0  'Flat
         BeginProperty Font 
            name            =   "Š‰Ÿ±ÁA"
            charset         =   129
            weight          =   400
            size            =   12
            underline       =   0   'False
            italic          =   0   'False
            strikethrough   =   0   'False
         EndProperty
         Height          =   360
         Left            =   10320
         TabIndex        =   4
         Top             =   120
         Width           =   1455
      End
      Begin VB.Timer Timer1 
         Left            =   7560
         Top             =   120
      End
      Begin VB.PictureBox envelopebutton 
         Height          =   375
         Left            =   1560
         Picture         =   "FORM1.frx":072A
         ScaleHeight     =   345
         ScaleWidth      =   375
         TabIndex        =   3
         Top             =   120
         Width           =   405
      End
      Begin VB.PictureBox timebutton 
         Height          =   375
         Left            =   2040
         Picture         =   "FORM1.frx":08B4
         ScaleHeight     =   345
         ScaleWidth      =   375
         TabIndex        =   2
         Top             =   120
         Width           =   405
      End
   End
   Begin VB.Menu mnuabout 
      Caption         =   "”Ðaµa"
   End
   Begin VB.Menu mnuopen 
      Caption         =   "¦‰œáµ¡‹¡"
   End
   Begin VB.Menu mnuexit 
      Caption         =   "aˆa‹¡"
   End
End
Attribute VB_Name = "main"
Attribute VB_Creatable = False
Attribute VB_Exposed = False


Private Sub aboutbutton_Click()
About.Show 1
End Sub

Private Sub exitbutton_Click()
Dim response As Integer

response = MsgBox("¸÷‘w {¯¡s“¡Œa?", 32 + 4, "”ÑÁ¬w¸a")

If response = 6 Then
    End
End If

End Sub

Private Sub Form_Load()

'TIMER CONTROL·i Á¡‹¡ÑÁÐe”a.

Timer1.Interval = 1000
Timer1.Enabled = True

combo1.Clear
combo1.AddItem "ˆñ¸÷¬‚"
combo1.AddItem "Ìaœw¬‚"
combo1.AddItem "‘¡œw¬‚"
combo1.AddItem "¦Š·e¬‚"
combo1.AddItem "Ó…  ¬‚"

End Sub


Private Sub Form_Unload(Cancel As Integer)
End
End Sub


Private Sub Timer1_Timer()
Dim curhWnd As Integer
Dim p As POINTAPI
Static LasthWnd As Integer

' Ñe¸ ¡A·¥ ¶å•¡¶µA FOCUSˆa ·¶“e»¡ ˆñ¬aÐe”a.
If GetActiveWindow() = main.hWnd Then
    
    '  a¶¯aÍ¡·¥Èá· ¶áÃ¡Ÿi ¹¡¬aÐe”a.
    Call GetCursorPos(p)
    
    ' Ñe¸  a¶¯aÍ¡·¥Èáˆa ¶áÃ¡Ða‰¡ ·¶“e ‰µ· ˆ‚ÁAˆa ¢´õ·¥»¡ ´i´a¥¥”a.
    curhWnd = WindowFromPoint(p.y, p.X)

    ' ¸åµA ¶áÃ¡Ða”å ˆ‚ÁAµÁ ˆ{·eˆaŸi Ìe¥iÐe”a.
    If curhWnd <> LasthWnd Then
        
        ' Ñe¸· ˆ‚ÁA· Ð…—i·i ¸á¸wÐe”a.
        
        LasthWnd = curhWnd
        
        '  a¶¯aÍ¡·¥Èáˆa ´é aa ¶áÃ¡Ða‰¡ ·¶“e»¡ ¹¡¬aÐe”a.
        Timer1.Interval = 5
        
        '  a¶¯aÍ¡·¥Èáˆa ·¶“e ˆ‚ÁAµA ˜aœa •¡¶‘ i·i Îa¯¡Ðe”a.
        Select Case curhWnd
            Case aboutbutton.hWnd
                DisplayHelp "”Ðaµa", Val(aboutbutton.Left)
            Case notebutton.hWnd
                DisplayHelp "·qÎa", Val(notebutton.Left)
            Case calendarbutton.hWnd
                DisplayHelp "”ib", Val(calendarbutton.Left)
            Case timebutton.hWnd
                DisplayHelp "¯¡‰", Val(timebutton.Left)
            Case envelopebutton.hWnd
                DisplayHelp "Íe»¡¥·Ê", Val(envelopebutton.Left)
            Case exitbutton.hWnd
                DisplayHelp "{‹¡", Val(exitbutton.Left)
            
            Case GetWindow(combo1.hWnd, GW_CHILD)
                  DisplayHelp "ÑÁ¡e¬‚", Val(combo1.Left)
            Case frmHelp.hWnd
                frmHelp.Hide
            Case Else
                ' Î—¬å•¡¶‘ i·¡ ´ô“e ˆ‚ÁA·¡£a¡ •¡¶‘ i·i ®‘‹¥”a.
                DisplayHelp "", 0
                StatusBar.Caption = " Ready"
                Timer1.Interval = 1000
        End Select
    End If
End If

End Sub



about.frm

VERSION 4.00
Begin VB.Form About 
   Appearance      =   0  'Flat
   BackColor       =   &H00C0C0C0&
   BorderStyle     =   1  'Fixed Single
   Caption         =   "”Ðaµa..."
   ClientHeight    =   3615
   ClientLeft      =   3240
   ClientTop       =   2595
   ClientWidth     =   5220
   BeginProperty Font 
      name            =   "MS Sans Serif"
      charset         =   1
      weight          =   700
      size            =   8.25
      underline       =   0   'False
      italic          =   0   'False
      strikethrough   =   0   'False
   EndProperty
   ForeColor       =   &H80000008&
   Height          =   4020
   Left            =   3180
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   3615
   ScaleWidth      =   5220
   Top             =   2250
   Width           =   5340
   Begin VB.PictureBox Panel3D1 
      Height          =   3615
      Left            =   0
      ScaleHeight     =   3585
      ScaleWidth      =   5235
      TabIndex        =   0
      Top             =   0
      Width           =   5265
      Begin VB.CommandButton Command1 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "{            ‹¡"
         BeginProperty Font 
            name            =   "Š‰Ÿ±ÁA"
            charset         =   1
            weight          =   700
            size            =   12
            underline       =   0   'False
            italic          =   0   'False
            strikethrough   =   0   'False
         EndProperty
         Height          =   465
         Left            =   360
         TabIndex        =   5
         Top             =   2880
         Width           =   4575
      End
      Begin VB.PictureBox Frame3D1 
         ForeColor       =   &H00000000&
         Height          =   2295
         Left            =   330
         ScaleHeight     =   2265
         ScaleWidth      =   4575
         TabIndex        =   1
         Top             =   360
         Width           =   4605
         Begin VB.Label Label12 
            Appearance      =   0  'Flat
            AutoSize        =   -1  'True
            BackColor       =   &H00C0C0C0&
            Caption         =   "¸b¬÷¸a : ´e¡wÑ¡"
            BeginProperty Font 
               name            =   "Š‰Ÿ±ÁA"
               charset         =   1
               weight          =   700
               size            =   12
               underline       =   0   'False
               italic          =   0   'False
               strikethrough   =   0   'False
            EndProperty
            ForeColor       =   &H00C00000&
            Height          =   240
            Left            =   1800
            TabIndex        =   6
            Top             =   1920
            Width           =   2040
         End
         Begin VB.Label Label3 
            Appearance      =   0  'Flat
            AutoSize        =   -1  'True
            BackColor       =   &H00C0C0C0&
            Caption         =   "¹A¸b·© : 1995,11,08"
            BeginProperty Font 
               name            =   "Š‰Ÿ±ÁA"
               charset         =   1
               weight          =   700
               size            =   12
               underline       =   0   'False
               italic          =   0   'False
               strikethrough   =   0   'False
            EndProperty
            ForeColor       =   &H00C00000&
            Height          =   240
            Left            =   1800
            TabIndex        =   4
            Top             =   1560
            Width           =   2580
         End
         Begin VB.Label Label2 
            Appearance      =   0  'Flat
            AutoSize        =   -1  'True
            BackColor       =   &H00C0C0C0&
            Caption         =   "µ¹AÏa¡‹aœ‘"
            BeginProperty Font 
               name            =   "Š‰Ÿ±ÁA"
               charset         =   1
               weight          =   700
               size            =   12
               underline       =   0   'False
               italic          =   0   'False
               strikethrough   =   0   'False
            EndProperty
            ForeColor       =   &H00FF0000&
            Height          =   240
            Left            =   2520
            TabIndex        =   3
            Top             =   960
            Width           =   1635
         End
         Begin VB.Label Label1 
            Appearance      =   0  'Flat
            AutoSize        =   -1  'True
            BackColor       =   &H00C0C0C0&
            Caption         =   "  Î— ¬å •¡ ¶‘  i  "
            BeginProperty Font 
               name            =   "Š‰Ÿ±ÁA"
               charset         =   1
               weight          =   700
               size            =   18
               underline       =   -1  'True
               italic          =   0   'False
               strikethrough   =   0   'False
            EndProperty
            ForeColor       =   &H00FF0000&
            Height          =   360
            Left            =   600
            TabIndex        =   2
            Top             =   315
            Width           =   3525
         End
      End
   End
End
Attribute VB_Name = "About"
Attribute VB_Creatable = False
Attribute VB_Exposed = False


Private Sub Command1_Click()
 Unload Me
End Sub

Private Sub Form_Unload(Cancel As Integer)
  Label12.Visible = False
End Sub

Private Sub Picture1_DblClick()
 Label12.Visible = True
End Sub


frmhelp.frm

VERSION 4.00
Begin VB.Form frmHelp 
   Appearance      =   0  'Flat
   BackColor       =   &H80000005&
   BorderStyle     =   1  'Fixed Single
   Caption         =   "Form1"
   ClientHeight    =   5820
   ClientLeft      =   3675
   ClientTop       =   3000
   ClientWidth     =   7365
   ControlBox      =   0   'False
   BeginProperty Font 
      name            =   "MS Sans Serif"
      charset         =   1
      weight          =   700
      size            =   8.25
      underline       =   0   'False
      italic          =   0   'False
      strikethrough   =   0   'False
   EndProperty
   ForeColor       =   &H80000008&
   Height          =   6225
   Left            =   3615
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5820
   ScaleWidth      =   7365
   Top             =   2655
   Width           =   7485
   Begin VB.Label Label1 
      Appearance      =   0  'Flat
      AutoSize        =   -1  'True
      BackColor       =   &H80000005&
      Caption         =   "Label1"
      BeginProperty Font 
         name            =   "Š‰Ÿ±ÁA"
         charset         =   129
         weight          =   400
         size            =   11.25
         underline       =   0   'False
         italic          =   0   'False
         strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H80000008&
      Height          =   225
      Left            =   210
      TabIndex        =   0
      Top             =   495
      Width           =   720
   End
End
Attribute VB_Name = "frmHelp"
Attribute VB_Creatable = False
Attribute VB_Exposed = False

Private Sub Form_Load()
      
       Me.Caption = ""

       Me.BackColor = &H80FFFF
       Label1.BackColor = &H80FFFF

       ' label·i Á¡‹¡ÑÁ ¯¡Ç¥”a.
       Label1.Left = 1 * Screen.TwipsPerPixelX
       Label1.Top = 0
  
End Sub


module1.bas

' a¶¯aÍ¡·¥Èá· ¶áÃ¡Ÿi ¸á¸wÐa“e ¥e®
Type POINTAPI
   X As Integer
   y As Integer
End Type

'API Ñ¡Â‰¯¡µA ³a“e ¬w®—i
Global Const GW_CHILD = 5
Global Const SW_SHOWNOACTIVATE = 4

'API Ðq®¬å´å
Declare Function GetWindow  Lib "User" (ByVal hWnd  As Integer, ByVal code  As Integer) As 
Integer
Declare Sub GetCursorPos Lib "User" (lppoint As POINTAPI)
Declare Function GetActiveWindow Lib "User" () As Integer
Declare Function WindowFromPoint Lib "User"  (ByVal lpPointY As Integer, ByVal lpPointX As 
Integer) As Integer
Declare Function ShowWindow Lib "User"  (ByVal hWnd As Integer, ByVal nCmdShow As Integer) 
As Integer


Sub DisplayHelp(help As String, xposition As Integer)
Dim lppoint As POINTAPI '  a¶¯aÍ¡·¥Èá· ¶áÃ¡Ÿi ¸á¸wÐa“e ¥e®
Dim ret As Integer

'Î—¬å•¡¶‘ iµA Îa¯¡Ði ¶w·¡ ·¶“e »¡Ÿi ˆñ¬aÐe”a.
If Len(help$) <> 0 Then

    ' FRMHELP FORM CONTROL·i ¥¡·¡»¡ ´g‰A ®‘‹¥”a.
    frmHelp.Hide

    ' Status BarµA aÈai •¡¶‘ i·i Îa¯¡Ðe”a.
    Select Case help$
        Case "”Ðaµa"
            main.StatusBar.Caption = " ·¡ Ïa¡‹aœ‘µA ”Ðe ˆe”eÐe ¬é¡w·i ¥¡µaº““¡”a. "
        Case "·qÎa"
            main.StatusBar.Caption = " µ¡¬å»¡µA ·qÎaŸi ‹aŸ©® ·¶•¡¢ Ðº““¡”a. "
        Case "”ib"
            main.StatusBar.Caption = " ´á“a‰¸éµAa ³i® ·¶“e  e‘e”ib·i Îa¯¡Ðs“¡”a. "
        Case "¯¡‰"
            main.StatusBar.Caption = " ÑÁ¡eˆa—bÐe —¡»¡Èi¯¡‰Ÿi Îa¯¡Ðs“¡”a. "
        Case "Íe»¡¥·Ê"
            main.StatusBar.Caption = " µ«e Íe»¡¥·ÊŸi ÏaŸ¥Èá¡ ·¥­áÐs“¡”a. "
        Case "ÑÁ¡e¬‚"
            main.StatusBar.Caption = " ÑÁ¡e· ¤aÈw¬‚·i ¤aŽ““¡”a. "
        Case "{‹¡"
            main.StatusBar.Caption = " Ïa¡‹aœ‘·i ¹·žaÐa‰¡ Ïa¡‹aœ‘ “¡¸á¡ ¥¢ŠáÐs“¡”a. "
    End Select
        
    'Î—¬å•¡¶‘ i·i LABEL CONTROLµA Ði”wÐe”a.
    frmHelp.Label1.Caption = help$
    
    'Ñe¸·   a¶¯aÍ¡·¥Èá· ¶áÃ¡Ÿi ¹¡¬aÐe”a.
    Call GetCursorPos(lppoint)

    'FRMHELP FORM CONTROL·¡ aÈai, »b Î—¬å•¡¶‘ i·¡ aÈai ¶áÃ¡Ÿi ¬é¸÷Ðe”a.
    frmHelp.Top  = main.ToolBar.Height  * 2  '*  screen.TwipsPerPixelY'(lppoint.y +  18) * 
screen.TwipsPerPixelY
    frmHelp.Left = xposition
    
    'FRMHELP FORM CONTROL· á§¡µÁ –AŸi ¬é¸÷Ðe”a.
    frmHelp.Width = frmHelp.Label1.Width + (4 * Screen.TwipsPerPixelX)
    frmHelp.Height = frmHelp.Label1.Height + 2 * Screen.TwipsPerPixelY

    frmHelp.ZOrder

    ' FRMHELP FORM·i FOCUS´ô·¡ ÑÁ¡eµA Îa¯¡Ðe”a.
    ret = ShowWindow(frmHelp.hWnd, SW_SHOWNOACTIVATE)
Else
    ' FRMHELP FORM CONTROL·i ®‘‹¥”a.
    frmHelp.Hide
End If

End Sub
