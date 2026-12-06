/** @file butterfly.cc
 *  @brief Implementación de la clase Butterfly
 */


#include "butterfly.hh"
using namespace std;
using namespace pro2;

const int _ = -1;          // Transparencia

const int h = 0x212121;    // Negro 
const int A = 0x9C27B0;    // Morado medio
const int B = 0xBA68C8;    // Lavanda
const int C = 0xCE93D8;    // Lila 
const int D = 0x7E57C2;    // Violeta 
 
// clang-format off

const vector<vector<int>> Butterfly::butterfly_sprite_normal_ = {
    {
        {_, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, h, h, _, _, _, _, h, h, _, _},
        {_, h, A, h, _, _, _, _, h, A, h, _},
        {h, B, A, B, h, _, _, h, B, A, B, h},
        {h, C, B, A, h, h, h, h, A, B, C, h},
        {h, D, C, B, h, h, h, h, B, C, D, h},
        {_, h, D, C, B, h, h, B, C, D, h, _},
        {_, _, h, D, C, h, h, C, D, h, _, _},
        {_, _, _, h, h, h, h, h, h, _, _, _},
        {_, _, h, B, D, h, h, D, B, h, _, _},
        {_, h, C, B, A, h, h, A, B, C, h, _},
        {_, h, D, C, B, h, h, B, C, D, h, _},
        {h, A, D, C, B, h, h, B, C, D, A, h},
        {h, B, A, D, h, _, _, h, D, A, B, h},
        {_, h, B, C, h, _, _, h, C, B, h, _},
        {_, _, h, h, h, _, _, h, h, h, _, _}
    }
};




const int O1 = 0xFF9800;   // Naranja intenso
const int O2 = 0xFFB74D;   // Naranja claro
const int O3 = 0xFFCC80;   // Naranja pastel
const int O4 = 0xE65100;   // Naranja oscuro

// clang-format off
const vector<vector<int>> Butterfly::butterfly_sprite_special_ = {
    {
        {_, _, _, _, _, _, _, _, _, _, _, _},
        {_, _, h, h, _, _, _, _, h, h, _, _},
        {_, h, O4, h, _, _, _, _, h, O4, h, _},  // Alas superiores (oscuro)
        {h, O1, O4, O1, h, _, _, h, O1, O4, O1, h},
        {h, O2, O1, O4, h, h, h, h, O4, O1, O2, h},
        {h, O3, O2, O1, h, h, h, h, O1, O2, O3, h},
        {_, h, O3, O2, O1, h, h, O1, O2, O3, h, _},
        {_, _, h, O3, O2, h, h, O2, O3, h, _, _},
        {_, _, _, h, h, h, h, h, h, _, _, _},
        {_, _, h, O1, O3, h, h, O3, O1, h, _, _},  // Alas inferiores
        {_, h, O2, O1, O4, h, h, O4, O1, O2, h, _},
        {_, h, O3, O2, O1, h, h, O1, O2, O3, h, _},
        {h, O4, O3, O2, O1, h, h, O1, O2, O3, O4, h},
        {h, O1, O4, O3, h, _, _, h, O3, O4, O1, h},
        {_, h, O1, O2, h, _, _, h, O2, O1, h, _},
        {_, _, h, h, h, _, _, h, h, h, _, _}
    }
};


// clang-format on

void Butterfly::paint_butterfly(pro2::Window& window) const {
    Pt topleft = Pt({pos_.x-6,pos_.y-7});
    if (special_) paint_sprite(window, topleft, butterfly_sprite_special_, false);
    else paint_sprite(window, topleft, butterfly_sprite_normal_, false);
}

void Butterfly::update_butterfly(pro2::Window& window){
    float angle = window.frame_count()/(2*M_PI);
    
    if (move_ == horizontal){
        pos_.x = mid_.x + dist_*sin(angle/2);
    }

    if (move_ == vertical){
        pos_.y = mid_.y + dist_*sin(angle/2);
    }
}


   


