
/** @file enemy.cc
 *  @brief Implementación de la clase Enemy
 */

 #include "enemy.hh"
 using namespace std;
 using namespace pro2;
 
 const int _ = -1;          // Transparencia
 
 const int h = 0x212121;    // Negro 
 const int A = 0xD32F2F;    // Rojo oscuro
 const int B = 0xF44336;    // Rojo
 const int C = 0xFF5722;    // Naranja rojizo
 const int D = 0xE53935;    // Rojo intenso
 const int E = 0x000000;    // Negro puro (para detalles)
 
 // clang-format off
 
 const vector<vector<int>> Enemy::enemy_sprite_normal_ = {
     {
         {_, _, _, _, E, E, E, E, _, _, _, _},
         {_, _, h, h, E, A, A, E, h, h, _, _},
         {_, h, A, h, E, E, E, E, h, A, h, _},
         {h, B, A, B, h, E, E, h, B, A, B, h},
         {h, C, B, A, h, h, h, h, A, B, C, h},
         {h, D, C, B, h, E, E, h, B, C, D, h},
         {_, h, D, C, B, E, E, B, C, D, h, _},
         {_, _, h, D, C, E, E, C, D, h, _, _},
         {_, E, E, h, h, E, E, h, h, E, E, _},
         {E, A, E, B, D, E, E, D, B, E, A, E},
         {E, D, C, B, A, E, E, A, B, C, D, E},
         {E, A, D, C, B, E, E, B, C, D, A, E},
         {h, B, A, D, C, E, E, C, D, A, B, h},
         {h, C, B, A, h, E, E, h, A, B, C, h},
         {_, h, C, B, h, E, E, h, B, C, h, _},
         {_, E, h, h, E, _, _, E, h, h, E, _}
     }
 };


const int F1 = 0xFF6F00;   // Naranja intenso
const int F2 = 0xFFA000;   // Naranja medio
const int F3 = 0xFFCA28;   // Amarillo fuego
const int F4 = 0xFFD740;   // Amarillo claro


const std::vector<std::vector<int>> Enemy::fireball_sprite = {
    {_, _, F3, _, _},
    {_, F2, F1, F2, _},
    {F3, F1, F4, F1, F3},
    {_, F2, F1, F2, _},
    {_, _, F3, _, _}
};

 
 // clang-format on
 
 

 void Enemy::paint_enemy(pro2::Window& window) const {
     Pt topleft = Pt({pos_.x-6,pos_.y-7});
     paint_sprite(window, topleft, enemy_sprite_normal_, false);
     for (const auto& fireball : fireballs_) {
        paint_sprite(window, fireball, fireball_sprite, false);
    }

 }
 
    void Enemy::update_enemy(pro2::Window& window){
        float angle = window.frame_count() / (2 * M_PI);
        pos_.x = mid_.x + 30 * sin(angle / 2);
    
        if (--shoot_freq_ <= 0) {
            fireballs_.push_back({pos_.x, pos_.y+2});
            shoot_freq_=50;
        }
    
        for (auto it = fireballs_.begin(); it != fireballs_.end(); ) {
            (*it).y += 2;
            if ((*it).y > window.camera_rect().bottom+10) it = fireballs_.erase(it);
            else ++it;
        }
    }

    bool Enemy::is_mario_shoot(pro2::Rect rect_mario){
        for (auto f = fireballs_.begin(); f != fireballs_.end();) {
            pro2::Rect r_fireball = {f->x-2,f->y, f->x+2, f->y+5};
            
            if (collide_rect(rect_mario, r_fireball)) {
                f = fireballs_.erase(f);
                return true;
            } 
            else ++f; 
        }

        return false;
    }
    

    
 





 
 
    
 
 
 