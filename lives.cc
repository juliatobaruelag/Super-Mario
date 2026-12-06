/**  
 * @file lives.cc  
 * @brief Implementación de la Clase Lives.
 */  


#include "lives.hh"
using namespace std;
using namespace pro2;

const int _ = -1;          // Transparencia

const int R = 0xd61b1b;    // Rojo (relleno)
const int r = 0x000000;    // Rojo (relleno)


vector<vector<int>> heart_sprite = {
    { _, _, r, r, _, _, _, r, r, _, _ },
    { _, r, R, R, r, _, r, R, R, r, _ },
    { r, R, R, R, R, r, R, R, R, R, r },
    { r, R, R, R, R, R, R, R, R, R, r },
    { r, R, R, R, R, R, R, R, R, R, r },
    { r, R, R, R, R, R, R, R, R, R, r },
    { _, r, R, R, R, R, R, R, R, r, _ },
    { _, _, r, R, R, R, R, R, r, _, _ },
    { _, _, _, r, R, R, R, r, _, _, _ },
    { _, _, _, _, r, R, r, _, _, _, _ },
    { _, _, _, _, _, r, _, _, _, _, _ }
};

    
void Lives::paint_lives(pro2::Window& window, pro2::Pt pos) const{
    int width=11;
    int height=11;
    for (int i=0; i<numlives_; ++i){
        pro2::Pt top_left = {pos.x - width/2 + i * (width + 4), pos.y - height/2 + 1}; 
        paint_sprite(window, top_left, heart_sprite, false);

    }
};

 








   
