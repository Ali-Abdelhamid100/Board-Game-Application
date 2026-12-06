#include "NumericalBoard.h"

// check if a player has won
bool NumericalBoard::is_win(const bgf::Player<int>& player) const{
// check all rows 
for (int i=0 ; i < rows ; i++){
    int sum = 0;
    bool valid = true;

for (int j=0 ; j < columns; j++ ){
    int value = board[i][j];
  if (value == BLANK)  {
    valid = false;
    break;
  }
  sum += value;
}
if (valid && sum == 15){
    return true;
}
}
// check all columns
for(int j=0 ; j < columns ; j++){
    int sum = 0;
    bool valid = true;
for (int i=0 ; i < rows ; i++ ){
    int value = board[i][j];
   if (value == BLANK){
    valid = false;
    break;
   } 
   sum += value;
} 
if (valid && sum == 15){
    return true;
}   
} 
// check main diagonal
int sum = 0;
bool valid = true ;
for (int i=0 ; i < rows ; i++ ){
    int value = board[i][i];
    if (value == BLANK){
        valid = false;
        break;
    }
    sum += value;
}
if(valid && sum == 15){
    return true;
}
// check secondary digonal
sum = 0;
valid = true;
for(int i=0 ; i < rows ; i++ ){
    int value = board[i][columns -1 -i];
    if (value == BLANK){
        valid = false;
        break;
    }
    sum += value;
}
if (valid && sum == 15){
    return true;
}
return false;
}
// check if game is a draw
bool NumericalBoard::is_draw(const bgf::Player<int>&player) const{
    return get_valid_moves(1).empty() && get_valid_moves(2).empty() && !is_win(player);
    
}