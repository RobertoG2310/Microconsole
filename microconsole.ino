#include "LedControl.h"

#define LED_MAX 8
#define LED_MIN 0

#define X_PIN 0
#define Y_PIN 1

#define JOYSTICK_SENSITIVITY 256
#define JOYSTICK_MAX 1024

//definining the range for the +ve end of the joystick
int joystickRange = JOYSTICK_MAX - JOYSTICK_SENSITIVITY;
int joystickCentre = 1024/2;

//defining ports used for LED
LedControl lc=LedControl(12,10,11,1);

int grid[LED_MAX][LED_MAX] = {0};

//int playerCoords[2] = {0, 0}; //used as a reference point for the head
int playerCoords[LED_MAX * LED_MAX][2] = {0, 0};
int fruitCoords[LED_MAX * LED_MAX][2] = {4, 5};

int snake_size = 1;
int num_fruit = 1;

//resets the location of a fruit based on its index

//NOTE: might be more efficient to disclude from random rather than checking after
void resetFruit(int ind){
  int fx, fy;
  bool viable_location = false;
  while (!viable_location){
    fx = random(0, LED_MAX);
    fy = random(0, LED_MAX);

    viable_location = true;

    for (int i=0; i< snake_size; i++){
      if (playerCoords[i][0] == fx && playerCoords[i][1] == fy){
        viable_location = false;
      }
    }
  }

  fruitCoords[ind][0] = fx;
  fruitCoords[ind][1] = fy;
}

//checks if the player interacts with a fruit
void checkFruit(int x, int y){
  for (int i=0; i < num_fruit; i++){
    if (fruitCoords[i][0] == x && fruitCoords[i][1] == y){
      snake_size++;
      resetFruit(i);

    }
  }
}

void (*GameOver)(void) = 0;

void checkGameOver(){
  if (snake_size > 1){
    //head coordinates
    int hx = playerCoords[0][0];
    int hy = playerCoords[0][1];

    for (int i =1; i < snake_size; i++){
      if (hx == playerCoords[i][0] && hy == playerCoords[i][1]){
        GameOver();
      }
    }
  }
}



//void updateGrid(int x, int y, int size){
void updateGrid(){
  //resets grid
  memset(grid, 0, sizeof(grid));

  //updates snake location for all parts (head + body)
  for (int i=0; i < snake_size; i++){
    //int curr[2] = {};
    //curr[2] = playerCoords[i];
    //grid[curr[0]][curr[1]] = 1;
    grid[playerCoords[i][0]][playerCoords[i][1]] = 1;

    /*
    Serial.println();
    Serial.print("player grid value: ");
    Serial.print(grid[playerCoords[i][0]][playerCoords[i][1]]);
    */
  }

  //updates location for fruit
  for (int i = 0; i < num_fruit; i++){
    grid[fruitCoords[i][0]][fruitCoords[i][1]] = 1;
  }
}

void updateBody(int newx, int newy, int size){
  if (size < snake_size){
    updateBody(playerCoords[size-1][0], playerCoords[size-1][1], size+1);
  }

  playerCoords[size-1][0] = newx;
  playerCoords[size-1][1] = newy;

}

void updateHead(int ix, int iy){
  int x = 0;
  int y = 0;

  //TODO: Add Support for only 1 direction at a time i.e. no diagonal movements

  //horizontal movement: x
  if (abs(ix-joystickCentre) >= abs(iy-joystickCentre)){
     //RIGHT
    if (ix >= (joystickRange)){
      x = 1;
    }

    //LEFT
    else if (ix <= JOYSTICK_SENSITIVITY){
      x = -1;
    }
  }

  else{
    //NOTE: Y input is inverted i.e. 1000 = down and 0 = up

    //UP
    if(iy <= JOYSTICK_SENSITIVITY){
      y = -1;
    }

    //DOWN
    else if (iy >= (joystickRange)){
      y = 1;
    }
  }
 

  

  //resets last point
  //grid[playerCoords[1]][playerCoords[0]] = 0;

  int new_x = playerCoords[0][0] + x;
  int new_y = playerCoords[0][1] + y;

  //checks if coordinates are out of range
  if (playerCoords[0][0] > (LED_MAX-1)){
    new_x = 0;
  }
  if (playerCoords[0][0] < 0){
    new_x = LED_MAX - 1;  
  }

  if (playerCoords[0][1] > (LED_MAX - 1)){
    new_y = 0;
  }
  if (playerCoords[0][1] < 0){
    new_y = LED_MAX - 1;  
  }

  checkFruit(new_x, new_y);

  if (snake_size > 1 && (playerCoords[0][0] != new_x || playerCoords[0][1] != new_y)){
    updateBody(playerCoords[0][0], playerCoords[0][1], 2);
  }
  //grid[new_x][new_y] = 1;

  playerCoords[0][0] = new_x;
  playerCoords[0][1] = new_y;

  /*
  Serial.println();
  Serial.print("player at ");
  Serial.print(playerCoords[0][0]);
  Serial.print(" ");
  Serial.print(playerCoords[0][1]);
  */
}

void updateLEDGrid(){
  for (int row =0; row < LED_MAX; row++){
    byte currByte = 0;
    for(int col =0; col < LED_MAX; col++){
      bitWrite(currByte, (LED_MAX - 1) - col, grid[row][col]);
    }
    lc.setRow(0, row, currByte);
  }
}


void setup(){
  Serial.begin(9600);
  lc.shutdown(0, false);

}

void loop(){
  updateHead(analogRead(Y_PIN), analogRead(X_PIN));
  checkGameOver();
  updateGrid();
  updateLEDGrid();

  delay(90); //60-90 for normal use and 120-240 for testing
}