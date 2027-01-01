/* ########################################################################

   LXRAD -  GUI for X programing

   ########################################################################

   Copyright (c) : 2001-2018  Luis Claudio Gamboa Lopes

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.

   For e-mail suggestions :  lcgamboa@yahoo.com
   ######################################################################## */

#include"../include/cedit.h"

CCursor::CCursor ()
{
  SetWidth (1);
  SetHeight (1);
  SetVisible (false);
  SetColor ("black");
};

int
CCursor::Create (CControl * control)
{
  if (!ColorSet)
    SetColor ("black");
  CControl::Create (control);
  return 1;
}

void
CCursor::Draw (void)
{
  if ((!Visible)||(Paint == NULL))return;
  Paint->InitDraw (this);
  Paint->Pen.SetColor (Color);
  Paint->Rectangle (0,0, Width, Height);
  CControl::Draw ();
};

static int
MeasureText (TTF_Font *font, const lxString & text)
{
  int width = 0;
  if (text.size () > 0)
    TTF_GetStringSize (font, text.c_str (), 0, &width, NULL);
  return width;
}

// CEdit_____________________________________________________________

CEdit::CEdit (void)
{
  Text = new CLabel;
  Text->SetText ("");
  Text->SetAlign (CA_LEFT);
  Text->SetFont (FontName);
  Text->SetX (0);
  Text->SetY (0);

  Cursor = new CCursor;

  SetX (10);
  SetY (10);
  SetWidth (60);
  SetHeight (20);
  SetReadOnly (false);
  SetMaxLenght (255);
  CursorPos = 0;
  SetClass ("CEdit");
  CreateChild (Text);
  CreateChild (Cursor);
};


CEdit::~CEdit (void)
{
};

int
CEdit::Create (CControl * control)
{
  if (!ColorSet)
    SetColor ("white");
  return CControl::Create (control);
}

void
CEdit::Draw ()
{
  if ((!Visible)||(Paint == NULL))return;
  Paint->InitDraw (this);
  Paint->Pen.SetColor (Color);
  Paint->Rectangle ( 2, 2, Width - 3, Height - 3);
  Paint->LowerFrame ( 0, 0, Width, Height);
  DrawCursor ();
  CControl::Draw ();
};

void
CEdit::DrawCursor (void)
{
  if ((Win == NULL) || !(GetFocus ()) || ReadOnly)
    {
      Cursor->SetVisible (false);
      return;
    }

  TTF_Font *font = CFont.GetTTFFont ();
  lxString text = Text->GetText ();
  unsigned int cursorpos = CursorPos;
  unsigned int pointer = Text->GetTextPointer ();
  int innerWidth = ((int)Width > 10) ? ((int)Width - 10) : ((int)Width - 4);
  int cursorOffset = 0;
  int visibleWidth = 0;
  int xo = 5;
  int x = 0;
  CAlign align = Text->GetAlign ();

  if (cursorpos > text.size ())
    cursorpos = text.size ();

  if ((innerWidth < 1) || (pointer > text.size ()))
    pointer = 0;

  // Reset scrolling when the whole text fits in the edit area.
  if (MeasureText (font, text) <= innerWidth)
    pointer = 0;
  else if (pointer > cursorpos)
    pointer = cursorpos;

  // Scroll right while the text between the pointer and the cursor is too wide.
  if (cursorpos > pointer)
    {
      lxString part = text.substr (pointer, cursorpos - pointer);
      cursorOffset = MeasureText (font, part);
      while ((pointer < cursorpos) && (cursorOffset > innerWidth))
	{
	  pointer++;
	  while ((pointer < cursorpos) && ((text.c_str ()[pointer] & 0xC0) == 0x80))
	    pointer++;
	  if (cursorpos > pointer)
	    cursorOffset = MeasureText (font, text.substr (pointer, cursorpos - pointer));
	  else
	    cursorOffset = 0;
	}
    }

  Text->SetTextPointer (pointer);

  if (pointer < text.size ())
    visibleWidth = MeasureText (font, text.substr (pointer, text.size () - pointer));

  switch (align)
    {
    case CA_RIGHT:
      xo = (int)Width - visibleWidth - 5;
      break;
    case CA_CENTER:
      xo = ((int)Width - visibleWidth) / 2;
      break;
    case CA_LEFT:
    default:
      xo = 5;
      break;
    };

  x = xo + cursorOffset;
  if (x < 2)
    x = 2;
  if (x > (int)(Width - 2))
    x = Width - 2;

  Cursor->SetVisible (false);
  Cursor->SetX (x);
  Cursor->SetY ((Height - (Text->GetTextHeight () + 2)) / 2);
  Cursor->SetWidth (1);
  Cursor->SetHeight (Text->GetTextHeight () + 2);
  Cursor->SetVisible (true);
};

lxStringList CEdit::GetContext (void)
{
  CControl::GetContext ();
  Context.AddLine ("Text=" + GetText () + ";lxString");
  Context.AddLine (xml_out (lxT ("ReadOnly"), lxT ("bool"), itoa (GetReadOnly ())));
  return Context;
};

void
CEdit::SetContext (lxStringList context)
{
  lxString name, type, value;
  Erase ();
  CControl::SetContext (context);
  for (unsigned int i = 0; i < context.GetLinesCount (); i++)
    {
      lxString line = Context.GetLine (i);
      lxString arg;
      eqparse (line, arg);
      if (line.compare ("Text") == 0)
	SetText (arg);
      xml_in (context.GetLine (i), name, type, value);
      if (name.compare (lxT ("ReadOnly")) == 0)
	SetReadOnly (atoi (value) != 0);
    };
  Draw ();
};


//propriedades

void
CEdit::SetText (lxString t)
{
  Text->SetText (t);
  if (t.size () == 0)
    SetCursorPos (0);
  Draw ();
};

lxString CEdit::GetText (void)
{
  return Text->GetText ();
};

void
CEdit::SetReadOnly (bool r)
{
  ReadOnly = r;
  if (ReadOnly && (Cursor != NULL))
    Cursor->SetVisible (false);
  Draw ();
};

bool CEdit::GetReadOnly (void)
{
  return ReadOnly;
};

void
CEdit::SetMaxLenght (int l)
{
  MaxLenght = l;
};

int
CEdit::GetMaxLenght (void)
{
  return MaxLenght;
};


void
CEdit::SetAlign (CAlign align)
{
  Text->SetAlign (align);
};

CAlign CEdit::GetAlign (void)
{
  return Text->GetAlign ();
};

void
CEdit::SetCursorPos (unsigned int cursorpos)
{
  CursorPos = cursorpos;
  if (CursorPos > Text->GetText ().size ())
    CursorPos = Text->GetText ().size ();
  Draw ();
  Update();
};

unsigned int CEdit::GetCursorPos (void)
{
  return CursorPos;
};


void
CEdit::SetPrevKey (char prevkey)
{
  PrevKey = prevkey;
};

char
CEdit::GetPrevKey (void)
{
  return PrevKey;
};

void
CEdit::SetX (int x)
{
  Cursor->SetX (Cursor->GetX () + (X - x));
  CControl::SetX (x);
};

void
CEdit::SetY (int y)
{
  Cursor->SetY (Cursor->GetY () + (Y - y));
  CControl::SetY (y);
};

void
CEdit::SetWidth (unsigned int width)
{
  Text->SetWidth (width);
  CControl::SetWidth (width);
};

void
CEdit::SetHeight (unsigned int height)
{
  Text->SetHeight (height);
  CControl::SetHeight (height);
};


//eventos

void
CEdit::button_press (SDL_Event event)
{
  int n;
  lxString buffer;
  switch (event.button.button)
    {
    case 1:
      n = GetText ().size ();
      if (n)
	//XStoreBuffer (Win->GetADisplay (), GetText ().c_str (), n, 0);
      break;
    case 2:
        /*
      char *buf = XFetchBuffer (Win->GetADisplay (), &n, 0);
      buffer = buf;
      if (buf)
	delete[]buf;
      if (n)
	SetText (buffer);
         */
      break;
    };
  CControl::button_press (event);
};

void
CEdit::key_press (SDL_Event event)
{
  if (ReadOnly)
    return;
  SDL_Keycode key = MEdit (this, event);
  CControl::key_press (event);
  if (key == SDLK_RETURN)
    focus_out ();
};

void
CEdit::focus_in (void)
{
  DrawCursor ();
  CControl::focus_in ();
};

void
CEdit::focus_out (void)
{
  Cursor->SetVisible (false);
  CControl::focus_out ();
};
