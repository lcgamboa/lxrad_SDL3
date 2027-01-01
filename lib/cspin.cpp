/* ########################################################################

   LXRAD -  GUI for X programing

   ########################################################################

   Copyright (c) : 2001-2020  Luis Claudio Gamboa Lopes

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

#include"../include/cspin.h"

#include<ctype.h>
#include<errno.h>
#include<limits.h>
#include<stdlib.h>

static bool
ParseIntText (const lxString & text, int & value)
{
  const char *start = text.c_str ();
  char *end = NULL;
  long parsed;

  while ((*start != '\0') && isspace ((unsigned char)*start))
    start++;
  if (*start == '\0')
    return false;

  errno = 0;
  parsed = strtol (start, &end, 10);
  if ((end == start) || (errno == ERANGE) || (parsed < INT_MIN) || (parsed > INT_MAX))
    return false;

  while ((*end != '\0') && isspace ((unsigned char)*end))
    end++;
  if (*end != '\0')
    return false;

  value = (int)parsed;
  return true;
}

// CSpin_____________________________________________________________

CSpin::CSpin (void)
{
  Value=50;				
  Min=0;
  Max=100;
  Inc=1;
  LastEventValue=Value;
  EvOnChangeSpin=NULL;
  
  SetClass ("CSpin");
  edit1.SetText ("");
  edit1.SetFont (FontName);
  edit1.SetReadOnly (false);
  edit1.SetFOwner (this);
  edit1.EvKeyboardPress = EVKEYBOARDPRESS & CSpin::EditKeyPress;
  edit1.EvOnFocusOut = EVONFOCUSOUT & CSpin::EditFocusOut;

  tbutton1.SetFOwner (this);
  tbutton1.EvMouseButtonPress = EVMOUSEBUTTONPRESS & CSpin::TButtonPress1;
  
  tbutton2.SetFOwner (this);
  tbutton2.EvMouseButtonPress = EVMOUSEBUTTONPRESS & CSpin::TButtonPress2;

  SetX (10);
  SetY (10);
  SetHeight (20);
  SetWidth (80);
  CreateChild (&edit1);
  CreateChild (&tbutton1);
  CreateChild (&tbutton2);
  SetValue (Value);
}

CSpin::~CSpin (void)
{
}

int
CSpin::Create (CControl * control)
{
  return CControl::Create (control);
}

void
CSpin::SetWidth (unsigned width)
{
  if (Width == width) return;
  edit1.SetX (0);
  edit1.SetWidth (width - GetHeight () - 1);
  tbutton1.SetX (width - GetHeight ());
  tbutton1.SetWidth (GetHeight ());
  tbutton2.SetX (width - GetHeight ());
  tbutton2.SetWidth (GetHeight ());

  CControl::SetWidth (width);
};

void
CSpin::SetHeight (unsigned height)
{
  if (Height == height)return;
  edit1.SetY (0);
  edit1.SetHeight (height);
  tbutton1.SetY (0);
  tbutton1.SetHeight (height/2);
  tbutton2.SetY (height/2);
  tbutton2.SetHeight (height/2);
  CControl::SetHeight (height);
};

void
CSpin::Draw ()
{
  if ((!Visible)||(Paint == NULL))
    return;
  
  SDL_Point points[3];
  points[0].x= 3;
  points[0].y= tbutton1.GetHeight ()-6;;
  points[1].x= tbutton1.GetWidth () -6;
  points[1].y=points[0].y;
  points[2].x=((tbutton1.GetWidth ()-3)/2.0) ;
  points[2].y=3;
  
  tbutton1.Xpm->Canvas.Init();
  tbutton1.Xpm->Canvas.SetColor(Color);
  tbutton1.Xpm->Canvas.Rectangle (1,0,0,tbutton1.GetWidth (),tbutton1.GetHeight ());
  tbutton1.Xpm->Canvas.SetColor(0,0,0);
  tbutton1.Xpm->Canvas.Polygon (1,points,3);
  tbutton1.Xpm->Canvas.End ();
  
  points[0].x= 3;
  points[0].y= 3;
  points[1].x= tbutton2.GetWidth () -6;
  points[1].y=3;
  points[2].x=((tbutton2.GetWidth ()-3)/2.0) ;
  points[2].y=tbutton2.GetHeight ()-6;
  
  tbutton2.Xpm->Canvas.Init();
  tbutton2.Xpm->Canvas.SetColor(Color);
  tbutton2.Xpm->Canvas.Rectangle (1,0,0,tbutton2.GetWidth (),tbutton2.GetHeight ());
  tbutton2.Xpm->Canvas.SetColor(0,0,0);
  tbutton2.Xpm->Canvas.Polygon (1,points,3);
  tbutton2.Xpm->Canvas.End ();
  
  Paint->InitDraw (this);
  Paint->Pen.SetColor (Color);
  Paint->Rectangle ( 0, 0, Width, Height);
  CControl::Draw ();
};

lxStringList 
CSpin::GetContext (void)
{
  CControl::GetContext ();
  Context.AddLine (xml_out (lxT("Value"), lxT("int"), itoa(GetValue ())));
  Context.AddLine (xml_out (lxT("Min"), lxT("int"), itoa(GetMin ())));
  Context.AddLine (xml_out (lxT("Max"), lxT("int"), itoa(GetMax ())));
  Context.AddLine (xml_out (lxT("EvOnChangeSpin"), lxT("Event"), btoa (GetEv ())));
  return Context;
}

void 
CSpin::SetContext (lxStringList context)
{
  lxString name, type, value;

  CControl::SetContext (context);
  for (unsigned int i = 0; i < context.GetLinesCount (); i++)
    {
      xml_in (Context.GetLine (i), name, type, value);
      if (name.compare (lxT("Value")) == 0)
	SetValue (atoi(value));
      if (name.compare (lxT("Min")) == 0)
	SetMin (atoi(value));
      if (name.compare (lxT("Max")) == 0)
	SetMax (atoi(value));
      if (name.compare (lxT("EvOnChangeSpin")) == 0)
	SetEv (atob (value));
    };
}
  
void 
CSpin::SetValue(int v)
{	
  Value=v;
  LastEventValue=v;
  edit1.SetText(lxString().Printf("%i",Value));  
  if (edit1.GetCursorPos () > edit1.GetText ().size ())
    edit1.SetCursorPos (edit1.GetText ().size ());
}

int 
CSpin::GetValue (void)
{
  return Value;	
}

void 
CSpin::SetMin(int v)
{
  Min=v;	
}

int 
CSpin::GetMin (void)
{
 return Min;	
}

void 
CSpin::SetMax(int v)
{
  Max=v;	
}

int 
CSpin::GetMax (void)
{
  return Max;	
}

void 
CSpin::SetInc(int v)
{
  Inc=v;	
}

int 
CSpin::GetInc (void)
{
  return Inc;	
}

void
CSpin::CommitEdit (void)
{
  int parsed;
  bool valid = ParseIntText (edit1.GetText (), parsed);

  if (valid)
    {
      if (parsed > Max)
	parsed = Max;
      if (parsed < Min)
	parsed = Min;
      Value = parsed;
    }
  edit1.SetText (lxString().Printf ("%i", Value));
  if (edit1.GetCursorPos () > edit1.GetText ().size ())
    edit1.SetCursorPos (edit1.GetText ().size ());

  if (Value != LastEventValue)
    {
      LastEventValue = Value;
      if ((FOwner) && (EvOnChangeSpin))
	(FOwner->*EvOnChangeSpin) (this);
    }
}

void
CSpin::StepValue (int direction)
{
  int oldValue;

  CommitEdit ();
  oldValue = Value;
  Value += (direction * Inc);
  if (Value > Max)
    Value = Max;
  if (Value < Min)
    Value = Min;
  if (Value != oldValue)
    {
      SetValue (Value);
      if ((FOwner) && (EvOnChangeSpin))
	(FOwner->*EvOnChangeSpin) (this);
    }
}

void
CSpin::EditKeyPress (CControl * control, const unsigned int key, const unsigned int hk, unsigned int mask)
{
  switch ((SDL_Keycode)key)
    {
    case SDLK_UP:
      StepValue (1);
      break;
    case SDLK_DOWN:
      StepValue (-1);
      break;
    case SDLK_RETURN:
      CommitEdit ();
      break;
    case SDLK_LEFT:
    case SDLK_RIGHT:
    case SDLK_LSHIFT:
    case SDLK_RSHIFT:
    case SDLK_CAPSLOCK:
      break;
    default:
      {
	int parsed;
	if (ParseIntText (edit1.GetText (), parsed) &&
	    (parsed >= Min) && (parsed <= Max))
	  Value = parsed;
      }
      break;
    }
  Update ();
};

void
CSpin::EditFocusOut (CControl * control)
{
  CommitEdit ();
}

void
CSpin::TButtonPress1 (CControl * control, unsigned int button, unsigned int x, unsigned int y, unsigned int state)
{
  StepValue (1);
};

void
CSpin::TButtonPress2 (CControl * control, unsigned int button, unsigned int x, unsigned int y, unsigned int state)
{
  StepValue (-1);
};
