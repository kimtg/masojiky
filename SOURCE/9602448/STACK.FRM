VERSION 4.00
Begin VB.Form cmdAdd 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "Stack Demo"
   ClientHeight    =   2235
   ClientLeft      =   3240
   ClientTop       =   2115
   ClientWidth     =   4515
   Height          =   2640
   Left            =   3180
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   2235
   ScaleWidth      =   4515
   Top             =   1770
   Width           =   4635
   Begin VB.CommandButton cmdClose 
      Cancel          =   -1  'True
      Caption         =   "Close"
      Height          =   315
      Left            =   3300
      TabIndex        =   8
      Top             =   300
      Width           =   1035
   End
   Begin VB.Frame fraTop 
      Caption         =   "Top"
      Height          =   795
      Left            =   180
      TabIndex        =   5
      Top             =   1260
      Width           =   2715
      Begin VB.TextBox txtTop 
         Height          =   285
         Left            =   900
         Locked          =   -1  'True
         TabIndex        =   7
         Top             =   300
         Width           =   1575
      End
      Begin VB.CommandButton cmdShow 
         Caption         =   "&Show"
         Height          =   315
         Left            =   180
         TabIndex        =   6
         Top             =   300
         Width           =   615
      End
   End
   Begin VB.Frame fraItem 
      Caption         =   "Item"
      Height          =   1035
      Left            =   180
      TabIndex        =   0
      Top             =   120
      Width           =   2715
      Begin VB.CommandButton cmdDelete 
         Caption         =   "&Delete"
         Height          =   315
         Left            =   1620
         TabIndex        =   4
         Top             =   600
         Width           =   855
      End
      Begin VB.CommandButton cmdAdd 
         Caption         =   "&Add"
         Height          =   315
         Left            =   660
         TabIndex        =   3
         Top             =   600
         Width           =   855
      End
      Begin VB.TextBox txtItem 
         Height          =   285
         Left            =   660
         TabIndex        =   2
         Top             =   240
         Width           =   1815
      End
      Begin VB.Label lblItem 
         AutoSize        =   -1  'True
         Caption         =   "&Item:"
         Height          =   195
         Left            =   240
         TabIndex        =   1
         Top             =   300
         Width           =   345
      End
   End
End
Attribute VB_Name = "cmdAdd"
Attribute VB_Creatable = False
Attribute VB_Exposed = False
Option Explicit

Dim m_Stack As New clsStack




Private Sub cmdAdd_Click()
    ' Add a item to the stack
    m_Stack.Add txtItem
    txtItem = ""
    txtItem.SetFocus
End Sub

Private Sub cmdClose_Click()
    End
End Sub




Private Sub cmdDelete_Click()
    ' Delete a item on the top of the stack
    If m_Stack.Delete = False Then
        MsgBox "No items exist in the stack."
    End If
End Sub


Private Sub cmdShow_Click()
    ' display top item of the stack
    txtTop = m_Stack.Top
End Sub


