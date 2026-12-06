/** @file flower.cc
 *  @brief Implementación de la clase Flower
 */


 #include "flower.hh"
 using namespace std;
 using namespace pro2;
 
 const int _ = -1;          // Transparencia

 const int h = 0x1B5E20;    // verde oscuro 
 const int l = 0x468436;    // l verde flojo
 const int r =  0xffffff;    // rosa
 const int d = 0xFFEB3B;    // amarillo 
 const int a = 0xFBC02D;    // amarillo fuerte
 const int p = 0xffffff;    // rosa distinto
  
 // clang-format off
 
 const vector<vector<int>> Flower::flower_sprite_normal_ = {
    {
     
        {_, _, _, _, _, _, _, _, _, _, _},
        {_, _, _, _, r, r, r, r, _, _, _},
        {_, _, _, r, p, d, d, p, p, _, _},
        {_, _, _, p, p, d, d, p, p, _, _},
        {_, _, _, r, r, r, r, r, p, _, _},
        {_, _, _, _, _, r,r, _, _, _, _ },
        {_, _, _, _, _, h, h, h, _, _, _},
        {_, _, _, _, _, h, l, l, h, _, _},
        {_, _, _, _, _, l, h, h, h, _, _},
        {_, _, _, _, _, l, _, _, _, _, _},
        {_, _, _, _, _, l, _, _, _, _, _},
        {_, _, _, _, _, l, _, _, _, _, _}
     
    }
};
 
 // clang-format on
 
 void Flower::paint_flower(pro2::Window& window) const {
     Pt topleft = Pt({pos_.x-5,pos_.y-11});
     paint_sprite(window, topleft, flower_sprite_normal_, false);
 }
 
 
 
 
 