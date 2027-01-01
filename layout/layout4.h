#ifndef CWINDOW4
#define CWINDOW4

#include"../include/lxrad.h"

class CWindow4:public CWindow
{
public:
  CWindow4 (void);
  void checkboxclick (CControl * control, unsigned int button, unsigned int x, unsigned int y,
		      unsigned int state);
};

extern CWindow4 Window4;

#endif
