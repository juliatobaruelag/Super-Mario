/** @file mario.cc
 *  @brief Implementación de la classe Mario
 */


#include "mario.hh"
using namespace std;
using namespace pro2;

const int _ = -1;
const int r =   0xda5994  ;
const int s = 0xecc49b;
const int b = 0x5e6ddc;
const int y = pro2::yellow;
const int h = pro2::black;
const int g = 0xaaaaaa;
const int w = 0x8d573c;

//colores flor

const int v = 0x1B5E20;    // verde oscuro 
const int d = 0xFFEB3B;    // amarillo 
const int a = 0xffffff;    // rosa distinto
 

// clang-format off
const vector<vector<int>> Mario::mario_sprite_flower_ = {
    {_, _, _, r, r, r, r, r, _, _, _, _},
    {_, _, r, r, r, r, r, r, r, r, r, _},
    {_, _, h, h, h, s, s, h, s, _, _, _},
    {_, h, s, h, s, s, s, h, s, s, s, _},
    {_, h, s, h, h, s, s, s, h, s, s, s},
    {_, h, h, s, s, s, s, h, h, h, h, _},
    {_, _, _, s, s, s, s, s, s, s, _, _},
    {_, _, r, r, b, r, r, r, _, _, a, _},
    {_, r, r, r, b, r, r, b, r, a, d, a},
    {r, r, r, r, b, b, b, b, r, r, a, r},
    {g, g, r, b, y, b, b, y, b, r, v, v},
    {g, g, g, b, b, b, b, b, b, g, v, g},
    {g, g, b, b, b, b, b, b, b, b, v, g},
    {_, _, b, b, b, _, _, b, b, b, _, _},
    {_, w, w, w, _, _, _, _, w, w, w, _},
    {w, w, w, w, _, _, _, _, w, w, w, w},
};

const vector<vector<int>> Mario::mario_sprite_normal_ = {
    {_, _, _, r, r, r, r, r, _, _, _, _},
    {_, _, r, r, r, r, r, r, r, r, r, _},
    {_, _, h, h, h, s, s, h, s, _, _, _},
    {_, h, s, h, s, s, s, h, s, s, s, _},
    {_, h, s, h, h, s, s, s, h, s, s, s},
    {_, h, h, s, s, s, s, h, h, h, h, _},
    {_, _, _, s, s, s, s, s, s, s, _, _},
    {_, _, r, r, b, r, r, r, _, _, _, _},
    {_, r, r, r, b, r, r, b, r, r, r, _},
    {r, r, r, r, b, b, b, b, r, r, r, r},
    {g, g, r, b, y, b, b, y, b, r, g, g},
    {g, g, g, b, b, b, b, b, b, g, g, g},
    {g, g, b, b, b, b, b, b, b, b, g, g},
    {_, _, b, b, b, _, _, b, b, b, _, _},
    {_, w, w, w, _, _, _, _, w, w, w, _},
    {w, w, w, w, _, _, _, _, w, w, w, w},
};
// clang-format on
const int O1 = 0xFF9800;   // Naranja intenso
const int O2 = 0xFFB74D;   // Naranja claro
const int O3 = 0xFFCC80;   // Naranja pastel
const int O4 = 0xE65100;   // Naranja oscuro

// clang-format off
const vector<vector<int>> Mario::mario_sprite_with_wings_ = {
    {_, _, _, O1, O1, O1, O1, O1, _, _, _, _},
    {_, _, O1, O1, O1, O1, O1, O1, O1, O1, O1, _},
    {_, _, h, h, h, s, s, h, s, _, _, _},
    {_, h, s, h, s, s, s, h, s, s, s, _},
    {_, h, s, h, h, s, s, s, h, s, s, s},
    {_, h, h, s, s, s, s, h, h, h, h, _},
    {_, _, _, s, s, s, s, s, s, s, _, _},
    {_, _, O1, O1, O2, O1, O1, O1, _, _, _, _},
    {_, O1, O1, O1, O2, O1, O1, O2, O1, O1, O1, _},
    {O1, O1, O1, O1, O2, O2, O2, O2, O1, O1, O1, O1},
    {O4, O4, O1, O2, O3, O2, O2, O3, O2, O1, O4, O4},
    {O4, O4, O4, O2, O2, O2, O2, O2, O2, O4, O4, O4},
    {O4, O4, O2, O2, O2, O2, O2, O2, O2, O2, O4, O4},
    {_, _, O2, O2, O2, _, _, O2, O2, O2, _, _},
    {_, w, w, w, _, _, _, _, w, w, w, _},
    {w, w, w, w, _, _, _, _, w, w, w, w},
};

void Mario::paint(pro2::Window& window) const {
    const Pt top_left = {pos_.x - 6, pos_.y - 15};
    if (accelerate_){
        paint_sprite(window, top_left, mario_sprite_flower_, looking_left_);
    }
    else if (flying_){
        paint_sprite(window, top_left, mario_sprite_with_wings_, looking_left_);
    }
    else paint_sprite(window, top_left, mario_sprite_normal_, looking_left_);
}

void Mario::apply_physics_() {
    if (grounded_ and not flying_) {
        speed_.y = 0;
        accel_.y = 0;
    }

    // Always falling to check if we aren't grounded
    // If we are, we will return to the same spot

    if (not flying_){
        const int gravity = 1;  // gravity = 1 pixel / frame_time^2
        speed_.y += gravity;
    }

    else {
        
        --fly_duration_; 
        if (fly_duration_== 0){ 
            flying_ = false;
            fly_duration_=80;
        }
    }

    if (not flying_ and accel_time_ > 0) {
        speed_.y += accel_.y;
        accel_time_--;
    }

    pos_.x += speed_.x;
    pos_.y += speed_.y;
}

void Mario::jump() {
    if (grounded_) {
        accel_.y = -6;
        grounded_ = false;
        accel_time_ = 2;
    }
}

void Mario::update(pro2::Window& window, set<Platform*>& platforms) {
    last_pos_ = pos_;
    if (window.is_key_down(jump_key_)) {
        if(flying_) speed_.y = -2; //si Mario esta volando hacemos que tinenda a subir hacia arriba de la pantalla.
        else jump();
    }

    if (window.is_key_down(Keys::Down)) {
        if(flying_) speed_.y = 2; //en caso de que Mario este volando añadimos velocidad vertical.
        
    }
    // Velocitat horitzontal
    speed_.x = 0; 
    if (window.is_key_down(left_key_)) {

        if (accelerate_) {
            speed_.x = -7;//si Mario está acelerado augmentamos velocidad.
        }
        else speed_.x = -4;

    } else if (window.is_key_down(right_key_)) {
        if (accelerate_){
            speed_.x = 7; //si Mario está acelerado augmentamos velocidad.
            }
        else speed_.x = 4;
    }

    if(accelerate_){
        --accel_duration_;
        if (accel_duration_==0) {
            accelerate_= false;
            accel_duration_=50;
        }

    }

    if (speed_.x != 0) {
        looking_left_ = speed_.x < 0;
    }

    // Apply acceleration and speed
    apply_physics_();

    // Check position
    set_grounded(false);

   

   
    for (Platform* platform : platforms) {
        if ((*platform).has_crossed_floor_downwards(last_pos_, pos_)) {
            set_grounded(true);
            set_y((*platform).top());
            last_grounded_pos_ = pos_;
        }
    }
}