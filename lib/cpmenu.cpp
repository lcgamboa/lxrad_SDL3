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


#include"../include/cpmenu.h"
#include"../include/cmenu.h"
#include"../include/capplication.h"

// CPMenu----------------------------------------------------------

CPMenu::CPMenu (void)
{
  CanFocus = false;
  //PixmapBuffer=true;
  SetBorder (0);
  SetX (1);
  SetY (1);
  SetHeight (10);
  SetWidth (10);
  NextItemY = 0;
  MouseEntered = false;
  HasOpener = false;
  OpenerX = 0;
  OpenerY = 0;
  OpenerW = 0;
  OpenerH = 0;
  OpenerControl = NULL;
  SetClass ("CPMenu");
  SetVisible (false);
  SetOverrideRedirect (true);
  SetSaveUnder (true);
  CanVisible = false;
  SetCanExecuteEvent (false);
  #ifdef _ONEWIN
  OverWin=true;
  #endif
}

void
CPMenu::SetOpenerRect(int x, int y, unsigned int w, unsigned int h)
{
  OpenerX = x;
  OpenerY = y;
  OpenerW = w;
  OpenerH = h;
  HasOpener = true;
  MouseEntered = false;
}

void
CPMenu::SetOpenerControl(CControl *opener)
{
  OpenerControl = opener;
}

void
CPMenu::ResetItems(void)
{
  for (int i = 0; i <= ChildCount; i++)
   {
    CItemMenu *item = dynamic_cast<CItemMenu *> (Child[i]);
    if (item)
     item->ResetPointer ();
   }
}

void
CPMenu::ClearOpener(void)
{
  HasOpener = false;
  MouseEntered = false;
  if (OpenerControl)
   {
    CControl *opener = OpenerControl;
    OpenerControl = NULL;
    opener->pointer_out ();
   }
}

void
CPMenu::CloseMenu(void)
{
  ResetItems ();
  ClearOpener ();
  HideExclusive ();
}

int
CPMenu::Create (CControl * control)
{
  CMenu *Menu = dynamic_cast < CMenu * >(control);
    
  int ret = CWindow::Create (control);
  
  if((IMenu.GetSubMenu() != this)&& Menu)
  {
    IMenu.SetFOwner(FOwner);
    IMenu.SetName(Name);
    IMenu.SetSubMenu(this);
    Menu->CreateChild(&IMenu);
    //Menu->DestroyChild(this);
    //FOwner->CreateChild(this);
  }

  return ret;
}

void
CPMenu::Draw (void)
{

  if ((!Visible)||(Paint == NULL))
    return;
#ifndef _ONEWIN      
  unsigned int w_old=Width;
  unsigned int h_old=Height;
#endif
NextItemX = 0;
 NextItemY = 0;
 if (ChildCount >= 0)
  {
   if (ChildCount < 30)
    {
     Height = ((ChildCount + 1) * (((CItemMenu *) Child[0])->GetTextHeight () + 4)) + 8;
    }
   else
    {
     Height = (30 * (((CItemMenu *) Child[0])->GetTextHeight () + 4)) + 8;
    }
  }
 else
  {
   Height = 1;
  }
 Width = 1;
  for (int a = 0; a <= ChildCount; a++)
    if (((CItemMenu *) Child[a])->GetTextWidth () + 4 > Width)
      Width = ((CItemMenu *) Child[a])->GetTextWidth () + 8;

 Width *= ((ChildCount / 30) + 1);

  if (WWindow != NULL)
    {
      Paint->InitDraw (this);
#ifndef _ONEWIN      
      if((w_old != Width)||(h_old != Height)) 
        SDL_SetWindowSize( WWindow, Width, Height);
#endif
      //CreatePixmap();
      Paint->Pen.SetColor (Color);
      Paint->Rectangle ( 2, 2, Width - 2, Height - 2);
      Paint->RaiserFrame ( 0, 0, Width, Height);
      
      CWindow::Update ();      
    }
}

void 
CPMenu::SetMenuItems (lxString menuitems)
{
  MenuItems=menuitems;
};

void 
CPMenu::SetText (lxString text)
{
  IMenu.SetText(text);
};


lxString 
CPMenu::GetMenuItems (void)
{
  return MenuItems;
};


lxStringList
CPMenu::GetContext (void)
{
  CControl::GetContext ();
  
  Context.AddLine ("MenuItems=" + GetMenuItems() + ";MenuItems");
  
  for (unsigned int i = 0; i < Context.GetLinesCount(); i++)
  {
  if(Context.GetLine(i).find("PopupMenu") == 0)
    Context.DelLine(i);
  };
  
  return Context;
};

void
CPMenu::SetContext (lxStringList context)
{
  Erase ();
  CControl::SetContext (context);
  for (unsigned int i = 0; i < context.GetLinesCount (); i++)
    {
      lxString line = Context.GetLine (i);
      lxString arg;
      eqparse (line, arg);
      
      if (line.compare ("MenuItens") == 0)
         SetMenuItems(arg);
     };
  Draw ();
};


//events
bool
CPMenu::WEvents(SDL_Event WEvent)
{
#ifdef _ONEWIN
 if ((WEvent.type == SDL_EVENT_MOUSE_MOTION) && (Application->GetModalWindow () == this))
  {
   double scale = Application->GetUserScale ();
   int mx = (int) (WEvent.motion.x / scale);
   int my = (int) (WEvent.motion.y / scale);

   CalcRXY ();
   bool inside = (mx >= RX) && (mx <= (int) (RX + Width)) &&
                 (my >= RY) && (my <= (int) (RY + Height));

   if (inside)
    {
     MouseEntered = true;
    }
   else
    {
     bool over_opener = HasOpener && !MouseEntered &&
                        (mx >= OpenerX) && (mx <= (int) (OpenerX + OpenerW)) &&
                        (my >= OpenerY) && (my <= (int) (OpenerY + OpenerH));
     if (!over_opener)
      {
       MouseEntered = false;
       HasOpener = false;
       on_leave ();
       return true;
      }
    }
  }
#endif
 return CWindow::WEvents (WEvent);
}

void
CPMenu::button_press (SDL_Event event)
{
 /*
  HideExclusive ();
  CControl::button_press (event);
 */
};

void
CPMenu::on_leave (void)
{
  CloseMenu ();
  CWindow::on_leave ();
};
