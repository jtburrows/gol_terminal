#include <iostream>
#include <gol.hpp>
#include <sys/ioctl.h>
#include <unistd.h>

int main()
{
  setlocale(LC_ALL, "");
  GOL wow;

  wow.initialize();
  wow.run();

  notcurses_stop(wow.nc);
  return 0;
  }

