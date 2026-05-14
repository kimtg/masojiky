VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
END
Attribute VB_Name = "clsStack"
Attribute VB_Creatable = False
Attribute VB_Exposed = False
Option Explicit

' hold elements in the stack
Private m_Elements() As Variant
' point to the top of the stack
Private m_Top As Integer
Public Function Delete() As Boolean
    ' Delete a item on the top of the stack
    If m_Top > 0 Then
        m_Top = m_Top - 1
        If m_Top > 0 Then
            ReDim Preserve m_Elements(1 To m_Top)
        End If
        Delete = True
    Else
        Delete = False
    End If
End Function


Public Sub Add(item As Variant)
    ' Add new item to the stack
    m_Top = m_Top + 1
    ReDim Preserve m_Elements(1 To m_Top)
    m_Elements(m_Top) = item
End Sub




Property Get Top() As Variant
    ' return top item of the stack
    If m_Top > 0 Then
        Top = m_Elements(m_Top)
    End If
End Property

Private Sub Class_Initialize()
    m_Top = 0
End Sub

