/** @file game.cc
    @brief Implementación de la clase Game
*/

//DRIVE
#include "game.hh"
using namespace pro2;

Game::Game(int width, int height)
    : mario_({width / 2, 150}, Keys::Space, Keys::Left, Keys::Right),
      platforms_{
          Platform(100, 300, 200, 211),
          Platform(0, 200, 250, 261),
          Platform(250, 400, 150, 161),
      },

   
      butterflies_{
        Butterfly({160,180}, vertical, false),
        Butterfly({300,125}, horizontal, false)
      },


      finished_(false),
      game_over_(false),
      paused_(false),
      number_platforms_(10000),
      lives_(3)


{

    srand(time(0));
    auto it=butterflies_.begin();
    auto itf=flowers_.begin();
    auto ite=enemies_.begin();
    finder_platforms_.add(&platforms_[0]);
    finder_platforms_.add(&platforms_[1]);
    finder_platforms_.add(&platforms_[2]);
  

    for (int i = 1; i < number_platforms_; i++) {
      
        int randheight = rand() % 60;
        int randf = rand() % 150;

        
        movements movement = movements(rand() % 3);

        int height = 150 + randheight;
        int left = 250 + i * 200;
        int right = 400 + i * 200;

        platforms_.push_back(Platform(left,right, height, height + 11));

        //Añadimos Enemigos
        if (i%3==0){
            enemies_.push_back(Enemy({left+randf,height-100}));
            ite = enemies_.end();
            --ite;
            finder_enemies_.add(&(*ite));
        }

        //Añadimos flores
        if (i%2==0){
            flowers_.push_back(Flower({left+randf,height}));
            itf = flowers_.end();
            --itf;
            finder_flowers_.add(&(*itf));
        }

        finder_platforms_.add(&platforms_[platforms_.size()-1]);
     
        int posb_x = left + (rand()%(right-left));
        int posb_y = height - 30 - (rand()%30);

        it = butterflies_.end();
        --it;

        //Añadimos Mariposas especiales
        if (i%3==0){
            butterflies_.push_back(Butterfly({posb_x, posb_y}, movement,true));
            finder_butterflies_.add(&(*it));
            ++it;
        }

        else {

            //Añadimos Mariposas normales
            butterflies_.push_back(Butterfly({posb_x, posb_y}, movement,false));
            finder_butterflies_.add(&(*it));
            ++it;
            int posb_x_2 = posb_x+rand()%40+20;
            butterflies_.push_back(Butterfly({posb_x_2, posb_y}, movement,false));
            finder_butterflies_.add(&(*it));
        }
        
            
        
    }
}

void Game::paint_score(pro2::Window& window) const{
    Pt pos_score1 = {window.camera_rect().right - 20, window.camera_rect().top + 20};
    Pt pos_score2 = {window.camera_rect().right - 20, window.camera_rect().top + 32};

    paint_numbers(window, pos_score1, mario_.get_points());

    paint_letters(window, {pos_score1.x - 49, pos_score1.y}, "MARIO");
 
}

void Game::paint_game_rectangle(pro2::Window& window) const{
    Pt cam = window.camera_center();

    Pt punt;
    punt.x = 100;
    punt.y = 50;

    int wrect = 30;
    int hrect = 20;

    // pintamos el rectángulo
    int top = window.topleft().y;
    int bottom = window.topleft().y + window.height();
    int left = window.topleft().x;
    int right = window.topleft().x + window.width() - 1;
    Rect rect = Rect({left, top, right, bottom});
    paint_square(window, rect, 0xBA68C8, 4);
}


void Game::process_keys(pro2::Window& window) {
    if (window.is_key_down(Keys::Escape)) {
        finished_ = true;
        return;
    }

    if (window.was_key_pressed('P')) {
        paused_ = !paused_;
        return;
    }
}

void Game::update_objects(pro2::Window& window) {
    
    
    butterflies_visible_ = finder_butterflies_.query(window.camera_rect());
    platforms_visible_ = finder_platforms_.query(window.camera_rect());
    flowers_visible_=finder_flowers_.query(window.camera_rect());
    enemies_visible_=finder_enemies_.query(window.camera_rect());

    mario_.update(window, platforms_visible_);

    
    for (Butterfly* b : butterflies_visible_) {
        (b)->update_butterfly(window);
        finder_butterflies_.update(b); 
        collect(b);
    }

    for (Enemy* e : enemies_visible_) {
        (e)->update_enemy(window);
        finder_enemies_.update(e); 
        if ((*e).is_mario_shoot(mario_.get_rect())) lives_.decrease_lives();
    }

    for (Flower* f : flowers_visible_) {
        collect_flowers(f);
    }

    update_lives();
    
}




void Game::update_lives(){
    pro2::Rect r1=mario_.get_rect();
 
    if (r1.bottom>300  ){
        lives_.decrease_lives();
        mario_.back_to_position();
        }
        
    if (lives_.get_lives()==0) {
        game_over_=true;}
    
} 



void Game::update_camera(pro2::Window& window) {
    const Pt pos = mario_.pos();
    const Pt cam = window.camera_center();

    const int left = cam.x - window.width() / 4;
    const int right = cam.x + window.width() / 4;
    const int top = cam.y - window.height() / 4;
    const int bottom = cam.y + window.height() / 4;

    int dx = 0, dy = 0;
    if (pos.x > right) {
        dx = pos.x - right;
    } else if (pos.x < left) {
        dx = pos.x - left;
    }
    if (pos.y < top) {
        dy = pos.y - top;
    } else if (pos.y > bottom) {
        dy = pos.y - bottom;
    }

    window.move_camera({dx, dy});
}


void Game::collect(Butterfly* b) {
    pro2::Rect r_butterfly = b->get_rect();
    Rect r_mario1 = mario_.get_rect();

        if (collide_rect(r_mario1, r_butterfly)) {
            if (b->is_special()){
                mario_.fly_mode();
                lives_.add_flight_life();
            } 
            finder_butterflies_.remove(b);
            mario_.add_points();
            lives_.add_point_life();
            
        }
      
}

void Game::collect_flowers(Flower* f) {
    pro2::Rect r_flower = f->get_rect();
    Rect r_mario1 = mario_.get_rect();

    if (collide_rect(r_mario1, r_flower)) {
        lives_.add_flower_life();
        finder_flowers_.remove(f);
        mario_.boost();
    }

   
}

void Game::update(pro2::Window& window) {
    process_keys(window);
    if (!paused_) {
        update_objects(window);
        update_camera(window);
    }
}

void Game::paint(pro2::Window& window) const {
    if(game_over_){
        window.clear(red);
        Pt center = window.camera_center();
        paint_letters(window, {center.x - 15, center.y-20}, "GAMEOVER");
        lives_.paint_statistics_lives(window, {center.x - 87, center.y});
    }

    else if (not paused_) {
        const Pt pos = mario_.pos();
        window.clear(sky_blue);


        for (Platform* p : platforms_visible_) {
            (*p).paint(window);
        }

        for (Butterfly* b : butterflies_visible_) {
            (*b).paint_butterfly(window); 
        }

        for (Flower* f : flowers_visible_) {
            (*f).paint_flower(window); 
        }

        for (Enemy* e : enemies_visible_) {
            (*e).paint_enemy(window); 
        }

     
        mario_.paint(window);

        // pintar puntuación
        paint_score(window);

        //pintar rectangulo de la pantalla
        paint_game_rectangle(window);

        //pintar las vidas
        lives_.paint_lives(window, {window.camera_rect().left + 20, window.camera_rect().top + 20});
     
        
    }

    else {
        window.clear(sky_blue);
        Pt center = window.camera_center();
        paint_letters(window, {center.x - 16, center.y}, "PAUSED");
    }


}


