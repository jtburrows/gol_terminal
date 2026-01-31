#include <gol.hpp>
#include <iostream>
#include <sys/ioctl.h>
#include <unistd.h>
#include <ctime>
#include <termios.h>

GOL::GOL(){
  probability = .3;
  birthRules[3] = true;
  survivalRules[2] = true;
  survivalRules[3] = true;
  cellColors.r = 0;
  cellColors.g = 200;
  cellColors.b = 200;
  microsecondDelay = 32000;
  addNoiseInterval = 30;
}

void GOL::setColor(ncplane* stdplane, int r, int g, int b){
  ncplane_set_fg_rgb8(stdplane, r, g, b);
}

void GOL::initialize(){
  std::srand(std::time(0));

  struct winsize w;
  ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);

  this->rows = w.ws_row * ROWSPERTERMINAL;
  this->cols = w.ws_col;

  this->board.resize(this->rows * this->cols);
  this->newBoard.resize(this->rows * this->cols);
  for (int i = 0; i < this->rows; i++){
    for (int j = 0; j < this->cols; j++){
      if (static_cast<double>(std::rand()) / RAND_MAX <= this->probability){
        this->board[i*this->cols + j] = true;
      }
      else{
        this->board[i*this->cols + j] = false;
      }
    }
  }
 
  notcurses_options ncopt;
  memset(&ncopt, 0, sizeof(ncopt));
  this->nc = notcurses_init(&ncopt, stdout);
  this->stdplane = notcurses_stdplane(nc);
  setColor(stdplane, this->cellColors.r, this->cellColors.g, this->cellColors.b);
}

int mod(int a, int m){
  return ((a%m) + m) % m;
}

int GOL::check_neighbors(int i, int j){
 int total = 0;

 total += board[mod((i - 1),this->rows) * this->cols + mod((j - 1), this->cols)];
 total += board[mod((i - 1), this->rows) * this->cols + mod((j), this->cols)];
 total += board[mod((i - 1), this->rows) * this->cols + mod((j + 1), this->cols)];
 total += board[mod((i), this->rows) * this->cols + mod((j - 1), this->cols)];
 total += board[mod((i), this->rows) * this->cols + mod((j + 1), this->cols)];
 total += board[mod((i + 1), this->rows) * this->cols + mod((j - 1), this->cols)];
 total += board[mod((i + 1), this->rows) * this->cols + mod((j), this->cols)];
 total += board[mod((i + 1), this->rows) * this->cols + mod((j + 1), this->cols)];
 
 return total;
}

void GOL::step(){
  for (int i = 0; i < this->rows; i++){
    for (int j = 0; j < this->cols; j++){
      bool current = board[i * this->cols + j];
      int total = check_neighbors(i,j);

      if (current) { this->newBoard[i * this->cols + j] = survivalRules[total]; }
      else { this->newBoard[i * this->cols + j] = birthRules[total]; }
    }
  }

  board = newBoard;
}

void GOL::drawscreen(){
  for (int i = 0; i < this->rows / ROWSPERTERMINAL; i++){
    for (int j = 0; j < this->cols; j++){
      bool val1 = board[(i*ROWSPERTERMINAL) * this->cols + j];
      bool val2 = board[(i*ROWSPERTERMINAL + 1) * this->cols + j];
      const char* toPrint;
      if (val1 && val2){ toPrint = "\u2588";}
      else if (val1) { toPrint = "\u2580";}
      else if (val2) { toPrint = "\u2584";}
      else{ toPrint = " ";}
      ncplane_putegc_yx(stdplane, i, j, toPrint, nullptr);
    }
  }
}

void GOL::addNoise(){
  std::srand(time(NULL));

  int NUMCLUSTERSMAX = 3;
  int numClusters = rand() % NUMCLUSTERSMAX + 1;

  for (int i = 0; i < numClusters; i++){
    int ypos = rand() % (this->rows - 2);
    int xpos = rand() % (this->cols - 2);

    for (int yrange = 0; yrange < 3; yrange++){
      for (int xrange = 0; xrange < 3; xrange++){
        float prob = rand() / RAND_MAX;
        if (prob <= this->probability){
          this->board[(ypos + yrange) * this->cols + xpos + xrange] = true;
        }
      }
    }
  }
}

void GOL::run(){
  ncinput ni;

  int i = 0;
  while(true){
    // clear screen
    ncplane_erase(stdplane);

    // take a step of the game of life
    this->step();

    // draw new screen for game and render it
    this->drawscreen();
    notcurses_render(nc);
    usleep(microsecondDelay);
    
    i++;
    if (i % addNoiseInterval == 0){
      this->addNoise();
      i = 0;
    }

    // check for input to close the program
    char32_t key = notcurses_get_nblock(nc, &ni);
    if (key == 'q' || (key == 'C' && (ni.modifiers & NCKEY_MOD_CTRL))) {break;}
  }
  this->drawscreen();
}

void drawgame(){
  
}
