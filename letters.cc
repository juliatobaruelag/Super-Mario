/** @file letters.cc
 *  @brief Implementación de las funciones para pintar letras y números en pantalla
 */

#include "letters.hh"
using namespace std;


    const int _ = -1;          // Transparencia
    const int r = 0x212121;    // Negro mate (borde y cuerpo)

vector<vector<vector<int>>> sprite_numbers = {

    // Sprite para 0 (5x7 píxeles)
    {
        { r, r, r, r, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, r, r, r, r }
    },
    // Sprite para 1
    {
        { _, _, r, _, _ },
        { _, r, r, _, _ },
        { r, _, r, _, _ },
        { _, _, r, _, _ },
        { _, _, r, _, _ },
        { _, _, r, _, _ },
        { r, r, r, r, r }
    },
    // Sprite para 2
    {
        { r, r, r, r, r },
        { _, _, _, _, r },
        { _, _, _, _, r },
        { r, r, r, r, r },
        { r, _, _, _, _ },
        { r, _, _, _, _ },
        { r, r, r, r, r }
    },
    // Sprite para 3
    {
        { r, r, r, r, r },
        { _, _, _, _, r },
        { _, _, _, _, r },
        { r, r, r, r, r },
        { _, _, _, _, r },
        { _, _, _, _, r },
        { r, r, r, r, r }
    },
    // Sprite para 4
    {
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, r, r, r, r },
        { _, _, _, _, r },
        { _, _, _, _, r },
        { _, _, _, _, r }
    },
    // Sprite para 5
    {
        { r, r, r, r, r },
        { r, _, _, _, _ },
        { r, _, _, _, _ },
        { r, r, r, r, r },
        { _, _, _, _, r },
        { _, _, _, _, r },
        { r, r, r, r, r }
    },
    // Sprite para 6
    {
        { r, r, r, r, r },
        { r, _, _, _, _ },
        { r, _, _, _, _ },
        { r, r, r, r, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, r, r, r, r }
    },
    // Sprite para 7
    {
        { r, r, r, r, r },
        { _, _, _, _, r },
        { _, _, _, _, r },
        { _, _, _, _, r },
        { _, _, _, _, r },
        { _, _, _, _, r },
        { _, _, _, _, r }
    },
    // Sprite para 8
    {
        { r, r, r, r, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, r, r, r, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, r, r, r, r }
    },
    // Sprite para 9
    {
        { r, r, r, r, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, r, r, r, r },
        { _, _, _, _, r },
        { _, _, _, _, r },
        { r, r, r, r, r }
    }
};

vector<vector<vector<int>>> sprite_letters = {
    // Letra A
    {
        { _, r, r, r, _ },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, r, r, r, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r }
    },
    // Letra B
    {
        { r, r, r, r, _ },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, r, r, r, _ },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, r, r, r, _ }
    },
    // Letra C
    {
        { _, r, r, r, _ },
        { r, _, _, _, r },
        { r, _, _, _, _ },
        { r, _, _, _, _ },
        { r, _, _, _, _ },
        { r, _, _, _, r },
        { _, r, r, r, _ }
    },
    // Letra D
    {
        { r, r, r, r, _ },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, r, r, r, _ }
    },
    // Letra E
    {
        { r, r, r, r, r },
        { r, _, _, _, _ },
        { r, _, _, _, _ },
        { r, r, r, _, _ },
        { r, _, _, _, _ },
        { r, _, _, _, _ },
        { r, r, r, r, r }
    },
    // Letra F
    {
        { r, r, r, r, r },
        { r, _, _, _, _ },
        { r, _, _, _, _ },
        { r, r, r, _, _ },
        { r, _, _, _, _ },
        { r, _, _, _, _ },
        { r, _, _, _, _ }
    },
    // Letra G
    {
        { _, r, r, r, _ },
        { r, _, _, _, r },
        { r, _, _, _, _ },
        { r, _, r, r, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { _, r, r, r, _ }
    },
    // Letra H
    {
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, r, r, r, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r }
    },
    // Letra I
    {
        { r, r, r, r, r },
        { _, _, r, _, _ },
        { _, _, r, _, _ },
        { _, _, r, _, _ },
        { _, _, r, _, _ },
        { _, _, r, _, _ },
        { r, r, r, r, r }
    },
    // Letra J
    {
        { r, r, r, r, r },
        { _, _, _, r, _ },
        { _, _, _, r, _ },
        { _, _, _, r, _ },
        { r, _, _, r, _ },
        { r, _, _, r, _ },
        { _, r, r, _, _ }
    },
    // Letra K
    {
        { r, _, _, _, r },
        { r, _, _, r, _ },
        { r, _, r, _, _ },
        { r, r, _, _, _ },
        { r, _, r, _, _ },
        { r, _, _, r, _ },
        { r, _, _, _, r }
    },
    // Letra L
    {
        { r, _, _, _, _ },
        { r, _, _, _, _ },
        { r, _, _, _, _ },
        { r, _, _, _, _ },
        { r, _, _, _, _ },
        { r, _, _, _, _ },
        { r, r, r, r, r }
    },
    // Letra M
    {
        { r, _, _, _, r },
        { r, r, _, r, r },
        { r, _, r, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r }
    },
    // Letra N
    {
        { r, _, _, _, r },
        { r, r, _, _, r },
        { r, _, r, _, r },
        { r, _, _, r, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r }
    },
    // Letra O
    {
        { _, r, r, r, _ },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { _, r, r, r, _ }
    },
    // Letra P
    {
        { r, r, r, r, _ },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, r, r, r, _ },
        { r, _, _, _, _ },
        { r, _, _, _, _ },
        { r, _, _, _, _ }
    },
    // Letra Q
    {
        { _, r, r, r, _ },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, r, _, r },
        { r, _, _, r, _ },
        { _, r, r, _, r }
    },
    // Letra R
    {
        { r, r, r, r, _ },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, r, r, r, _ },
        { r, _, r, _, _ },
        { r, _, _, r, _ },
        { r, _, _, _, r }
    },
    // Letra S
    {
        { _, r, r, r, _ },
        { r, _, _, _, r },
        { r, _, _, _, _ },
        { _, r, r, r, _ },
        { _, _, _, _, r },
        { r, _, _, _, r },
        { _, r, r, r, _ }
    },
    // Letra T
    {
        { r, r, r, r, r },
        { _, _, r, _, _ },
        { _, _, r, _, _ },
        { _, _, r, _, _ },
        { _, _, r, _, _ },
        { _, _, r, _, _ },
        { _, _, r, _, _ }
    },
    // Letra U
    {
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { _, r, r, r, _ }
    },
    // Letra V
    {
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { _, r, _, r, _ },
        { _, _, r, _, _ }
    },
    // Letra W
    {
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, _, _, r },
        { r, _, r, _, r },
        { r, _, r, _, r },
        { r, r, _, r, r },
        { r, _, _, _, r }
    },
    // Letra X
    {
        { r, _, _, _, r },
        { r, _, _, _, r },
        { _, r, _, r, _ },
        { _, _, r, _, _ },
        { _, r, _, r, _ },
        { r, _, _, _, r },
        { r, _, _, _, r }
    },
    // Letra Y
    {
        { r, _, _, _, r },
        { r, _, _, _, r },
        { _, r, _, r, _ },
        { _, _, r, _, _ },
        { _, _, r, _, _ },
        { _, _, r, _, _ },
        { _, _, r, _, _ }
    },
    // Letra Z
    {
        { r, r, r, r, r },
        { _, _, _, r, _ },
        { _, _, r, _, _ },
        { _, r, _, _, _ },
        { r, _, _, _, _ },
        { r, _, _, _, _ },
        { r, r, r, r, r }
    }
};



void write_digit(pro2::Window& window, pro2::Pt pos, int num) {
    int width=5;
    int height=7;
    const pro2::Pt top_left = {pos.x - width/2, pos.y-height/2+1};
    paint_sprite(window, top_left, sprite_numbers[num], false);
};

void paint_numbers(pro2::Window& window, pro2::Pt pos, int n)  {
    if (n == 0) {
        write_digit(window, pos, 0);
        return;
    }

    int start_x = pos.x;
    while (n > 0) {
        write_digit(window, {start_x, pos.y}, n % 10);
        start_x -= 6;  
        n /= 10;
    }
};

void paint_letters(pro2::Window& window, pro2::Pt pos, string p){
    int width = 5;
    int height = 7;
    for (int i = 0; i < p.size(); ++i) {       
        pro2::Pt top_left = {pos.x - width/2 + i * (width + 1), pos.y - height/2 + 1}; 
        paint_sprite(window, top_left, sprite_letters[p[i] - 'A'], false);
    }
};






