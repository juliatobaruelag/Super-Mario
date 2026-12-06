/** @file utils.cc
 *  @brief Implementación de la classe utils
 */


#include "utils.hh"
using namespace std;

namespace pro2 {

void paint_hline(pro2::Window& window, int xini, int xfin, int y, Color color) {
    for (int x = xini; x <= xfin; x++) {
        window.set_pixel({x, y}, color);
    }
}

void paint_vline(pro2::Window& window, int x, int yini, int yfin, Color color) {
    for (int y = yini; y <= yfin; y++) {
        window.set_pixel({x, y}, color);
    }
}

void paint_sprite(pro2::Window&              window,
                  pro2::Pt                   orig,
                  const vector<vector<int>>& sprite,
                  bool                       mirror) {
    for (int i = 0; i < sprite.size(); i++) {
        const vector<int>& line = sprite[i];
        for (int j = 0; j < line.size(); j++) {
            const int _j = mirror ? line.size() - j - 1 : j;
            if (line[_j] >= 0) {
                window.set_pixel({orig.x + j, orig.y + i}, line[_j]);
            }
        }
    }
}
}

void paint_rect(pro2::Window& window, pro2::Rect& rect, pro2::Color color){
    for (int x=rect.left; x<=rect.right; ++x){
        paint_vline(window, x, rect.top, rect.bottom, color);

        }
    }

void paint_square(pro2::Window& window, pro2::Rect& rect, pro2::Color color, int size){
        //top line
         for (int i=0; i<size; ++i){
             paint_hline(window,rect.left,rect.right,rect.top+i,color);
         }
     
         //bottom line
         for (int i=0; i<size; ++i){
             paint_hline(window,rect.left,rect.right,rect.bottom-1-i,color);
         }
         
         //left line
         for (int i=0; i<size; ++i){
             paint_vline(window,rect.left+i,rect.top,rect.bottom,color);
         }
     
         //right line
         for (int i=0; i<size; ++i){
             paint_vline(window,rect.right-i,rect.top,rect.bottom,color);
         }
} 



bool collide_rect(pro2::Rect& r1, pro2::Rect& r2){
    return !(r1.right < r2.left or r2.right < r1.left or r1.bottom < r2.top or r2.bottom < r1.top);}



// namespace pro2