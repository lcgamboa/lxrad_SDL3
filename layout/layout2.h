#ifndef CWINDOW2
#define CWINDOW2

#include"../include/lxrad.h"

class CWindow2:public CWindow
{
public:
  virtual bool WEvents (XEvent WEvent);
  lxString getalign (CAlign align);
  CControl *NewControl (lxString cclass, unsigned int x, unsigned int y);
  lxString WriteEvents (lxString name, lxString event);
  lxString WriteControlEvents (lxString name, lxString event);
  lxStringList linesbak;
  void Draw(void);
  void Reset (void);
  void MakeList (bool prompt);
  bool testline(lxString line);
  void MakeProject (lxString basename);
  bool LoadProject (lxString dirname, lxString filename);
  void ListPropierties (CControl * control);
  void SCreateChild(CControl * control);
  void GKeyboardPress (CControl * control, unsigned int key, unsigned int x, unsigned int y,
		       unsigned int mask);
  void Window2MouseButtonClick (CControl * control, unsigned int button, unsigned int x,
				unsigned int y, unsigned int state);
  void GMouseButtonPress (CControl * control, unsigned int button, unsigned int x, unsigned int y,
			  unsigned int state);
  void GMouseButtonRelease (CControl * control, unsigned int button, unsigned int x, unsigned int y,
			    unsigned int state);
  void GMouseMove (CControl * control, unsigned int x, unsigned int y);
  
    CWindow2 (void);
   ~CWindow2 (void);
};

extern CWindow2 Window2;

lxString space2underline(lxString str);

#endif
