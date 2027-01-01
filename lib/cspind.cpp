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

#include"../include/cspind.h"

#include<ctype.h>
#include<errno.h>
#include<math.h>
#include<stdlib.h>

static bool
ParseDoubleText (const lxString & text, double & value)
{
  const char *start = text.c_str ();
  char *end = NULL;
  double parsed;

  while ((*start != '\0') && isspace ((unsigned char)*start))
    start++;
  if (*start == '\0')
    return false;

  errno = 0;
  parsed = strtod (start, &end);
  if ((end == start) || (errno == ERANGE) || !isfinite (parsed))
    return false;

  while ((*end != '\0') && isspace ((unsigned char)*end))
    end++;
  if (*end != '\0')
    return false;

  value = parsed;
  return true;
}

// CSpind_____________________________________________________________

CSpind::CSpind (void)
{
  Value=50;				
  Min=0;
  Max=100;
  Inc=1;
  Digits=1;
  LastEventValue=Value;
  EvOnChangeSpinDouble=NULL;
  
  SetClass ("CSpind");
  edit1.SetText ("");
  edit1.SetFont (FontName);
  edit1.SetReadOnly (false);
  edit1.SetFOwner (this);
  edit1.EvKeyboardPress = EVKEYBOARDPRESS & CSpind::EditKeyPress;
  edit1.EvOnFocusOut = EVONFOCUSOUT & CSpind::EditFocusOut;

  tbutton1.SetFOwner (this);
  tbutton1.EvMouseButtonPress = EVMOUSEBUTTONPRESS & CSpind::TButtonPress1;
  
  tbutton2.SetFOwner (this);
  tbutton2.EvMouseButtonPress = EVMOUSEBUTTONPRESS & CSpind::TButtonPress2;

  SetX (10);
  SetY (10);
  SetHeight (20);
  SetWidth (80);
  CreateChild (&edit1);
  CreateChild (&tbutton1);
  CreateChild (&tbutton2);
  SetValue (Value);
}

CSpind::~CSpind (void)
{
}

int
CSpind::Create (CControl * control)
{
  return CControl::Create (control);
}

void
CSpind::SetWidth (unsigned width)
{
  edit1.SetX (0);
  edit1.SetWidth (width - GetHeight () - 1);
  tbutton1.SetX (width - GetHeight ());
  tbutton1.SetWidth (GetHeight ());
  tbutton2.SetX (width - GetHeight ());
  tbutton2.SetWidth (GetHeight ());

  CControl::SetWidth (width);
};

void
CSpind::SetHeight (unsigned height)
{
  edit1.SetY (0);
  edit1.SetHeight (height);
  tbutton1.SetY (0);
  tbutton1.SetHeight (height/2);
  tbutton2.SetY (height/2);
  tbutton2.SetHeight (height/2);
  CControl::SetHeight (height);
};

void
CSpind::Draw ()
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
CSpind::GetContext (void)
{
  //FIXME	
  lxStringList sl;
  printf ("Incomplete: %s -> %s :%i\n", __func__,__FILE__, __LINE__);
  return sl;
}

void 
CSpind::SetContext (lxStringList context)
{
 printf ("Incomplete: %s -> %s :%i\n", __func__,__FILE__, __LINE__);
}
  
void 
CSpind::SetValue(double v)
{	
  Value=v;
  LastEventValue=v;
  edit1.SetText(lxString().Printf("%.*lf",Digits,Value));  
  if (edit1.GetCursorPos () > edit1.GetText ().size ())
    edit1.SetCursorPos (edit1.GetText ().size ());
}

double 
CSpind::GetValue (void)
{
  return Value;	
}

void 
CSpind::SetMin(double v)
{
  Min=v;	
}

double 
CSpind::GetMin (void)
{
 return Min;	
}

void 
CSpind::SetMax(double v)
{
  Max=v;	
}

double 
CSpind::GetMax (void)
{
  return Max;	
}

void 
CSpind::SetInc(double v)
{
  Inc=v;	
}

double 
CSpind::GetInc (void)
{
  return Inc;	
}

void 
CSpind::SetDigits(int v)
{
  Digits=v;
  SetValue(Value);
}

int 
CSpind::GetDigits(void)
{
  return Digits;	
}

void
CSpind::CommitEdit (void)
{
  double parsed;
  bool valid = ParseDoubleText (edit1.GetText (), parsed);

  if (valid)
    {
      if (parsed > Max)
	parsed = Max;
      if (parsed < Min)
	parsed = Min;
      Value = parsed;
    }
  edit1.SetText (lxString().Printf ("%.*lf", Digits, Value));
  if (edit1.GetCursorPos () > edit1.GetText ().size ())
    edit1.SetCursorPos (edit1.GetText ().size ());

  if (Value != LastEventValue)
    {
      LastEventValue = Value;
      if ((FOwner) && (EvOnChangeSpinDouble))
	(FOwner->*EvOnChangeSpinDouble) (this);
    }
}

void
CSpind::StepValue (int direction)
{
  double oldValue;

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
      if ((FOwner) && (EvOnChangeSpinDouble))
	(FOwner->*EvOnChangeSpinDouble) (this);
    }
}

void
CSpind::EditKeyPress (CControl * control, const unsigned int key, const unsigned int hk, unsigned int mask)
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
	double parsed;
	if (ParseDoubleText (edit1.GetText (), parsed) &&
	    (parsed >= Min) && (parsed <= Max))
	  Value = parsed;
      }
      break;
    }
  Update ();
};

void
CSpind::EditFocusOut (CControl * control)
{
  CommitEdit ();
}

void
CSpind::TButtonPress1 (CControl * control, unsigned int button, unsigned int x, unsigned int y, unsigned int state)
{
  StepValue (1);
};

void
CSpind::TButtonPress2 (CControl * control, unsigned int button, unsigned int x, unsigned int y, unsigned int state)
{
  StepValue (-1);
};
