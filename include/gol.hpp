#pragma once

#include <vector>
#include <notcurses/notcurses.h>


struct rgb{
  public:
  int r;
  int g;
  int b;
};

/*
 * Class to run Conway's Game of Life simulation
 * 
 * TODO
 * - Add function to add variability if simulation
 *   has gotten too stable
 *    - add interval to add noise
 *    - if it is, then select some subregion
 *      and randomize the cells therein
 * - Define necessary functions
 *  % - get size of game world and set size of game board
 *  %  - simulate step of game of Life
 *    - Resize screen and adjust board accordinly
 *  %  - Draw screen using unicode half blocks
 *  %  - Create run loop for simulation
 *        - Check screen resize and set new board up
 *  %      - Take step in simulation and draw screen
 *  %      - Have loop account for max simulation speed per second
 *          - Use some sort of clock timing mechanism to limit loop rate
 *  %      - Run the game in main.cpp
 */
class GOL {
  public:
    std::vector<bool> board;
    std::vector<bool> newBoard;
    float probability;
    int rows;
    int cols;
    int ROWSPERTERMINAL = 2;
    struct notcurses* nc;
    struct ncplane* stdplane;
    int microsecondDelay;
    int addNoiseInterval;

    rgb cellColors;

    bool birthRules[9] = {false};
    bool survivalRules[9] = {false};

    GOL();

    void initialize();
    
    void run();

    void setColor(ncplane* stdplane, int r, int g, int b);

    int check_neighbors(int i, int j);

    void step();

    void addNoise();

    bool checkScreenResize();
    void resize();

    void drawscreen();
};
